#!/usr/bin/env python3
"""List C files mapped into an overlay or a named full-ROM profile segment."""

from __future__ import annotations

import argparse

from profile_config import load_profile, profile_sources

import project_state


# GAME tables whose original source file is unknown have data-only C files
# here (docs/evidence/data-layout/game_data_files.md). They hold no code, so
# config/game/<profile>.yaml does not list them.
GAME_DATA_ONLY_DIRECTORY = "src/done/game/data"


def data_only_sources(profile: str) -> list[str]:
    """The files hold US addresses and values, so only the US profile links them."""
    if profile != "us":
        return []
    directory = project_state.ROOT / GAME_DATA_ONLY_DIRECTORY
    return sorted(path.relative_to(project_state.ROOT).as_posix()
                  for path in directory.glob("*.c"))


def mapped_sources(profile: str, *, overlay: str | None = None,
                   profile_segment: str | None = None) -> list[str]:
    if overlay == "game":
        entries = project_state.mapped_subsegments(profile, overlay)
        return ([f"src/{name}.c" for _, kind, name in entries if kind == "c" and name]
                + data_only_sources(profile))

    # Full-ROM profiles contain multiple executable images. Select the named
    # segment explicitly; debugger source units are separate from main units.
    segment_name = profile_segment if profile_segment is not None else overlay
    path = project_state.ROOT / "config/profiles" / f"{profile}.yaml"
    configuration = load_profile(path)
    return profile_sources(configuration, segment_name)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    selection = parser.add_mutually_exclusive_group(required=True)
    selection.add_argument("--overlay", choices=project_state.OVERLAYS)
    selection.add_argument(
        "--profile-segment",
        help="named full-ROM segment; does not register a matching overlay",
    )
    parser.add_argument("--profile", choices=project_state.KNOWN_REGIONS, required=True)
    arguments = parser.parse_args()
    print(" ".join(mapped_sources(arguments.profile, overlay=arguments.overlay,
                                 profile_segment=arguments.profile_segment)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
