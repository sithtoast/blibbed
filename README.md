# Doom Blood

The Doom engine, being ported from C to [Blood](https://github.com/anomalyco/blood) one stage at a time. It plays Doom II from your own copy of the game. No game data is included.

## Play

```sh
tools/env blood build doom.main -o ./doom-blood
./doom-blood
```

It uses Steam's `DOOM2.WAD` if it finds one. Otherwise pass `--wad FILE` or set `DOOM2_WAD`. `./doom-blood --help` lists the other options.

| Key | Does |
|---|---|
| Arrows | move and turn |
| Ctrl | fire |
| Space | open doors, use switches |
| Shift | run |
| `,` and `.`, or Alt with the arrows | strafe |
| 1-7 | choose a weapon |
| Tab | map |
| Esc | menu |
| Alt+Enter | full screen |

Saved games are in `~/.local/share/doom-blood`.

## Stages

1. **Done:** Blood finds the WAD, runs the main loop and translates the keys. The engine is C.
2. Move the engine to Blood: fixed-point maths and WAD loading, then the renderer, then the game logic.
3. Check each piece against the C version by replaying the same input through both.
4. Sound and music, then a Windows build.

There is no sound or mouse support yet, and settings changed in the menu aren't kept.

## Layout

- `src/`: the Blood program
- `host/`: the SDL2 layer. `replay.c` runs scripted keys and saves frames, for tests.
- `engine/`: what is still C, from [doomgeneric](https://github.com/ozkl/doomgeneric) at `e257a095`
- `tools/env`: runs a command with the Clang that Blood needs

## Changes to the engine

Made on 2026-12-23, each marked `doom-blood` in the source:

- `i_system.c`: choosing Quit ends the program.
- `i_system.c`: an error while quitting ends the program instead of repeating forever.
- `d_main.c`: a demo's name is kept, so the game no longer crashes when the demo ends.
- `i_video.c`: the screen starts black instead of with whatever was in memory.
- `z_zone.c`: a gap of zeros after each block, so textures that read past their end don't flicker.
- `p_saveg.c`: saved games hold no memory addresses.
- `m_controls.c`: fire, use and strafe have their original keys again.

## Licence

GPL-2.0, like the Doom source it comes from. See [LICENSE](LICENSE).
