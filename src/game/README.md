# US GAME source

Start at [game_main](entrypoint.c). It sets up the game and hands control to
[the level loop](system/game_main_loop.c). To follow a particular scene, use
[the level callback table](../../docs/evidence/names/level_functions.md).
For an old address or filename, search the [filename index](../../docs/evidence/names/game_source_files.md).

## Find a subsystem

| Folder | Contents |
| --- | --- |
| [actors](actors/) | Spawning, movement, attachments, hits and death |
| [animation](animation/) | Animation events, joint transforms, pose commands and lip sync |
| [audio](audio/) | Music and MP3 setup, actor sound events |
| [camera](camera/) | View control, modes, shake and per-level camera callbacks |
| [collision](collision/) | Surface queries, raycasts, triangle tests and ledges |
| [cutscenes](cutscenes/) | Tracks, playback events and scripted visuals |
| [data](data/) | Data-only sources whose original code owner is unknown |
| [effects](effects/) | Shared effect dispatch, drawing and the [effect families](#effect-families) |
| [events](events/) | Script interpreter, commands, queries and chapter tasks |
| [levels](levels/) | Scene loading, level callbacks, racing, paths and bots |
| [math](math/) | Angles, vectors, matrices, interpolation and random numbers |
| [models](models/) | Resource tables, loading, sharing, attachments and morphs |
| [placed_objects](placed_objects/) | Map objects, doors, moving platforms and object textures |
| [players](players/) | Player actions, idle behavior, warps, pickups and respawns |
| [rendering](rendering/) | Views, display lists, visibility, sky, shadows and level geometry drawing |
| [system](system/) | Frame loop, controllers, rumble, memory and saves |
| [ui](ui/) | Fonts, dialogue captions, menus, HUD and on-screen markers |
| [weapons](weapons/) | Guns, slingshot, shots, projectiles and impact effects |
| [zones](zones/) | Zone setup, bounds, triggers, damage and spawners |

## Effect families

- [Actors](effects/actors/), [fire](effects/fire/) and [liquids](effects/liquids/) cover attached effects, flames, drips and splashes.
- [Beams](effects/beams/), [lighting](effects/lighting/) and [trails](effects/trails/) cover arcs, lights, flares, ribbons and motion trails.
- [Ground](effects/ground/), [scenery](effects/scenery/) and [particles](effects/particles/) cover decals, weather, flocks, smoke and debris.
- [Screen](effects/screen/) holds fades, wipes, overlays and framebuffer effects.

## How the folders relate to the build

Folders group whole source units by their main role. A unit can contain several
kinds of callback. For example, [actor spawning](actors/actor_spawning_and_shots.c)
also handles shots. Address-named units remain beside the entry point.

The [inventory](../../progress/source_units.json) records each unit's ordered
members and evidence. The [US map](../../config/game/us.yaml) sets link order.
Where a C file has a matching `.s` sibling, the assembly implements the unit.
Use [the checked move command](../../docs/decompilation-workflow.md#rename-reviewed-game-files)
to keep the map, inventories and assembly paths together.
