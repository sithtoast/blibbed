# Doom Blood

The Doom engine, being ported from C to [Blood](https://github.com/anomalyco/blood) one stage at a time. It plays Doom II from your own copy of the game. No game data is included.

## Play

```sh
tools/build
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

1. **Done:** Blood finds the WAD, runs the main loop and translates the keys.
2. **Under way:** move the engine to Blood, checking each piece against the C version.
   - [x] Fixed-point maths (`src/fixed.blood`)
   - [x] WAD files and lumps (`src/wad.blood`)
   - [x] Renderer (`src/view.blood` and the files it names)
   - [ ] Game logic
3. Sound and music.
4. A Windows build.

There is no sound or mouse support yet, and settings changed in the menu aren't kept.

## Check a change

```sh
tools/env blood test
tools/compare
```

`tools/compare` plays the same input through this tree and through the last version with the renderer in C (the tag `c-renderer`), and compares every frame. It uses the demos in each game WAD you have, plus scripted runs that save and load, go through every view size and detail, and play four players at once. Replays use a clock that only moves with the game, so they are exact and run faster than real time.

## Versions

`./doom-blood --version` shows the version and build, such as `0.3.0 (build 6, 1a2b3c4)`. The build is the number of commits, then the commit; a `+` means there were changes since. [CHANGELOG.md](CHANGELOG.md) lists what's in each version, and each is tagged, as in `v0.3.0`.

## Layout

- `src/`: the Blood program
- `host/`: the SDL2 layer. `replay.c` runs scripted keys and saves or hashes frames, for tests.
- `engine/`: what is still C (`b_glue.c` and `b_render.c` join it to the Blood code), from [doomgeneric](https://github.com/ozkl/doomgeneric) at `e257a095`
- `tools/build`: builds the game
- `tools/env`: runs a command with the Clang that Blood needs

## Changes to the engine

Made on 2026-12-23. `m_fixed.c`, `w_wad.c`, `w_file.c`, `w_file_stdc.c` and the renderer (`r_*.c`) are now Blood. Other changes are each marked `doom-blood` in the source:

- `i_system.c`: choosing Quit ends the program.
- `i_system.c`: an error while quitting ends the program instead of repeating forever.
- `d_main.c`: a demo's name is kept, so the game no longer crashes when the demo ends.
- `i_video.c`: the screen starts black instead of with whatever was in memory.
- `z_zone.c`: a gap of zeros after each block, so textures that read past their end don't flicker.
- `r_data.c`, before it became `src/textures.blood`: holes in a texture are cleared, for the same reason.
- `p_saveg.c`: saved games hold no memory addresses.
- `m_controls.c`: fire, use and strafe have their original keys again.

## Licence

GPL-2.0, like the Doom source it comes from. See [LICENSE](LICENSE).
