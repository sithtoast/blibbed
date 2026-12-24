The Doom engine, being moved from C to Blood. GPL-2.0. See README.md for the layout and stages.

- Build with `tools/build`. Run other Blood commands through `tools/env`, as in `tools/env blood check`.
- After a change to `src/`, `engine/` or `host/`, run `tools/env blood test` and `tools/compare`. Every frame and sound, and all it prints, must match the C engine.
- After a change to `host/`, `src/main.blood` or `package.blood`, also run `tools/build-windows` and `tools/compare windows` with the program it makes. Give that program a scratch `APPDATA` in tests. Stopping it from WSL with `timeout` leaves it running on Windows.
- Never call `random()` or `pick()` twice in one C expression: Linux and Windows work them out in a different order.
- To share another C variable, structure or function with `src/play/`, add it to the lists in `tools/layout` and run that. Never edit the files it writes. Run it too after using a new C constant, such as `MT_TROOP`.
- C arithmetic wraps, so functions that do game arithmetic have `@overflow(wrap)`.
- The order of calls to `random()` is part of the game: demos depend on it.
- Add changes a player or developer would notice to CHANGELOG.md under **Unreleased**, in the same commit.
- To release: move Unreleased under a new version and date, set the same version in `package.blood` and `src/version.blood`, commit, and tag it `vX.Y.Z`.
- Mark every change to a file in `engine/` with a `doom-blood:` comment, and list it in README.md.
- Don't play sound aloud in tests: replays don't, and otherwise set `SDL_AUDIODRIVER=dummy`.
- Run the game in tests with `HOME` set to a scratch folder, as it writes settings and saved games there.
- Never commit WADs, saved games or pictures of the game.
