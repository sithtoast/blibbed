<div align="center">

# Blibbed

**A stupidly fast Doom engine, written in Blood.**

[Download](https://github.com/sithtoast/blibbed/releases/latest) · [How to play](docs/playing.md) · [Speed](docs/speed.md) · [Development](docs/development.md) · [Changelog](CHANGELOG.md)

<img src="docs/speed.svg" width="760" alt="How much of the processor Blibbed needs, next to other engines. While playing, share of one processor core: Mac, as in 1994, Blibbed 8.8% and Chocolate Doom 12.2%; Mac, crispy, Blibbed 22.1% and Crispy Doom 38.3%; Windows, as in 1994, Blibbed 3.0% and Chocolate Doom 3.8%; Windows, crispy, Blibbed 11.5% and Crispy Doom 17.6%. For each frame, processor time, as fast as it goes: Mac, as in 1994, Blibbed 0.25 ms and Chocolate Doom 0.75 ms; Mac, crispy, Blibbed 0.44 ms and Crispy Doom 1.21 ms; Windows, as in 1994, Blibbed 0.15 ms and Chocolate Doom 0.28 ms; Windows, crispy, Blibbed 0.34 ms and Crispy Doom 0.72 ms.">

<sub>On one Mac and one Windows PC. Less is better. <a href="docs/speed.md">How it was measured</a></sub>

</div>

Blibbed (blood and gibbed) plays Doom, Doom II, Final Doom, [Heretic](docs/playing.md#heretic) and [Hexen](docs/playing.md#hexen) from your own copy of the games. No game data is included. It's the Doom engine, moved from C to [Blood](https://github.com/anomalyco/blood) piece by piece, until no C was left.

- **As in 1994.** It looks and plays like the original, and every step was checked against the C engine, frame by frame.
- **[Crispy mode](docs/playing.md#crispy-mode).** Alt+C gives you a sharper picture, smoother motion and wide screens. Ten extras, from a crosshair to lamps that shine in the dark, are off until you turn them on.
- **Add-ons.** Pick them from a list. Sigil, Sigil II, Deathkings of the Dark Citadel and [DeHackEd patches](docs/playing.md#dehacked-patches) work.
- **[With others](docs/playing.md#play-with-others).** Up to four can play over a network, together or against each other, also with Chocolate Doom and Crispy Doom.
- **Blood all the way down.** The window, the mouse, the sound and the FM chip that plays the music are Blood too. It needs no SDL and no other game library.

## Play

[Download it](https://github.com/sithtoast/blibbed/releases/latest), unpack it and open it. It finds the games you have from Steam.

| System | Needs | Open | Your own WADs go in |
|---|---|---|---|
| macOS 15+ | Apple silicon | `Blibbed.app` | `~/Library/Application Support/Blibbed/wads` |
| Windows 10/11, 64-bit | a processor with AVX2 | `blibbed.exe` | `%APPDATA%\Blibbed\wads` |
| Linux x86-64 | AVX2, glibc 2.34+, X11 or Xwayland, PulseAudio or PipeWire | `./blibbed` | `~/.local/share/blibbed/wads` |

The arrows move, Ctrl fires, Space opens doors and Shift runs. The mouse works too. In the picker, K changes the keys, and N plays with others. Alt+X chooses what Crispy mode does. To get back there while you play, press F10 and then C. [How to play](docs/playing.md) has the rest.

## Build

```sh
tools/build
./blibbed
```

That needs the version of Blood that `package.blood` names, and says how to get it if you have another. `tools/build-mac` makes the Mac app, and `tools/build-windows` the Windows program, from WSL. [Development](docs/development.md) says more, and how to check a change. [Changes to the engine](docs/engine-changes.md) lists what works differently from the C.

## Licence

GPL-2.0, like the Doom source it comes from. See [LICENSE](LICENSE).

- `src/sound/music.blood` follows `i_oplmusic.c` from [Chocolate Doom](https://github.com/chocolate-doom/chocolate-doom) by Simon Howard and others, GPL-2.0 or later.
- `src/net/` and `src/sums.blood` follow Chocolate Doom's network code, GPL-2.0 or later.
- `src/heretic/` and `src/hexen/`, and what Heretic and Hexen change elsewhere, follow the source of those games by Raven Software, as it is in Chocolate Doom, GPL-2.0 or later.
- The letters of the picker, in `src/letters.blood`, are from font8x8 by Daniel Hepper and Marcel Sondaar, which is in the public domain.
- `src/sound/opl.blood` follows [Nuked OPL3](https://github.com/nukeykt/Nuked-OPL3) 1.8 by Nuke.YKT, LGPL-2.1 or later.
