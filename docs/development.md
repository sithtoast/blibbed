# Development

[AGENTS.md](../AGENTS.md) has the rules for changing the code. They're written for coding agents, but hold for people too.

- [Build](#build)
- [Check a change](#check-a-change)
- [Versions](#versions)
- [Layout](#layout)
- [How it was moved to Blood](#how-it-was-moved-to-blood)

## Build

```sh
tools/build
./blibbed
```

That needs the version of [Blood](https://github.com/anomalyco/blood) that `package.blood` names under `toolchain`. If you have another, it says how to get that one beside it. The first build fetches [Ferritin](https://github.com/sithtoast/ferritin), the version that `package.lock` names, from GitHub. The program uses no libraries but the C library, and on a Mac those of the system. On Windows and Linux it asks the system for Vulkan only when the graphics chip has to draw, and on Linux for `libxcb` too.

For Windows, run `tools/build-windows` in WSL. It fetches Ferritin too, and makes a folder, `src\blibbed\app` in your Windows home, with `blibbed.exe`, which needs no other files. The top of the script says what has to be installed.

For a Mac, run `tools/build-mac` there. It makes `Blibbed.app`, to double-click or put in Applications. It needs Apple silicon, macOS 15 or later, [Blood](https://github.com/anomalyco/blood) and Apple's Command Line Tools. The app isn't signed by a known developer. On the Mac that made it, it just opens. On another, macOS refuses at first: try to open it once, then open System Settings, then Privacy & Security, and choose Open Anyway.

## Check a change

```sh
tools/env blood test
tools/compare
```

### `tools/compare`

This plays the same input through this tree and through an earlier version. It compares every frame (the picture, and the state of every monster, door, player and so on), every sound that starts, changes or stops, and everything it prints. Saved games and recorded demos must match too, and in two of the runs, everything the speakers would play.

The earlier version is a tag. Each is the last that had these parts in C:

| Tag | Still in C |
|---|---|
| `c-data`, the usual one | the variables and structures that the pieces share, and what joins the pieces |
| `c-core` | memory, drawing, the tables of monsters and what talks to the system |
| `c-game` | new games, input, loading, saving and the loop |
| `c-screens` | the sound rules, menus, status bar, map, messages, scores and endings |
| `c-logic` | the game logic |

To use another than the usual one, name it, as in `tools/compare c-core`. Those differ in the runs that need something they lack, such as the mouse or sound.

It plays the demos in each game WAD you have, and scripted runs that:

- save and load, go through every view size and detail, and play four players at once
- open every menu, answer every question, name saved games and type the cheats, or press those keys at random
- move, zoom and mark the map, open it on every level, and have four players talk to each other
- finish level after level with made-up scores, and sit through every ending
- hold keys, move the mouse and click at random while the clock jumps
- have players die and come back where their starts are taken, turned or missing
- leave the title screen alone until it comes round again, and open menus while one screen melts into another
- record demos, play demos from other versions, and start the game with each of the original's options
- run it short of memory, spoil pictures in a WAD, and go past the limits that the original broke
- set off every kind of switch, monster, item and weapon, with `src/tour.blood`

For some of these it also makes other games' WADs, such as the shareware and three-episode versions of Doom, by hiding or adding names in a copy, which it deletes afterwards. Replays use a clock that only moves with the game, so they are exact and run faster than real time. They play nothing aloud.

### The other checks

`tools/compare-crispy` plays every level and demo with Crispy mode and all its extras and without, and compares the state of the game and its sounds. It plays Heretic too, if `HERETIC_WAD` or Steam has that. The same goes for Hexen, with `HEXEN_WAD`. With `tools/compare-crispy ./blibbed heretic` it plays only that one. The windows for those have different shapes. `tools/compare-change` checks that a game is the same after another one, in the same run, as it is on its own. Both work on a Mac too, with `DOOM_WADS` set to the folder that has `DOOM.WAD`. `tools/compare-change` also goes between Doom and Heretic, if `HERETIC_WAD` or Steam has that.

`tools/compare-net` plays games of two to four players, each in a program of their own on this computer, and checks that every tic is the same for all of them. If you have Heretic or Hexen, some are of those. Some have a bad network between them, that loses, repeats and delays packets. Only the last moves of a player who leaves such a game may differ, as they can get lost. It takes about a minute and a half, as these games really wait for each other. Run it after a change to `src/net/`, `src/loop.blood` or the rules of the game. `tools/env blood test` plays such games too, with only the network's part and all of it in memory.

`tools/compare-levels` writes the games' levels again as add-ons in the forms that bigger ones need, and checks that they play the same as before. If Sigil and other add-ons from Steam's newer versions of the games are there, it plays those with Crispy mode and without, and with the Windows program also with this tree's Linux one. It also plays every level, and Heretic's if `HERETIC_WAD` or Steam has that, with an add-on that only has the walls, each made of its patches twice: that must look as it does when the add-on has the level too.

`tools/compare-dehacked` makes DeHackEd patches at random and plays them through this tree and through the last version with the rules in C, with the same changes made to its tables directly, and compares every frame. `-n` says how many patches, and `-s` with which to start. Give it the Windows program to test that instead.

`tools/heretic` compares Heretic with a reference made from Chocolate Doom's C, which isn't in this repository. `tools/heretic levels` compares the tables, and the whole state of the game as each level starts, for every difficulty, alone, with others and in a deathmatch. `tools/heretic states` plays scripts in both, and compares every picture, the state after every tic, every sound that starts, changes or stops, and each sample of what the speakers would play. They are the three demos of the game, demos made at random for several players, and scripts in which a tour tries every line, item, weapon, monster and artifact, in every level and in views of every size. Others go through the title pages, the menus, the map, the cheats, the chat, the scores and the stories, and some play each level's song for two or three minutes, with volume changes and a pause. Others save and load games, in every level, and record demos. Those files must be the same too, byte for byte. `tools/heretic swap` has each program go on with the other's saved games and play the other's demos, and compares what comes of it. `tools/heretic add-ons` plays add-ons in both: every level in the place of another, pictures, sprites, floors, sounds and songs changed for others, and the levels of Steam's newest version that need no newer engine. It makes those itself, and keeps none. For `UMAPINFO`, one says what the game does anyway, also for each episode's last boss, story and line in the menu, one gives levels other songs and skies, where the C gets those under each other's names, and one goes through levels in another order, with stories in between and a boss whose death is the way out, which the songs that start show. Blibbed has the option `-cramped` there, which is only for this: it keeps the original's limits in an add-on's levels too. Then it plays them again in Blibbed without that, as people do, and each game must go on to its end. `tools/heretic patches` makes up patches at random for each version of Heretic, 12 for each, and compares the tables, how levels start, and games played with them. Some only have changes that leave a game to play, and some put anything anywhere, for the tables. A third of them are inside an add-on for Blibbed. Games that stop the C, or come out otherwise in its two builds, are listed and left out. `tools/heretic repeat` plays scripts in the reference alone, and checks that everything comes out the same twice, whatever was in memory before. `tools/heretic cover` says how much of the C they reach.

`tools/hexen levels` does the same for Hexen: for all five difficulties, each class, alone, with others, without monsters and in a deathmatch. It compares the state of the game, and what each level is made of, with its polyobjects, scripts and starts. The reference has its sounds off there, as Hexen draws random numbers for the pitch of each sound that is heard. `tools/hexen states` plays scripts in both, in every level, and compares every picture, the state after every tic and every sound: walking, flying and looking everywhere, with the light of torches, and views of every size. In some of them lines and scripts are set off all over the level, and specials with any numbers. In others a tour brings in every monster, item, weapon and artifact, and has players and monsters die in every way, be turned into pigs, and play beside others who stand still. Some show the status bar and the map, and type the cheats. Others travel through the levels of each hub and back, alone and with others, die and come back, save and load all over, and go on to the next hub or the end, with the pictures, stories and sums in between. Others, as for Heretic, go through the titles, the game's demos and those made for several players, the menus, new games as each class, the chat, songs, volumes and pauses, and record demos. Each file they save must be the same too, byte for byte. `tools/hexen swap` has each program go on with the other's saved games and play the other's demos. `tools/hexen add-ons` plays add-ons in both: levels in the place of others, pictures, floors, sounds, songs and lists of text changed for others, all made from the game's own WAD and not kept, and Deathkings of the Dark Citadel with its hubs, demos, menus and endings. Where the C stops, the game is compared until then. What comes out otherwise in the C's two builds is left out, and its number is printed. Then it plays them again in Blibbed without `-cramped`, as for Heretic. `tools/hexen repeat` plays them in the two builds of the reference, which must agree, and `tools/hexen cover` says how much of the C they reach.

`tools/hashes save FILE` plays the same scripts, some of them in Crispy mode too, and writes the hashes of every frame, and what else came out, to a file. `tools/hashes check FILE` plays them on another computer and compares. That is how the Mac, where `tools/compare` can't build the older versions, is checked against Linux. Both computers need the same WADs. Give it a tag to play that version instead of this tree, as in `tools/hashes save FILE v0.20.0`. The file has nothing of the games in it.

`tools/compare windows EXE` plays the same games through the Windows program and this tree's Linux one. Run it straight after `tools/build-windows`.

The FM chip and the music player were also checked against their C originals, outside this repository: four minutes of each of the 137 songs in Doom, Doom II, TNT and Plutonia, with volume changes and pauses, came out the same to the last sample.

## Versions

`./blibbed --version` shows the version and build, such as `0.25.0 (build 68, 1a2b3c4)`. The build is the number of commits, then the commit; a `+` means there were changes since. The second line has the versions of Ferritin and Blood that it's made with, which `tools/env` takes from `package.blood`. On a Mac, **About Blibbed** shows all that too. [CHANGELOG.md](../CHANGELOG.md) lists what's in each version, and each is tagged, as in `v0.20.0`.

## Layout

- `src/`: the Blood program, with the game's rules in `src/play/` and its sound in `src/sound/`. For tests, `src/replay.blood` runs scripted keys and saves or hashes frames and records sound, and `src/tour.blood` sets things off.
- `src/finder.blood` finds the WADs, and `src/picker.blood` shows the picker, with the letters in `src/letters.blood`. `src/change.blood` goes from one game to another.
- `src/dehacked.blood` reads DeHackEd patches and makes their changes. `src/heretic/patches.blood` reads those for Heretic, and has where each text and action was in its three versions.
- `src/levels.blood` reads what add-ons say about their levels. `src/play/nodes.blood` has what bigger levels need.
- `src/bindings.blood`: which keys do what, and `src/controls.blood`, the picker's page to choose them. What only Heretic has comes after the rest, and has a page of its own.
- `src/crispy.blood`: Crispy mode, which draws the level on a finer picture of its own, and works out where things are between the steps. `src/wide.blood` has what a wide window shows beside the screen, `src/extras.blood` the extras, `src/lights.blood` the two of them about light, with the lists of what shines, and `src/choices.blood` the picker's page for all that.
- `src/chip.blood`: a trial that draws the level with the graphics chip, through Ferritin: with Metal on a Mac, and with Vulkan on Windows and Linux. Its shaders are written once, in Metal's language, and Ferritin makes those for Vulkan from them while the game runs. It knows only a part of that language, and `tools/env blood test` says whether a change to them stays in it. Alt+G switches it on and off in Crispy mode, and `BLIBBED_CHIP=1` starts with it on, for tests, which on Linux also takes a driver that draws with the processor. In a window on Windows and Linux, it draws in a window of its own inside the game's, which is hidden while the processor draws. A replay on Linux needs no display for it. With `BLIBBED_CHIP=both` the processor goes on drawing, and in a replay with `BLIBBED_HASHES` set, `shot FILE` saves its picture and `chipshot FILE` the chip's, to compare them. What Heretic mixes with the level, such as the boxes for artifacts, `letters.blood` notes with `add_veil`, as the level isn't there yet when the chip draws it.
- `src/overlay.blood`: the page of Crispy mode's options while you play.
- `src/others.blood`: the picker's page for playing with others.
- `src/net/`: playing with others. `messages.blood` has what goes over the network, `link.blood` one connection, `client.blood` and `server.blood` a player's end and the host's. They don't touch the network, only `net.blood` does, so `trial.blood` can test them in memory. `src/sums.blood` tells whether players have the same WADs.
- `src/heretic/`: what Heretic has of its own, in a namespace of its own: its tables of states, things, weapons, sounds and songs, how its levels start, all its rules, all it shows, and which of its sounds are heard. `weapons.blood`, `missiles.blood`, `monsters.blood`, `bosses.blood` and `chickens.blood` have what fights, and `actions.blood` says which action does what. `drawing.blood` has what it draws in another way: skies, floors, things that can be seen through and the border, and puts a frame together. `bar.blood`, `map.blood`, `menu.blood`, `chat.blood`, `cheats.blood`, `scores.blood` and `story.blood` have the rest of the screen, `letters.blood` writes on it, and `stories.blood` has the names of the levels and the stories. `sounds.blood` has its rules for sounds, and `src/sound/` plays them, as it does Doom's. Its music needs an older version of the music player, which `src/sound/music.blood` can be too. `saves.blood` has how its players and things are written in saved games, and `src/play/saves.blood` does the rest. `guises.blood` has what the extras of Crispy mode do there, and `lights.blood` which of its pictures have parts that shine in the dark. `src/chip.blood` draws its levels with the graphics chip, and asks `drawing.blood` for what is different: the skies, how far floors have moved, and which things are hidden, seen through or in a liquid. It shares everything else with Doom, whose code asks `is_heretic()` where they differ. `trial.blood` loads every level for `tools/heretic levels` and has the hash of the game's state, `tour.blood` is its tour, and `sums.blood` checks the tables.
- `src/hexen/`: the same for Hexen, in a namespace of its own too. It uses Heretic's menu, chat, letters and ways to draw and to mix sounds, where those are alike. `states.blood`, `kinds.blood`, `weapons.blood` and `names.blood` have its tables, and `words.blood` reads those that are in its WAD, in lumps of text: sounds, what is heard when something moves, levels, and the pictures that change. `level.blood` starts a game and fills a level, `drawing.blood` has what it draws in another way, `player.blood`, `move.blood` and `things.blood` how players and things move, `dropped.blood` the waves and splashes where things fall, `tics.blood` what happens in a tic, `polyobjects.blood` puts together the walls that move as one and `polymoves.blood` moves them, `floors.blood`, `ceilings.blood`, `doors.blood`, `lifts.blood` and `lights.blood` have what sectors do, `lines.blood` what the specials of lines do, `scripts.blood` loads and runs a level's scripts, `summons.blood` has what scripts and lines do with things, `teleports.blood` the teleporters, `sequences.blood` what is heard while something moves, and `messages.blood` what players are told. `damage.blood` has harm, death and armor, `items.blood` what is picked up, `artifacts.blood` what those do, and `pigs.blood` who is turned into one. `weapons.blood` has what weapons share, `fighter.blood`, `cleric.blood` and `mage.blood` those of each class, and `missiles.blood` what flies. `monsters.blood` has what monsters share and most of them, `serpents.blood`, `dragon.blood`, `minotaur.blood`, `sorcerer.blood` and `korax.blood` the others, `deaths.blood` how things end, `objects.blood` what else does something in a level, such as bells, bats and fog, and `actions.blood` which state does what. `bar.blood` is the status bar and `cheats.blood` the cheats. `hubs.blood` leads from one level to another and back to one as it was left, which `saves.blood` keeps in files, like the saved games. `menu.blood` has what Hexen's menu has of its own, such as the classes, and `sounds.blood` what its sounds do otherwise than Heretic's. `between.blood` is what is shown between two hubs, and `story.blood` the end. For Crispy mode, `gliding.blood` has polyobjects between two tics, `guises.blood` the extras and `shining.blood` what shines in the dark. `trial.blood`, `tour.blood` and `sums.blood` are for tests.
- `src/host/`: what it asks of the system. `window.blood` is the window, with `x11.blood` for Linux, `windows.blood` for Windows and `mac.blood` for macOS; `speakers.blood` is the sound for all three; `system.blood` has the clock, printing, and the one block of memory that holds the game's variables, as Blood has none outside functions; `calls.blood` lists the system's functions.
- `tools/build`: builds the game
- `tools/build-windows`: tests and builds the Windows version, from WSL
- `tools/build-mac`: tests and builds the Mac app, draws its icon and signs it without a name, on a Mac
- `tools/layout`: writes `src/play/layout.blood`, which says where each variable and each part of a structure is in that memory, and `src/links.blood`, through which one part of the game asks another to do something. Its lists say what there is. Doom, Heretic and Hexen have the same memory. What only Heretic has comes after Doom's in each structure, and what only Hexen has after that. The numbers of their things go in `src/heretic/layout.blood` and `src/hexen/layout.blood`.
- `tools/charts`: draws the chart in the README, `docs/speed.svg`
- `tools/try-blood`: tries another version of Blood, and checks that the game is the same with it
- `tools/env`: runs a command with the Clang that Blood needs, and writes `src/build.blood`, which says which build it is

## How it was moved to Blood

In this order:

1. The start: Blood finds the WAD, runs the main loop and translates the keys.
2. The engine, with each piece checked against the C version:
   - Fixed-point maths (`src/fixed.blood`)
   - WAD files and lumps (`src/wad.blood`)
   - Renderer (`src/view.blood` and the files it names)
   - Game logic: monsters, weapons, doors, damage, saved games and the rest of the rules (`src/play/`)
   - Settings (`src/settings.blood`)
   - Menus, status bar and cheats (`src/menu.blood`, `src/bar.blood`, `src/cheats.blood`)
   - Map and messages (`src/map.blood`, `src/messages.blood`, `src/names.blood`)
   - The screens between levels and the endings (`src/scores.blood`, `src/ending.blood`, `src/stories.blood`)
   - The melt from one screen to the next, the drawing of each frame, the title screen, demos and start-up (`src/melt.blood`, `src/display.blood`, `src/title.blood`, `src/demos.blood`, `src/start.blood`)
   - The game itself: new games, input, loading and saving, and the loop that runs the tics (`src/game.blood`, `src/input.blood`, `src/play/rebirth.blood`, `src/loop.blood`)
   - Memory, drawing pictures on the screen, the tables of monsters, weapons, sounds and angles, and the clock, options, files and quitting (`src/zone.blood`, `src/patches.blood`, `src/video.blood`, `src/play/states.blood`, `src/play/kinds.blood`, `src/sound/names.blood`, `src/angles.blood`, `src/clock.blood`, `src/options.blood`, `src/files.blood`, `src/leaving.blood`)
   - The variables and structures that the pieces share, what joins the pieces, and the scripted runs that test it all (`src/play/layout.blood`, `src/links.blood`, `src/memory.blood`, `src/events.blood`, `src/replay.blood`, `src/tour.blood`)
3. Sound and music, all in Blood (`src/sound/`): the mixer, the music player, and a copy of the FM chip in a Sound Blaster, so the music sounds as it did in 1994.
4. A Windows version (`tools/build-windows`).
5. The window, the keys, the mouse and the speakers, in place of SDL2 (`src/host/`). There is no C left in this repository. On Linux it speaks to the X server and the sound server itself, and on Windows it calls the functions that come with Windows.
6. A macOS version (`tools/build-mac`), for Apple silicon. The window is AppKit's and the sound goes through Core Audio, both called from Blood.

The tags in Git show each step. [What works differently](engine-changes.md) from the C engine is on a page of its own.
