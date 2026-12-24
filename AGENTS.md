The Doom engine, moved from C to Blood. GPL-2.0. See README.md for the layout and stages.

- Build with `tools/build`. Run other Blood commands through `tools/env`, as in `tools/env blood check`.
- After a change to `src/` or `host/`, run `tools/env blood test` and `tools/compare`. Every frame and sound, and all it prints, must match the C engine, unless the change is meant to be seen.
- After a change to `host/`, `src/main.blood`, `src/events.blood`, `src/engine.blood` or `package.blood`, also run `tools/build-windows` and `tools/compare windows` with the program it makes. Give that program a scratch `APPDATA` in tests. Stopping it from WSL with `timeout` leaves it running on Windows.
- After a change to what the game keeps in memory of its own, or to `src/change.blood`, also run `tools/compare-change`: it starts one game after another in the same run. What isn't in the zone or in `Vars` must be given back in `forget_game`.
- `tools/compare` never shows the picker, as a replay goes past it. Its tests are in `src/finder.blood` and `src/picker.blood`.
- `tools/compare` never opens a window. After a change to `host/` or `src/events.blood`, also run a replay without `DOOM_BLOOD_HASHES`, with `SDL_VIDEODRIVER=offscreen` and `SDL_RENDER_DRIVER=software`.
- Blood has no variables outside functions. To add one that parts of the game share, or a field to a structure, or a call from one part to another (`src/links.blood`), add it to the lists in `tools/layout` and run that. Never edit the files it writes. Run it too after using a new state, thing, picture, sound, song or action, such as `MT_TROOP`.
- Variables start as 0. `src/memory.blood` gives the others their first values.
- `load` and `store` are slow in a loop over a whole picture. Pass the memory to a `@c_fn` as arrays there, as `show_screen` does.
- Keep `host/host.c` to what needs SDL2 or the system. It calls no Blood.
- Arithmetic wrapped in the original, so functions that do game arithmetic have `@overflow(wrap)`.
- The order of calls to `random()` is part of the game: demos depend on it.
- Add changes a player or developer would notice to CHANGELOG.md under **Unreleased**, in the same commit.
- To release: move Unreleased under a new version and date, set the same version in `package.blood` and `src/version.blood`, commit, and tag it `vX.Y.Z`.
- List in README.md, under Changes to the engine, what works differently from the original.
- Don't play sound aloud in tests: replays don't, and otherwise set `SDL_AUDIODRIVER=dummy`.
- Run the game in tests with `HOME` set to a scratch folder, as it writes settings and saved games there.
- Never commit WADs, saved games or pictures of the game.
