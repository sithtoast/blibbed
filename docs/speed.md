# Speed

<img src="speed.svg" width="760" alt="How much of the processor Blibbed needs, next to other engines. While playing, of one core: as in 1994, Blibbed 8.8% and Chocolate Doom 12.2%; crispy, Blibbed 22.1% and Crispy Doom 38.3%. For each frame, as fast as it goes: as in 1994, Blibbed 0.25 ms and Chocolate Doom 0.75 ms; crispy, Blibbed 0.44 ms and Crispy Doom 1.21 ms.">

This compares Blibbed with two well-known engines that show about the same: [Chocolate Doom](https://github.com/chocolate-doom/chocolate-doom), which looks and plays as in 1994, and [Crispy Doom](https://github.com/fabiangreffrath/crispy-doom), next to Blibbed's Crispy mode.

Measured on 2026-12-26 on a MacBook Pro with an M5 Pro, macOS 27.3.1 and a 120 Hz display, with the version after 0.24.0, Chocolate Doom 3.1.1 and Crispy Doom 7.2.

| | Blibbed | Chocolate Doom | Blibbed, Crispy mode | Crispy Doom |
|---|---|---|---|---|
| Frames a second while playing | 35 | 35 | 120 | 120 |
| Processor use, of one core | 8.8% | 12.2% | 22.1% | 38.3% |
| Power the processor needs for it | 30 mW | 41 mW | 99 mW | 132 mW |
| Processor time for each frame, as fast as it goes | 0.25 ms | 0.75 ms | 0.44 ms | 1.21 ms |

- The first three rows are 6 seconds of Doom II's `demo1` at normal speed, and the last is all of `demo3`, about 4,500 frames, with `-timedemo`. Each number is the middle one of three runs, and the engines took turns.
- All played in a window 720 points high: 960 wide for the first pair, and 1280 for the second, which drew the level at twice the detail and wider, with smooth motion. Blibbed's extras were off. Crispy Doom does more than Blibbed's Crispy mode, also where you don't see it.
- Sound was on, but went nowhere, so as not to be heard. Blibbed's went through Core Audio, and the others' through SDL's silent output.
- The work of the graphics chip and of macOS's own window program isn't in these numbers. The other two scale the picture on the graphics chip, and Blibbed leaves that to macOS. The window program was about as busy with each: 45% of a core for the first pair, and 48% for the second.
- Frames a second at full speed aren't here, as Chocolate Doom and Crispy Doom spend half of that time or more waiting instead of working, so it says little about the engine.
- These are for the Mac only. Linux and Windows show the picture in other ways, so the numbers there will differ.

After measuring again, put the new numbers here and in `tools/charts`, and run that to draw the chart. Its style is that of [Blood's website](https://blood-lang.org).
