# Changelog

Versions follow the port's progress: a new minor version for each part of the engine that moves to Blood. The build number is the number of commits, so it goes up with every change. `./doom-blood --version` shows both.

## Unreleased

## 0.3.0 - 2026-12-23

The renderer is now Blood: walls, floors, sky, sprites, and the border around a small view. Every frame matches the C renderer.

- Fixed stray pixels where a short texture meets a floor or ceiling.
- `--version` shows a build number too, and this changelog is new.
- `tools/build` builds the game.
- `tools/compare` also checks every view size, low detail, power-ups and four players.

## 0.2.0 - 2026-12-23

Fixed-point maths and WAD loading are now Blood.

- `--demo NAME` plays a recorded demo.
- Fixed a crash when a demo ended.
- Fixed an error while quitting that repeated forever.
- Fixed the first screen melting from whatever was in memory.
- Fixed short wall textures flickering by a few pixels.
- Saved games no longer contain memory addresses.
- `tools/compare` checks every frame against the C engine.

## 0.1.0 - 2026-12-23

Doom II is playable, with a Blood program running the C engine.

- Finds Steam's `DOOM2.WAD`, or takes `--wad` or `DOOM2_WAD`.
- `--warp`, `--skill` and `--fullscreen`.
- Choosing Quit works, and strafing has keys again.
