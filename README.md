# Blibbed

Doom in Blood: the Doom engine, ported from C to [Blood](https://github.com/anomalyco/blood) one stage at a time. It plays Doom, Doom II and Final Doom from your own copy of the games. No game data is included.

The name is blood and gibbed. Until version 0.18.0 it was called Doom Blood.

It needs less of the processor than two well-known engines that show about the same: [Chocolate Doom](https://github.com/chocolate-doom/chocolate-doom), which looks and plays as in 1994, and [Crispy Doom](https://github.com/fabiangreffrath/crispy-doom), next to Blibbed's Crispy mode. This is on one Mac, and [Speed](#speed) says how it was measured.

<img src="docs/speed.svg" width="760" alt="How much of the processor Blibbed needs, next to other engines. While playing, of one core: as in 1994, Blibbed 8.8% and Chocolate Doom 12.2%; crispy, Blibbed 22.1% and Crispy Doom 38.3%. For each frame, as fast as it goes: as in 1994, Blibbed 0.25 ms and Chocolate Doom 0.75 ms; crispy, Blibbed 0.44 ms and Crispy Doom 1.21 ms.">

## Play

```sh
tools/build
./blibbed
```

That needs the version of [Blood](https://github.com/anomalyco/blood) that `package.blood` names under `toolchain`. If you have another, it says how to get that one beside it.

For Windows, run `tools/build-windows` in WSL. It makes a folder, `src\blibbed\app` in your Windows home, with `blibbed.exe`, which needs no other files. The top of the script says what has to be installed.

For a Mac, run `tools/build-mac` there. It makes `Blibbed.app`, to double-click or put in Applications. It needs Apple silicon, macOS 15 or later, [Blood](https://github.com/anomalyco/blood) and Apple's Command Line Tools. The app isn't signed by a known developer. On the Mac that made it, it just opens. On another, macOS refuses at first: try to open it once, then open System Settings, then Privacy & Security, and choose Open Anyway. To give it options, run the program inside it, as in `Blibbed.app/Contents/MacOS/Blibbed --help`.

On Linux it needs an X11 desktop, or a Wayland one with Xwayland, as nearly all have, and PulseAudio or PipeWire for sound. It uses no libraries but the C library.

It finds the games you have from Steam, on Windows, on a Mac and on Linux (also Steam from Flatpak or Snap, and other library folders), and lets you pick one. `./blibbed --help` lists the options, and `--list` the WADs it finds.

### Pick a game and add-ons

If there's something to choose, a picker opens first: games on the left, and add-ons for the chosen game on the right. It starts on what you picked last time, so Enter is enough to play that again.

| Key | Does |
|---|---|
| Up, Down | move |
| Left, Right, Tab | go to the games or the add-ons |
| Space | add an add-on, or take it off |
| Enter | play |
| C | turn Crispy mode (below) on or off |
| X | choose what Crispy mode does, and its extras |
| K | choose the keys and other options (below) |
| R | look for WADs again |
| Esc | quit |

The mouse works too. The numbers beside the add-ons are the order they load in: where two change the same thing, the later one wins.

To pick another while you play, choose Quit Game (or press F10) and then C. Esc in the picker goes back to the game you were in. It ends when another starts, so save it first.

Put WADs of your own, in folders or not, in `~/.local/share/blibbed/wads`, `%APPDATA%\Blibbed\wads` on Windows, or `~/Library/Application Support/Blibbed/wads` on a Mac. The Finder hides `Library`: choose Go to Folder in its Go menu, and type that. It also looks in `DOOMWADDIR` and `DOOMWADPATH`, which other Doom programs use, and where Linux distributions put games such as Freedoom. On a Mac, an app that you double-click doesn't see variables that you set in the Terminal.

To go past the picker, give the WADs: `--wad FILE` (or the variable `DOOM2_WAD`) for the game and `--add FILE` for each add-on, also for DeHackEd patches.

Add-ons for the original Doom and Doom II work: levels, pictures, sprites, floors, sounds and music. If one has no first level, New Game starts at the first it has. Those that need a newer engine, such as Legacy of Rust, are shown dimmed. Not every such add-on says so. One that the game can't play stops it with a message.

Sigil and Sigil II work, with the Ultimate Doom, and so do other add-ons with more or bigger levels than the original could take. Their episodes are in the menu, in place of the game's own, as they ask for. An add-on can say what its levels are called, which music and sky they have, which comes next and how the story goes, in a lump called `UMAPINFO`, and its music can be MIDI, which plays on the same FM chip. Those with the kinds of lines and floors that Boom added don't work, nor do levels in the formats of Hexen and UDMF. A few levels of other add-ons have walls taller than 128, which repeat after that, as in the original.

DeHackEd patches work too. They change the rules: monsters, items, weapons, ammunition, sounds, cheats, par times and the game's texts. They come inside an add-on, or as a file whose name ends in `.deh` or `.bex`, which you put with the WADs and choose in the picker like any other add-on. With several, the later one wins. What Boom added to them works: texts, par times and actions by name. Where a patch says something the game doesn't understand or can't do, it prints which line, and does the rest. It can't do things and frames beyond the 137 and 967 of the original, as in patches for MBF21 or DSDHacked, or `INCLUDE`, which reads another file. A demo or a saved game needs the patches it was made with.

### Keys and mouse

These are the keys at first, those of 1994. You can choose others, as below.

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
| Alt+C | Crispy mode, or back |

| Mouse | Does |
|---|---|
| Move | turn, and walk forward and back |
| Left button | fire |
| Right button | strafe while held; double-click to open doors and use switches |
| Middle button | walk forward |
| Wheel | next and last weapon |

The game keeps the pointer while you play and lets go of it in the menu, when paused and between levels. The menu works by keyboard. If you'd rather the mouse only turned, turn that off on the page of keys and options.

#### Keys and options of your own

Press K in the picker. While you play, choose Quit Game (or press F10), then C and K. Esc goes back, one page at a time. If the picker doesn't show at the start, as there's only one game, `./blibbed --pick` shows it.

- Each thing you do can have two keys. Move to one, press Enter and then the key to use. Backspace takes a key away.
- 2 chooses W, A, S and D to walk, E to open doors, and turning with the mouse only. The arrows and Space still work. 1 goes back to the keys of 1994.
- The next and last weapon can have keys too.
- You can also choose to always run, and whether the mouse walks.

Esc, Tab, Enter, Pause, F1 to F12, `-`, `=` and 1 to 8 always do what they did. So do the letters of the map while it's open. The menu keeps the arrows and Enter, and the mouse buttons can't be changed. The keys are kept in `keys.json`, next to `settings.json`.

On a Mac:

- Alt is the Option key, so Option+Enter fills the screen and Option+C is Crispy mode.
- For F1 to F12, most Mac keyboards need Fn held down too, unless System Settings says otherwise.
- Two fingers up or down on a trackpad are the wheel.
- The shortcuts of macOS rest while the game has the pointer, as Ctrl with an arrow would go to another desktop instead of firing. They're back while you hold Command, so Command+Tab goes to another program and Command+Q quits.

Windows doesn't let a Linux window keep the pointer, so on Windows the Windows version is the one to play. The Linux version under WSL follows the pointer, and goes on turning while it's at or past the left or right edge. Play in full screen there, or clicks outside the window go to whatever is under them.

On the map, `=` and `-` zoom, 0 shows the whole level, F stops it following you so the arrows move it, G shows a grid, M marks the middle and C clears the marks.

Esc, then Options and Sound Volume, sets the volume of sounds and music.

Saved games are in `~/.local/share/blibbed`, in `%APPDATA%\Blibbed` on Windows, or in `~/Library/Application Support/Blibbed` on a Mac. Those of games other than Doom II, or with add-on levels, are in a folder each below that, in `games`. Next to them is `settings.json`, which keeps what you choose in the menu (volumes, messages, detail, screen size, mouse speed), the brightness you set with F11, Crispy mode, and the options you choose in the picker. Delete it to go back to the usual settings. On Linux and Windows, a folder from before 0.18.0, `doom-blood` or `Doom Blood`, gets the new name, with everything in it, the first time you play.

### Crispy mode

Blibbed looks and moves as Doom did in 1994, unless you turn Crispy mode on, with Alt+C while you play, C in the picker, or `--crispy`. It's named after [Crispy Doom](https://github.com/fabiangreffrath/crispy-doom), which does the same and more. It's kept for next time.

- The level is drawn at 640 by 400 instead of 320 by 200. The menus, the status bar, the messages and the map are as coarse as before.
- Everything moves smoothly between the 35 steps a second that the game takes, with as many frames as your display shows.
- In a wide window, and in full screen on a wide display, you see more of the level to the left and right, up to 32:9, where there are black bars otherwise. The middle shows what it did. The map, the melt and the stories fill the window too, and stone goes beside the status bar. So do pictures made for wide screens, which Steam's newer versions of the games have. Others keep their bars, and so does the picker.

The window starts at 16:9 if Crispy mode was on when you last played, and at 4:3 if not. Make it wider, or press Alt+Enter, to see more.

It also has extras, which are all off until you turn them on:

- **Crosshair:** a small mark in the middle of the view. You aim as before.
- **Level counts:** kills, items, secrets and time, on the map.
- **Secret found:** the game says so when you step into a secret area, unless you turned its messages off.
- **Coloured numbers:** health, armor and ammo are red below 25%, gold below 50% and green up to 100%. More than 100% is blue.
- **Numbers without the bar:** ammo, health, armor and keys show over the level when the view fills the screen.
- **See-through effects:** fireballs, explosions, puffs of smoke and the flash of a teleporter show some of what's behind them.
- **Coloured blood:** Barons of Hell and Hell Knights bleed green, and Cacodemons blue. Blood that's in the air when you load a saved game is red.
- **Mirrored corpses:** about half of the monsters fall the other way round.
- **Smooth light:** the level gets darker bit by bit with distance, instead of in bands.
- **Brightmaps:** lamps, lit switches, exit signs, screens and some monsters' eyes shine in the dark. Which ones goes by the names and colours of the games' own pictures, so an add-on's own don't.

To choose, press X in the picker. While you play, choose Quit Game (or press F10), then C and X. That page has the parts above too, so you can have only some of them.

Crispy mode changes only what you see: the rules, demos and saved games are the same.

### Demos and other rules

`./blibbed --record FILE` records what you do to `FILE.lmp`, in the folder you start it from, until you press Q or quit. It starts on the first level at once, or where `--warp` and `--skill` say. If you play with Q, quit instead. It never writes over a file. `--demo FILE` plays it again. It has to be the same game, with the same add-ons. The files are in the format of Doom 1.9.

`--fast` makes monsters faster, `--respawn` brings them back and `--no-monsters` leaves them out, in every game you start or load until you quit or change to another in the picker.

## Speed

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

## Stages

1. **Done:** Blood finds the WAD, runs the main loop and translates the keys.
2. **Done:** move the engine to Blood, checking each piece against the C version.
   - [x] Fixed-point maths (`src/fixed.blood`)
   - [x] WAD files and lumps (`src/wad.blood`)
   - [x] Renderer (`src/view.blood` and the files it names)
   - [x] Game logic: monsters, weapons, doors, damage, saved games and the rest of the rules (`src/play/`)
   - [x] Settings (`src/settings.blood`)
   - [x] Menus, status bar and cheats (`src/menu.blood`, `src/bar.blood`, `src/cheats.blood`)
   - [x] Map and messages (`src/map.blood`, `src/messages.blood`, `src/names.blood`)
   - [x] The screens between levels and the endings (`src/scores.blood`, `src/ending.blood`, `src/stories.blood`)
   - [x] The melt from one screen to the next, the drawing of each frame, the title screen, demos and start-up (`src/melt.blood`, `src/display.blood`, `src/title.blood`, `src/demos.blood`, `src/start.blood`)
   - [x] The game itself: new games, input, loading and saving, and the loop that runs the tics (`src/game.blood`, `src/input.blood`, `src/play/rebirth.blood`, `src/loop.blood`)
   - [x] Memory, drawing pictures on the screen, the tables of monsters, weapons, sounds and angles, and the clock, options, files and quitting (`src/zone.blood`, `src/patches.blood`, `src/video.blood`, `src/play/states.blood`, `src/play/kinds.blood`, `src/sound/names.blood`, `src/angles.blood`, `src/clock.blood`, `src/options.blood`, `src/files.blood`, `src/leaving.blood`)
   - [x] The variables and structures that the pieces share, what joins the pieces, and the scripted runs that test it all (`src/play/layout.blood`, `src/links.blood`, `src/memory.blood`, `src/events.blood`, `src/replay.blood`, `src/tour.blood`)
3. **Done:** sound and music, all in Blood (`src/sound/`): the mixer, the music player, and a copy of the FM chip in a Sound Blaster, so the music sounds as it did in 1994.
4. **Done:** a Windows version (`tools/build-windows`).
5. **Done:** the window, the keys, the mouse and the speakers, in place of SDL2 (`src/host/`). There is no C left in this repository. On Linux it speaks to the X server and the sound server itself, and on Windows it calls the functions that come with Windows.
6. **Done:** a macOS version (`tools/build-mac`), for Apple silicon. The window is AppKit's and the sound goes through Core Audio, both called from Blood.

## Check a change

```sh
tools/env blood test
tools/compare
```

`tools/compare` plays the same input through this tree and through an earlier version, and compares every frame (the picture, and the state of every monster, door, player and so on), every sound that starts, changes or stops, and everything it prints. The earlier version is the tag `c-data`, the last with the variables and structures that the pieces share, and what joins the pieces, in C. `tools/compare c-core` uses the last with memory, drawing, the tables of monsters and what talks to the system in C, `c-game` the last with new games, input, loading, saving and the loop in C, `c-screens` the last with the sound rules, menus, status bar, map, messages, scores and endings in C, and `c-logic` the last with the game logic in C. Those differ in the runs that need something they lack, such as the mouse or sound. It uses the demos in each game WAD you have, plus scripted runs that save and load, go through every view size and detail, and play four players at once. Some open every menu, answer every question, name saved games and type the cheats, or press those keys at random. Others move, zoom and mark the map, open it on every level, and have four players talk to each other. Others finish level after level with made-up scores, and sit through every ending. Others hold keys, move the mouse and click at random while the clock jumps, or have players die and come back where their starts are taken, turned or missing. Others leave the title screen alone until it comes round again, open menus while one screen melts into another, record demos, play demos from other versions, and start the game with each of the original's options. Others run it short of memory, spoil pictures in a WAD, and go past the limits that the original broke. For some of these it also makes other games' WADs, such as the shareware and three-episode versions of Doom, by hiding or adding names in a copy, which it deletes afterwards. In others, `src/tour.blood` sets off every kind of switch, monster, item and weapon. Saved games and recorded demos must match too, and in two of the runs, everything the speakers would play. Replays use a clock that only moves with the game, so they are exact and run faster than real time. They play nothing aloud.

`tools/compare-crispy` plays every level and demo with Crispy mode and all its extras and without, and compares the state of the game and its sounds. The windows for those have different shapes. `tools/compare-change` checks that a game is the same after another one, in the same run, as it is on its own. Both work on a Mac too, with `DOOM_WADS` set to the folder that has `DOOM.WAD`.

`tools/compare-levels` writes the games' levels again as add-ons in the forms that bigger ones need, and checks that they play the same as before. If Sigil and other add-ons from Steam's newer versions of the games are there, it plays those with Crispy mode and without, and with the Windows program also with this tree's Linux one.

`tools/compare-dehacked` makes DeHackEd patches at random and plays them through this tree and through the last version with the rules in C, with the same changes made to its tables directly, and compares every frame. `-n` says how many patches, and `-s` with which to start. Give it the Windows program to test that instead.

`tools/hashes save FILE` plays the same scripts, some of them in Crispy mode too, and writes the hashes of every frame, and what else came out, to a file. `tools/hashes check FILE` plays them on another computer and compares. That is how the Mac, where `tools/compare` can't build the older versions, is checked against Linux. Both computers need the same WADs. Give it a tag to play that version instead of this tree, as in `tools/hashes save FILE v0.20.0`. The file has nothing of the games in it.

`tools/compare windows EXE` plays the same games through the Windows program and this tree's Linux one. Run it straight after `tools/build-windows`.

The FM chip and the music player were also checked against their C originals, outside this repository: four minutes of each of the 137 songs in Doom, Doom II, TNT and Plutonia, with volume changes and pauses, came out the same to the last sample.

## Versions

`./blibbed --version` shows the version and build, such as `0.24.0 (build 58, 1a2b3c4)`. The build is the number of commits, then the commit; a `+` means there were changes since. [CHANGELOG.md](CHANGELOG.md) lists what's in each version, and each is tagged, as in `v0.20.0`.

## Layout

- `src/`: the Blood program, with the game's rules in `src/play/` and its sound in `src/sound/`. For tests, `src/replay.blood` runs scripted keys and saves or hashes frames and records sound, and `src/tour.blood` sets things off.
- `src/finder.blood` finds the WADs, and `src/picker.blood` shows the picker, with the letters in `src/letters.blood`. `src/change.blood` goes from one game to another.
- `src/dehacked.blood` reads DeHackEd patches and makes their changes.
- `src/levels.blood` reads what add-ons say about their levels. `src/play/nodes.blood` has what bigger levels need.
- `src/bindings.blood`: which keys do what, and `src/controls.blood`, the picker's page to choose them.
- `src/crispy.blood`: Crispy mode, which draws the level on a finer picture of its own, and works out where things are between the steps. `src/wide.blood` has what a wide window shows beside the screen, `src/extras.blood` the extras, `src/lights.blood` the two of them about light, with the lists of what shines, and `src/choices.blood` the picker's page for all that.
- `src/host/`: what it asks of the system. `window.blood` is the window, with `x11.blood` for Linux, `windows.blood` for Windows and `mac.blood` for macOS; `speakers.blood` is the sound for all three; `system.blood` has the clock, printing, and the one block of memory that holds the game's variables, as Blood has none outside functions; `calls.blood` lists the system's functions.
- `tools/build`: builds the game
- `tools/build-windows`: tests and builds the Windows version, from WSL
- `tools/build-mac`: tests and builds the Mac app, draws its icon and signs it without a name, on a Mac
- `tools/layout`: writes `src/play/layout.blood`, which says where each variable and each part of a structure is in that memory, and `src/links.blood`, through which one part of the game asks another to do something. Its lists say what there is.
- `tools/charts`: draws the chart above, `docs/speed.svg`
- `tools/try-blood`: tries another version of Blood, and checks that the game is the same with it
- `tools/env`: runs a command with the Clang that Blood needs, and writes `src/build.blood`, which says which build it is

## Changes to the engine

The engine is [doomgeneric](https://github.com/ozkl/doomgeneric) at `e257a095`. The changes were made on 2026-12-23 and 2026-12-24, and everything in it is now Blood or gone. `m_fixed.c`, `w_wad.c`, `w_file.c`, `w_file_stdc.c`, the renderer (`r_*.c`), `m_random.c`, the game logic (`p_*.c`), sound (`s_sound.c`, `i_sound.c`), the menus (`m_menu.c`), the status bar (`st_stuff.c`, `st_lib.c`), the map (`am_map.c`), the messages (`hu_stuff.c`, `hu_lib.c`), the cheats (`m_cheat.c`), the screens between levels (`wi_stuff.c`), the endings (`f_finale.c`), the melt (`f_wipe.c`), start-up and the title screen (`d_main.c`, `d_iwad.c`, `d_net.c`, `w_main.c`, `doomgeneric.c`), the game itself with its demos and keys (`g_game.c`, `m_controls.c`) the loop that runs it (`d_loop.c`), memory (`z_zone.c`), drawing pictures (`v_video.c`), the screen, clock, keys and quitting (`i_video.c`, `i_timer.c`, `i_input.c`, `d_event.c`, `i_system.c`), options and files (`m_argv.c`, `m_misc.c`), the tables (`info.c`, `sounds.c`, `d_items.c`, `tables.c`), and the variables and structures (`doomstat.c` and the headers) are now Blood. So are the settings, in place of `m_config.c` and the code in other files that fed it. `dstrings.c` is gone, as its words are in `src/menu.blood`. `mus2mid.c`, `memio.c`, `d_mode.c`, `i_endoom.c`, `statdump.c`, `w_checksum.c`, `sha1.c`, `i_joystick.c`, `i_cdmus.c`, `i_scale.c`, `m_bbox.c`, `dummy.c`, the network's headers (`net_*.h`) and others that nothing includes are gone, as nothing uses them. `doomdef.c` was empty. The tags in Git show each step. What works differently from doomgeneric:

- `i_system.c`, before it became `src/leaving.blood`: choosing Quit ends the program.
- `i_system.c`, too: an error while quitting ends the program instead of repeating forever.
- `i_system.c`, too: on Windows and macOS, an error shows in a box only if there is no console to print it in.
- `d_main.c`, before it became `src/start.blood`: a demo's name is kept, so the game no longer crashes when the demo ends.
- `i_video.c`, before it became `src/video.blood`: the screen starts black instead of with whatever was in memory. The option `-gfxmode` is gone, as its only other choice garbled the window. `-scaling` takes 1 or 2 and stops at anything else, instead of writing past the end of the window's picture.
- `w_wad.c`, before it became `src/wad.blood`: the option `-merge`, which `--add` and the picker use, puts an add-on's sprites and floors among the game's. `-file` works as it did.
- DeHackEd patches work, which the C engine here was built without. Where a patch made the original crash, the game goes on or stops with a message: when frames follow or start each other without end, when a monster that shoots has a speed of 0, when a thing weighs nothing, when a monster has a frame that does what only a weapon can, and when you load a game that was saved after the patch made the player's own body go away.
- `m_menu.c`, too: with those add-ons, New Game starts at the first level they have in the episode. The question about quitting also offers another game.
- `v_video.c`, before it became `src/patches.blood`: pictures for wide screens, as in Steam's newer versions of the games, show their middle instead of stopping the game, or all that fits in a wide window in Crispy mode. The rabbit at the end of the third episode walks on through both of its pictures when one is wide.
- `z_zone.c`, before it became `src/zone.blood`: a gap of zeros after each block, so textures that read past their end don't flicker.
- `r_data.c`, before it became `src/textures.blood`: holes in a texture are cleared, for the same reason.
- `p_saveg.c`, before it became `src/play/saves.blood`: saved games hold no memory addresses.
- `z_zone.c`, too: memory for a level's moving parts starts as zeros, so runs can be compared. `-mb` takes 1 to 2047. With add-ons, there are 128 MB unless it says otherwise.
- `p_setup.c`, before it became `src/play/level.blood`: a level can have up to 65535 lines, sides, corners and parts of sides, twice what the original took. Its nodes can also have 32-bit numbers, as DeePBSP and ZDBSP write them, packed or not. For a level without a block map, or with one too big for its numbers, the game makes one. Nodes that lead nowhere, or round in circles, stop it with a message instead of crashing it.
- `p_plats.c`, `p_switch.c`, `p_spec.c`, `p_enemy.c` and `g_game.c`, too: where the original stopped, there can be 1024 moving lifts, 256 pressed switches, 8192 scrolling walls and 1024 places for the last boss to send monsters, and a saved game can be of any size.
- In levels from add-ons, more walls, floors and sprites can show at once, also outside Crispy mode, and a shot can meet 8192 things and lines and a step can touch 256 special lines without writing over anything. While a demo plays or is recorded, the last two are as in the original.
- `UMAPINFO` is read, from add-ons only, as are the lists of animations and switches that Boom added, `ANIMATED` and `SWITCHES`. Without `UMAPINFO`, episodes from the fifth on use the sky, music and pictures that are named after them.
- `r_sky.c` and `r_data.c`, too: a sky can be taller than 128 and of any width.
- `i_oplmusic.c`, before it became `src/sound/music.blood`: it also plays MIDI files, through `src/sound/midi.blood`, and follows how loud they say a note is for now, which Chocolate Doom leaves out.
- `info.c`, before it became `src/play/states.blood` and `src/play/kinds.blood`: what each state does is a number that `src/play/actions.blood` knows, not a function.
- `p_maputl.c` and `p_map.c`, before they became `src/play/geometry.blood` and `src/play/move.blood`: in the game's own levels, a shot meets at most 189 things and lines, and a step touches at most 20 special lines. More than that wrote over other variables, and could crash the game. What the original did past its own limits of 128 and 8, which some demos need, is as it was. That could leave it going round in circles for ever, and now it stops with a message.
- `p_enemy.c`, before it became `src/play/monsters.blood`: the last boss of Doom II no longer crashes on a map with nowhere to send its monsters.
- `i_timer.c`, before it became `src/clock.blood`: quitting waits for the last sound, as in the original. The clock no longer starts again from 0 after 34 hours.
- `s_sound.c`, before it became `src/sound/sounds.blood`: the number of sounds at once isn't a setting. It is always eight, as in the original.
- `i_input.c` and `g_game.c`, before they became Blood: the mouse works, one event for each tic, with none of its movement lost. `src/mouse.blood` makes the events.
- `m_menu.c`, before it became `src/menu.blood`: the mouse doesn't work the menu. The Blood menu also has no joystick, no choice of keys, which is in the picker, and no mode for testing the controls, as nothing here could turn those on.
- `wi_stuff.c`, before it became `src/scores.blood`: nothing frees the pictures of the screens between levels, as each one is loaded when it's drawn.
- `g_game.c`, before its demos became `src/demos.blood`: a demo that is cut short ends there, and a lump too short to be a demo is refused, instead of reading on through memory. Recorded demos say 1 for the options `-respawn`, `-fast` and `-nomonsters`, not where those were on the command line.
- `d_main.c`: `-loadgame` stops with a message if there is no such saved game, instead of crashing. `-testcontrols`, `-devparm` and `-statdump` are gone, as they did nothing here, and so are searching for a WAD, which `src/main.blood` does, and what a demo needed to be longer than the original allowed, as nothing could turn that on.
- `v_video.c`, before it became `src/patches.blood`: the box for testing the mouse is gone with `-testcontrols`, and so is what drew for other games.
- `i_system.c`, `i_video.c`, too: the banners and the window's name are in `src/start.blood`.
- `m_controls.c`, too: the keys can be chosen, and running can be the usual. `src/bindings.blood` has them now.
- `g_game.c`, too: with `--fast`, `--respawn` and `--no-monsters`, the games that the menu starts and that you load have those rules too. The original's `-fast` made monsters faster again each time you loaded a game, until it hung.
- `m_controls.c`, before it became part of `src/input.blood`: the mouse wheel changes weapons, and fire, use and strafe have their original keys again.
- `g_game.c`, before it became `src/game.blood`: joysticks, keys for the next and last weapon, and taking pictures of the screen are gone, as nothing here could start them. So is checking that computers in a network game agree, as nothing here connects any. A deathmatch where one of the first players is missing no longer crashes as it starts.
- The renderer, `d_loop.c` and `f_wipe.c`, too: Crispy mode, when it's on, draws the level twice as fine, wider in a wide window, and frames between the steps of the game. The map is wider then too. More walls, floors and sprites can show at once then. Its extras change how some things look and add a few numbers and words, if you turn them on.
- `d_loop.c`, before it became `src/loop.blood`: keeping several computers in step is gone, for the same reason. The game no longer freezes after 17 hours, when the C ran out of room to count the time. Without Crispy mode's smoother motion, each step of the game is drawn once. The C drew the last picture again when it was time for the next step, so spectres shimmered twice as fast.

## Licence

GPL-2.0, like the Doom source it comes from. See [LICENSE](LICENSE).

- `src/sound/music.blood` follows `i_oplmusic.c` from [Chocolate Doom](https://github.com/chocolate-doom/chocolate-doom) by Simon Howard and others, GPL-2.0 or later.
- The letters of the picker, in `src/letters.blood`, are from font8x8 by Daniel Hepper and Marcel Sondaar, which is in the public domain.
- `src/sound/opl.blood` follows [Nuked OPL3](https://github.com/nukeykt/Nuked-OPL3) 1.8 by Nuke.YKT, LGPL-2.1 or later.
