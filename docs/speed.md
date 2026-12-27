# Speed

<img src="speed.svg" width="760" alt="How much of the processor Blibbed needs, next to other engines. While playing, share of one processor core: Mac, as in 1994, Blibbed 8.8% and Chocolate Doom 12.2%; Mac, crispy, Blibbed 22.1% and Crispy Doom 38.3%; Windows, as in 1994, Blibbed 3.0% and Chocolate Doom 3.8%; Windows, crispy, Blibbed 11.5% and Crispy Doom 17.6%. For each frame, processor time, as fast as it goes: Mac, as in 1994, Blibbed 0.25 ms and Chocolate Doom 0.75 ms; Mac, crispy, Blibbed 0.44 ms and Crispy Doom 1.21 ms; Windows, as in 1994, Blibbed 0.15 ms and Chocolate Doom 0.28 ms; Windows, crispy, Blibbed 0.34 ms and Crispy Doom 0.72 ms.">

This compares Blibbed with two well-known engines that show about the same: [Chocolate Doom](https://github.com/chocolate-doom/chocolate-doom), which looks and plays as in 1994, and [Crispy Doom](https://github.com/fabiangreffrath/crispy-doom), next to Blibbed's Crispy mode.

It needs less than they do on both computers.

## On a Mac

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

## On Windows

Measured on 2026-12-26 on a PC with an Intel Core Ultra 7 270K Plus, a Radeon RX 7900 XTX, Windows 11 and a 240 Hz display, with the version after 0.25.0, Chocolate Doom 3.1.1 and Crispy Doom 7.2.

| | Blibbed | Chocolate Doom | Blibbed, Crispy mode | Crispy Doom |
|---|---|---|---|---|
| Frames a second while playing | 35 | 35 | 240 | 240 |
| Processor use, of one core | 3.0% | 3.8% | 11.5% | 17.6% |
| Processor time for each frame, as fast as it goes | 0.15 ms | 0.28 ms | 0.34 ms | 0.72 ms |

- Blibbed 0.25.0 isn't as good at this. It asked Windows about 550 times a second how far the sound had played, and that took about half of its time at 35 frames a second. So there it needed more than Chocolate Doom, by a fifth to two fifths. Now it asks about 115 times.
- The demos and what the engines drew are as on the Mac, and the windows are as big, in pixels. Each number is the middle one of five runs, and the engines took turns in random order.
- The time is what Windows counts for the whole program, on all its threads, in ticks of the processor's clock. All were kept to the fast cores, so that none was timed on a slow one. For each frame, what it takes to start is taken off.
- Sound was on and went through Windows, with each program muted.
- The work of the graphics chip and of Windows' own window program isn't in these numbers, and wasn't measured. The other two scale the picture on the graphics chip, and Blibbed leaves that to Windows.

Don't compare the two computers with each other: their processors, and how each system counts, are too different. Linux isn't measured yet.

## After measuring again

Put the new numbers here and in `tools/charts`, and run that to draw the chart. Its style is that of [Blood's website](https://blood-lang.org).
