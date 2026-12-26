"""US ROM loads shared between the ROM-gated tests.

Reading the ROM, inflating its flat archive and building the extended texture
catalog are the slowest steps of a local test run, and each test class used to
repeat them. Every function here has the signature of the loader it stands
for, runs that loader once per test process for each distinct input and then
returns the saved result.

The ROM image, the flat entries and the texture assets are immutable and are
shared as they are. Dicts and lists are copied on the way out, so a test that
edits one cannot change what another class receives.

``share`` does the same for one test class and the parsers that class names.
"""
from __future__ import annotations

import copy
import functools
import hashlib
from pathlib import Path
from unittest import mock

try:
    from scripts import texture_assets, texture_catalog
except ModuleNotFoundError:
    import texture_assets
    import texture_catalog

# Bound at import: a test may patch the module attributes with the functions
# below, and those must still reach the real loaders.
_LOAD_PROFILE_TEXTURES = texture_assets.load_profile_textures
_RUNTIME_CONTEXT = texture_catalog.runtime_context
_LOAD_EXTENDED = texture_catalog.load_extended

_ROMS: dict[Path, bytes] = {}
_IMAGES: list[list] = []  # [image, SHA-1 or None] for each ROM image held here
_PROFILE_TEXTURES: dict[tuple, tuple] = {}
_CONTEXTS: dict[tuple, tuple] = {}
_CATALOGS: dict[tuple, dict] = {}


def _hold(image: bytes) -> bytes:
    if not any(held[0] is image for held in _IMAGES):
        _IMAGES.append([image, None])
    return image


def _digest(image: bytes) -> str:
    """SHA-1 of a ROM image; an image held here is hashed only once."""
    for held in _IMAGES:
        if held[0] is image:
            if held[1] is None:
                held[1] = hashlib.sha1(image).hexdigest()
            return held[1]
    return hashlib.sha1(image).hexdigest()


def read_rom(path: Path) -> bytes:
    """``path.read_bytes()``, read once per path."""
    if path not in _ROMS:
        _ROMS[path] = _hold(path.read_bytes())
    return _ROMS[path]


def load_profile_textures(profile: str, rom_argument: Path | None):
    """``texture_assets.load_profile_textures``, run once per profile and ROM path."""
    key = (profile, rom_argument)
    if key not in _PROFILE_TEXTURES:
        loaded = _LOAD_PROFILE_TEXTURES(profile, rom_argument)
        _hold(loaded[1])
        _PROFILE_TEXTURES[key] = loaded
    rom_path, normalized, source_order, layout, textures = _PROFILE_TEXTURES[key]
    return rom_path, normalized, source_order, dict(layout), list(textures)


def runtime_context(path: Path, rom: bytes):
    """``texture_catalog.runtime_context``, run once per ROM path and image."""
    key = (path, _digest(rom))
    if key not in _CONTEXTS:
        _CONTEXTS[key] = _RUNTIME_CONTEXT(path, rom)
    layout, entries, family = _CONTEXTS[key]
    return dict(layout), entries, family


def load_extended(root: Path, rom: bytes, *, excluded_indices=()):
    """``texture_catalog.load_extended``, run once per ROM image and excluded set.

    Building the catalog is the slowest load of all. Each caller gets its own
    deep copy, because the contracts are plain dicts.
    """
    key = (root, _digest(rom), frozenset(excluded_indices))
    if key not in _CATALOGS:
        _CATALOGS[key] = _LOAD_EXTENDED(root, rom, excluded_indices=excluded_indices)
    return copy.deepcopy(_CATALOGS[key])


def _once_per_arguments(function):
    results = {}

    @functools.wraps(function)
    def shared(*args, **kwargs):
        key = (args, tuple(sorted(kwargs.items())))
        try:
            return results[key]
        except KeyError:
            results[key] = function(*args, **kwargs)
            return results[key]
        except TypeError:  # An argument that cannot be hashed: no shared result.
            return function(*args, **kwargs)

    return shared


def share(case, module, *names):
    """Until the test class ``case`` is torn down, run each named function of ``module`` once per arguments.

    This is for pure parsers of ROM data. A class that reloads a texture family
    for every forged row otherwise parses the same model bank on each load,
    which is most of the time of those tests. The results are returned as they
    are, so the callers must only read them.
    """
    for name in names:
        patcher = mock.patch.object(module, name, _once_per_arguments(getattr(module, name)))
        patcher.start()
        case.addClassCleanup(patcher.stop)
