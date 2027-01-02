# Changelog

Versions follow the port's progress: a new minor version for each part of the engine that moves to Blood. The build number is the number of commits, so it goes up with every change. `./blibbed --version` shows both.

## Unreleased

- Hexen can have add-ons: levels with their scripts, pictures, sprites, floors, sounds, music, and what they say in `MAPINFO` and Hexen's other lists. Deathkings of the Dark Citadel works, which comes with Steam's Heretic + Hexen. The picker finds it there and shows which add-ons are for Hexen, and `--add` and network games take them too. Those that need a newer engine are shown dimmed. DeHackEd patches don't work in Hexen.
- In Hexen, a script that never waits ends after two million orders instead of freezing the game, as two in Deathkings could. Something that bounces off a wall before anything has touched one no longer stops the game. And a line that waits for a piece of a puzzle looks at as many places in the bag as the original did.
- Looking at a wall from thousands of units above or below it no longer crashes the game, in Doom and Heretic too.
- `tools/hexen add-ons` compares Hexen with add-ons with the reference: some that it makes from the game's own WAD, and Deathkings. `tools/compare-crispy`, `tools/compare-net` and `tools/compare-change` play Deathkings too.

## 0.30.1 - 2027-01-02

- An add-on that changes walls but has no level of its own no longer crashes the game or shows stripes, in Doom and Heretic. That could happen in the game's own levels where it gave them a see-through wall that several pictures make up, or one taller than 128. 0.30.0 had put that right only in levels from add-ons.
- `tools/compare-levels` plays every level with such an add-on.

## 0.30.0 - 2027-01-02

- Heretic can have add-ons: levels, pictures, sprites, floors, sounds and music. The picker shows which ones are for Heretic, and `--add` and network games take them too. What they say in `UMAPINFO` works as in Doom: names, skies, music and order of levels, episodes in the menu, stories, pictures between levels, endings, and what happens when bosses die.
- DeHackEd patches for Heretic work, which are also called HHE: for versions 1.0, 1.2 and 1.3 of it, as files that end in `.hhe` or `.deh`, or inside an add-on. Blibbed works out which version a patch is for. `--hhever` says it for those it gets wrong.
- A patch for Doom that gives the demos each other's names plays each where it says, instead of passing over one. And a patch that has a weapon fire without end stops the game with a message instead of a crash.
- In levels from add-ons, for Doom too, a see-through wall that several pictures make up no longer shows stripes or crashes the game.
- In the first Doom, a story that an add-on has after a level no longer ends the game if the add-on doesn't say which level comes next. The usual one does.
- `tools/heretic add-ons` compares Heretic with add-ons with the reference. It makes those from the game's own WAD, and from Steam's newest version if that's there. `tools/compare-net` plays a game with one too. `tools/heretic patches` does the same with patches that it makes up.
- Heretic has the last three extras of Crispy mode too, so it has all ten, also with the graphics chip. Health, armor and ammunition change colour as they get low or high. Undead warriors bleed green, Disciples of D'Sparil violet, and D'Sparil blue once he's off his serpent. Runes, lit switches, gems, stained glass, lava, torches, some monsters' eyes and magic, and more shine in the dark. If you have those extras on for Doom, they're on for Heretic now.
- On the page of Crispy mode's options, two extras have names that fit both games.
- Blibbed plays Hexen too, from your own copy: the version for DOS, 1.1, which comes with Steam's Heretic + Hexen. It's in the picker, after Heretic, and F10 and then C goes from one game to another while you play. It has Hexen's own rules, with its three classes, hubs, scripts and walls that swing and slide, and its own picture, menus, map, sounds, music, saved games and demos. Up to four can play it over a network, each as the class they choose. `--class` says which you are without the menu. Press K in the picker for its keys. Add-ons and patches don't work with it yet. [How to play](docs/playing.md#hexen)
- Hexen has Crispy mode too: a sharper picture, smoother motion, also of walls that swing and slide, wide windows, and the extras, but for the one about secrets, which it doesn't have. On the map, the counts are the monsters left and the time. The graphics chip draws its levels as well, with their fog, double skies and two kinds of see-through things. That was tested on a Mac. Without Crispy mode, Hexen looks and plays as before. If you have Crispy mode on for Doom, it's on for Hexen now.
- With the graphics chip, what is behind a see-through wall no longer shows in front of it where a step or an arch is nearer, as at Hexen's portals. In Heretic, a few pictures change a little.
- `tools/hexen` compares Hexen with a reference made from Chocolate Doom's C: the tables, how each level starts, and every picture, state, sound, saved game and recorded demo of scripted games, and it has each go on with the other's files. `tools/compare-net`, `tools/compare-change` and `tools/compare-crispy` play Hexen too.
- Heretic could very rarely crash after a few minutes in a level, when it looked for memory to use again and read past the end of it.

## 0.29.0 - 2027-01-01

- Heretic has Crispy mode too: a sharper picture, smoother motion, also when you look up and down, and wide windows, which the map, the stories and most scores fill. Seven of the extras work there, and the page of options, Alt+X, shows only those while you play it. Over a view that fills the screen, the numbers are armor, ammunition and keys, as Heretic shows your health there itself. Without Crispy mode, Heretic looks and plays as before. If you have Crispy mode on for Doom, it's on for Heretic now.
- The graphics chip draws Heretic's levels too, with Alt+G or the page of options, as finely as the window is: also when you look up and down, with its skies, moving floors, ghosts, feet in water and the colours of its artifacts. Ghosts and the boxes over the level mix smoothly there, instead of with the nearest of the game's 256 colours. That was tested on a Mac, and on Windows with a chip from AMD and one from Intel, and played on Linux.
- With the graphics chip, a floor or a ceiling from outside the level no longer lies over it. At the start of the tenth of the Master Levels, in the file of Steam's newer version, one covered the sky and another the ground. Elsewhere in Doom, a few dots at the edges of floors and walls change.
- On Windows, the picture follows while you drag an edge or a corner of the window, and the game goes on. Before, black bars grew or part of the picture was cut off, and the game stood still until you let go, also for the others in a network game. With the graphics chip, the processor draws until you let go. Esc puts the window back as it was. Dragging an edge no longer makes the window as high as the screen, or sizes a window that is snapped beside it. A double click on the top or bottom edge, and the keys for snapping, are still Windows' own. That was tested on Windows with a simulated mouse, with the processor drawing, and with a chip from AMD and one from Intel.
- On a Mac, the game goes on too while you drag an edge or a corner of the window, also for the others in a network game. Before, it stood still until you let go. With Option or Shift, which move more than one side, it still does. That was tested with simulated drags, which stand in for the button and the pointer.
- `tools/compare-crispy` plays Heretic too, and takes the names of the games to play.
- The graphics chip can draw the level on Linux too, as a trial: Alt+G in Crispy mode, or the page of its options. It needs a driver with Vulkan 1.1, `libvulkan.so.1` and `libxcb.so.1`. Without those, or if the only driver draws with the processor, everything goes on as before. It was played with one real chip, an NVIDIA GeForce RTX 5070 Ti, on KDE with Wayland. A chip from AMD drew it in WSL too, through Microsoft's driver. AMD's and Intel's own drivers haven't been tried there.
- Every system builds with Blood 0.0.30 now. Nothing in the game changes. On a Mac, that needs Apple's Clang 17 or newer, from Xcode's Command Line Tools.

## 0.28.0 - 2026-12-28

- Blibbed plays Heretic too, from your own copy: the version for DOS, 1.3, which comes with Steam's Heretic + Hexen. It's in the picker, after the Doom games, and F10 and then C goes from one to the other while you play. It has Heretic's own rules, picture, menus, map, sounds, music, saved games and demos, and up to four can play it over a network. [How to play](docs/playing.md#heretic) has its keys. If you have Heretic, 3 on the picker's page of keys and options opens a second page for what only Heretic has: looking, flying and artifacts, with a key for each kind if you like.
- Heretic has no Crispy mode yet, and takes no add-ons or patches. The WAD of its newest version doesn't work here, and Blibbed says so.
- `tools/heretic` compares Heretic with the C it was moved from, tic by tic, pixel by pixel, sample by sample and byte by byte. `tools/compare-net` and `tools/compare-change` play Heretic too.
- `./blibbed --version` also says which versions of Ferritin and Blood it's made with, and on a Mac so does **About Blibbed**. The first line is as it was.

## 0.27.1 - 2026-12-28

- The graphics chip's shaders are written once, for a Mac and for Windows. Ferritin 0.3.4 makes those for Vulkan from them when the chip is first wanted, so `src/chip_spirv.blood` and `tools/shaders` are gone, and changing the shaders no longer needs Python. What the chip draws stays the same.

## 0.27.0 - 2026-12-28

- A trial, on a Mac and on Windows: in Crispy mode, the graphics chip can draw the level, as finely as the window is. Alt+G switches between that and the processor while you play, and so do the page of Crispy mode's options and, on a Mac, **Draw with Graphics Chip** in the View menu. It's off until you turn it on, and kept for next time. Windows needs a driver with Vulkan 1.1 for it, and without one the processor goes on drawing. It uses [Ferritin](https://github.com/sithtoast/ferritin), which the first build fetches from GitHub. Other players' colours and all the extras show with it too. See-through fireballs and flames mix smoothly there, instead of with the nearest of the game's 256 colours.

## 0.26.1 - 2026-12-27

- On a Mac, the menu bar has more: the keys and options, changing the game, playing with others, Crispy mode with a check mark, its options, a page about how to play, and which version this is. Doom's own menus are as they were.
- `tools/compare-net` no longer reports an error when the last moves of a player who leaves get lost on a bad network. Those who stay must still agree about every tic.

## 0.26.0 - 2026-12-27

- You can play with others over a network, together or in a deathmatch, with two to four players. One opens a game with `--host`, and the others join it with `--join ADDRESS`. A page shows who is there, and the host starts the game with Enter. [How to play](docs/playing.md#play-with-others) says more.
- N in the picker opens a page for that, so you don't need the options. It has your name, the address to join, and for a game of your own the level, the difficulty, whether the players fight each other, and more. The host sees which addresses the others can use. If joining doesn't work, you're back on the page, which says why. F10 and then C goes to the picker from such a game too.
- Alt+X opens the page of Crispy mode's options while you play, and Esc goes back to the game. You don't have to leave through Quit Game for that any more. A game alone waits meanwhile, and one with others goes on.
- The window's title has the version, the build and the commit, after the game's name.
- It speaks Chocolate Doom's language, so players with Chocolate Doom 3.1.1 or Crispy Doom can join a game that Blibbed hosts, and Blibbed can join one on their server.
- If the players' games ever stop being the same, Blibbed says so and stops, as the original did. `tools/compare-net` plays games of up to four players over good and bad connections, and checks that every tic is the same for everyone.

## 0.25.1 - 2026-12-26

- On Windows, the game needs less of the processor, most of all at 35 frames a second: about 40% less on the PC where it was measured. It asked Windows how far the sound had played each time it looked at the clock, and now it only asks when the speakers can need more.
- The README is much shorter. How to play, the speed measurements, development and the changes to the engine have pages of their own in `docs/`.
- The chart of how much of the processor Blibbed, Chocolate Doom and Crispy Doom need has Windows too.

## 0.25.0 - 2026-12-26

- Crispy mode has two more extras, which are off until you turn them on, as the others. With smooth light, the level gets darker bit by bit with distance, instead of in bands. With brightmaps, lamps, lit switches, exit signs, screens and some monsters' eyes shine in the dark. In `settings.json` they're `crispy_smooth_light` and `crispy_brightmaps`.
- On a Mac, the graphics chip turns the game's colours into the display's, instead of the processor. The game draws the same picture, and on the screen some colours differ by 1 in 255 from before, as the two round differently.
- The README compares how much of the processor Blibbed, Chocolate Doom and Crispy Doom need on a Mac, with a chart that `tools/charts` draws.
- Every system builds with the same version of Blood, 0.0.23, which `package.blood` names. Before, each had another one. If it isn't installed, the build stops instead of downloading it. `tools/try-blood` checks whether the game is the same with a newer one.

## 0.24.0 - 2026-12-26

Crispy mode has eight extras. All are off until you turn them on, and none changes how the game plays.

- A crosshair. Kills, items, secrets and time on the map. A message when you find a secret. Health, armor and ammo that change colour as they get low or high. Ammo, health, armor and keys without the status bar, when the view fills the screen.
- See-through fireballs, explosions and the like. Green blood for Barons and Hell Knights, and blue for Cacodemons. Monsters that sometimes fall the other way round.
- X in the picker opens a page for these and the rest of what Crispy mode does, which was on the page of keys and options before. While you play, press F10, then C and X. In `settings.json` they're `crispy_crosshair` and the seven after it.
- `tools/compare-crispy`, `tools/compare-levels` and `tools/hashes` play Crispy mode with all of them.
- Drawing the level takes less than a third of the time it did, and less than a quarter in Crispy mode, and looks the same.
- Without smoother motion, each step of the game is drawn once instead of twice, which needs less of the processor. The shimmer of spectres, and of your weapon while you are partly invisible, is half as fast for it: 35 times a second, as in Chocolate Doom.

## 0.23.0 - 2026-12-25

Crispy mode fills wide windows. Without it, the game looks and plays as before.

- In a wide window, or in full screen on a wide display, Crispy mode shows more of the level to the left and right instead of black bars, up to 32:9. What you see changes with the window's shape as you play.
- The map, the melt and the stories between levels fill the window too. Stone goes beside the status bar, as around a small view. Titles, help, status bars and other pictures made for wide screens, as in Steam's newer versions of the games, show all of themselves.
- With Crispy mode on, the window starts at 16:9 instead of 4:3.
- The page of keys and options, K in the picker, can turn this off. In `settings.json` it's `crispy_wide`.
- What you change in the picker, such as your keys, is kept at once. On a Mac it was lost if you then chose Quit in the Dock while the picker was open.
- The rabbit at the end of Doom's third episode no longer has a seam in its sky, with or without Crispy mode, in Steam's newer version of the game.
- `tools/compare-crispy`, `tools/compare-levels` and `tools/hashes` play in wide windows too. In a replay, `window` sets the window's size.

## 0.22.0 - 2026-12-25

Choose your own keys, record demos, and play Sigil and other add-ons with bigger levels or DeHackEd patches. Until you change something, the game plays as before.

- K in the picker opens a page of keys and options. Each thing you do can have two keys, and the next and last weapon can have some too. While you play, press F10, then C and K. The keys are kept in `keys.json`, beside `settings.json`.
- 2 on that page chooses W, A, S and D with the mouse, and 1 goes back to the keys of 1994.
- You can choose to always run, whether moving the mouse walks, and what Crispy mode does. That took editing `settings.json` before, or wasn't there.
- `--record FILE` records a demo until you press Q or quit, and `--demo` plays files too. They're in the format of Doom 1.9.
- `--fast`, `--respawn` and `--no-monsters` change the rules, also in the games that you start from the menu or load. The original forgot them in the first, and its `-fast` could hang in the second.
- DeHackEd patches work, which change monsters, weapons, items, sounds and texts. They're read from the add-ons that have them. Files ending in `.deh` or `.bex` can be add-ons too, in the picker and with `--add`. The parts that Boom added work as well. Patches for newer engines, with more things and frames than the original, don't.
- Sigil and Sigil II work, with their episodes in the menu, their skies, stories and music. The Ultimate Doom needs to be there too.
- Add-ons can say what their levels are called, which music, sky and pictures they have, what comes next and how they end, in `UMAPINFO`. No Rest for the Living and the Master Levels from Steam's newer versions do, so their own names show now. Doom II asks for the episode with those, as each brings one.
- Levels can be much bigger: twice as many lines, sides and corners, nodes in the newer formats of DeePBSP and ZDBSP, and no block map or one that's too big. In add-ons' levels, more walls, floors and sprites show at once, and more can move. Saved games can be of any size, where the original stopped.
- A level whose nodes are damaged stops the game with a message instead of crashing it.
- MIDI music in add-ons plays, on the same FM chip as the game's own.
- `tools/compare-levels` checks that levels in those formats play the same.
- The game no longer crashes or hangs where a great many monsters or missiles stand in the way of one shot. It goes on, or stops with a message.
- `tools/compare-dehacked` checks that patches made at random play the same as in the C engine.

## 0.21.0 - 2026-12-24

Blibbed now runs on a Mac too, with Apple silicon and macOS 15 or later. Every frame, sound, demo and saved game that the tests compare is the same there as on Linux. The Mac version changes nothing on Linux and Windows.

- `tools/build-mac` makes `Blibbed.app`, to double-click, with an icon of its own. When something goes wrong there, it says so in a window, as on Windows. It isn't signed by a known developer, so macOS refuses to open it at first on a Mac other than the one that made it. README.md says what to do then.
- It has a window of its own, sharp on Retina displays, with the keys, the mouse and full screen. Alt is the Option key: Option+Enter fills the screen, and Option+C turns Crispy mode on and off, which shows as many frames as the display can.
- While you play, the game has the pointer, and the shortcuts of macOS rest, as Ctrl with an arrow would go to another desktop. They're back while you hold Command, so Command+Tab still works, and in the menu, when paused and in other programs.
- It plays sound through Core Audio. That goes on when you choose another output or unplug the headphones, and if there is no output, it says why and plays without.
- It finds the games you have from Steam, also in its libraries on other disks. Saved games and settings are in `~/Library/Application Support/Blibbed`, and WADs of your own go in `wads` there.
- `tools/hashes` checks that the game is the same on two computers: it plays the scripts of `tools/compare` and saves the hashes to a file, to compare on the other one. `tools/build`, `tools/compare-crispy` and `tools/compare-change` work on a Mac too.
- `tools/compare` works again with 0.18.0 and later as the older version. It looked for their saved games in the folder from before the new name.
- On Windows, the game no longer takes the mouse pointer or acts as if it had the keyboard when it starts behind another program's window. It takes them once its own window is in front.

## 0.20.0 - 2026-12-24

Crispy mode: a sharper picture and smoother motion, when you want them. The game looks and plays as before until you turn it on.

- Alt+C turns it on and off while you play. So does C in the picker, and `--crispy` starts with it on. It's kept for next time.
- The level is drawn at 640 by 400, twice as fine each way. The menus, the status bar and the messages keep their original look.
- Between the 35 steps a second that the game takes, it shows the ones in between, as many as your display can, up to 240 a second. If the display doesn't say, or says fewer than 35, as over Remote Desktop, it's 60.
- `crispy_sharp` and `crispy_smooth` in `settings.json` turn off one of the two.
- The rules, demos and saved games are the same in both. `tools/compare-crispy` checks that on every level.

## 0.19.0 - 2026-12-24

SDL2 is gone, and with it the last of the C. The window, the keys, the mouse and the speakers are now Blood too.

- There is nothing to install or to keep beside the program: no `SDL2.dll` on Windows, and no SDL2 package on Linux. There it needs an X11 desktop, or Xwayland on a Wayland one, and PulseAudio or PipeWire for sound.
- On Windows, what the program prints now reaches a file or another program when you send it there from a command prompt, as in `blibbed --list > wads.txt`. Before, the file stayed empty.
- If there is no display or no sound, it says why.

## 0.18.0 - 2026-12-24

Doom Blood is now called Blibbed: blood and gibbed.

- The program is `blibbed`, or `blibbed.exe`.
- Your saved games, settings and WADs move with it. The first time you play, their folder gets the new name: `~/.local/share/blibbed`, or `%APPDATA%\Blibbed` on Windows. If it can't be renamed, because the old version is still running, it's used where it is until next time. Older versions won't find what is in the new folder.
- The variables for tests start with `BLIBBED_`.

## 0.17.0 - 2026-12-24

You can now change to another game without quitting.

- Quit Game now also offers to change game: press C there, and the picker opens. Esc in it goes back to the game you were in, and Enter starts what you picked, in the same window. It warns you if there's a game to lose.
- The picker shows the add-ons you chose last time, even when they're far down the list.
- `tools/compare-change` checks that a game is the same after another one as it is on its own.

## 0.16.0 - 2026-12-24

You can now pick what to play, and play add-ons.

- A picker opens before the game when there's something to choose: the games you have, and the add-on WADs that go with each. It works with the keys and the mouse, and remembers what you picked.
- It finds Steam's games on Linux, also with Steam from Flatpak or Snap, and in every library folder that Steam lists, on Windows too. It finds Doom, TNT, Plutonia and the Master Levels as well as Doom II, and WADs of your own in a new folder, `wads`, next to the saved games.
- `--add FILE` adds an add-on without the picker, `--list` lists the WADs it finds, and `--pick` always shows the picker.
- An add-on's sprites and floors take the places of the game's. When an add-on has no first level, New Game starts at the first it has.
- Steam's newer versions of the games (in its `rerelease` folder) work. Their title pictures, made for wide screens, used to stop the game.
- Each game has saved games of its own, and so does each set of add-ons with levels. Doom II's are where they were. If you saved in another game before, move those files from `.savegame` to `games/tnt/.savegame`, for example.

## 0.15.0 - 2026-12-24

The whole game is now Blood. The variables and structures its parts share, what joins the parts, and the replays and test tour have moved, and the folder of C engine code is gone. The only C left is the SDL2 layer: 200 lines for the window, the keys and mouse, and the speakers. It plays as it did in C, on Linux and on Windows.

- `tools/layout` no longer needs a C compiler, and its lists are now where the game's variables and structures are described.
- `tools/compare` now compares with the tag `c-data`.

## 0.14.0 - 2026-12-24

The bottom layer of the engine is now Blood: its memory, drawing pictures on the screen, the tables of monsters, weapons, sounds and angles, the clock, the options, files and quitting. All of Doom's own code now runs as Blood. What is left in C is the memory its parts share, what joins them, and the SDL2 layer. It plays as it did in C, on Linux and on Windows.

- The clock no longer starts again from 0 after the game has been running for 34 hours.
- The option `-gfxmode` is gone, as its only other choice garbled the window. `-scaling` takes 1 or 2, and anything else stops with a message, instead of writing over other memory. `-mb` takes 1 to 2047.
- `tools/compare` has 27 more runs. They start the game with little memory, spoil pictures in a WAD, walk into places that aren't there, go past the limits that the original broke, with the options that say what it found there, and fail to save a demo. It now compares with the tag `c-core`.

## 0.13.0 - 2026-12-24

The game itself is now Blood: starting, saving and loading games, the keys and the mouse, dying and coming back, and the loop that runs it all 35 times a second. It plays as it did in C, on Linux and on Windows.

- The game no longer freezes after it has been running for 17 hours.
- A deathmatch demo where one of the first players is missing no longer crashes.
- `tools/compare` has 58 more runs. They play with the keys and the mouse at random while the clock jumps, have players die and come back in every way there is, start games of every difficulty from each other, and load saved games that are spoilt or missing. It now compares with the tag `c-game`.
- `tools/compare windows` no longer loses part of what the Windows program prints.
- Replays can stop the clock, kill and move players, block or turn their starts, and load any saved game.

## 0.12.0 - 2026-12-24

The melt from one screen to the next, the title screen, demos and start-up are now Blood. They look, sound and answer as they did in C, on Linux and on Windows.

- Starting with a saved game that doesn't exist shows a message, instead of crashing.
- A demo that is cut short ends there, instead of reading on through memory. A lump that isn't a demo is refused.
- `tools/compare` has 129 more runs. They leave the title screen of every game alone until it comes round again, open menus during the melt, record demos, play demos from other versions, and start the game with each of the original's options and with other games' WADs. It now compares what the game prints and the demos it records too.

## 0.11.0 - 2026-12-24

The screens between levels and the endings are now Blood: the scores, the maps of each episode, the story after each chapter, the rabbit and Doom II's parade of monsters. They look, sound and answer as they did in C, on Linux and on Windows.

- `tools/compare` has 53 more runs. They play through all four episodes of Doom and all of Doom II, let the scores count up, tell every story in Doom, Doom II and Final Doom, and show the whole parade. Four players' scores are covered too, together and in deathmatches.
- Replays can end a level with a made-up score, with `finish`.
- `tools/compare` no longer reports a false difference when whoever hurt the player last was in an earlier level.

## 0.10.0 - 2026-12-23

The map, the messages at the top of the screen and the chat between players are now Blood. They look, sound and answer as they did in C, on Linux and on Windows.

- `tools/compare` has 34 more runs. They move, zoom and mark the map, open it on every level of every game, and have players talk to each other. It now compares with the tag `c-screens`, which can receive chat.

## 0.9.0 - 2026-12-23

The menus, the status bar and the cheats are now Blood. They look, sound and answer as they did in C, on Linux and on Windows.

- `tools/compare` has 41 more runs, which go through every menu and question, name saved games, type the cheats, and press keys at random. They cover Doom, Doom II and Final Doom, and stand-ins for the shareware and three-episode versions of Doom.

## 0.8.0 - 2026-12-23

Doom Blood runs on Windows, without WSL.

- `tools/build-windows` makes `doom-blood.exe`. It plays the same as the Linux version: every frame, sound and saved game matches.
- The game keeps the pointer there, so you can turn as far as you like.
- Its saved games and settings are in `%APPDATA%\Doom Blood`.
- Started without a console, it shows errors in a box.
- `tools/compare windows EXE` compares the Windows and Linux versions.
- The window is as sharp as the screen allows.

## 0.7.0 - 2026-12-23

You can play with the mouse.

- It turns, walks, fires, strafes and changes weapons. The menu's mouse speed works.
- The game keeps the pointer while you play, and lets go of it in the menu.
- Under WSL, where Windows won't let it keep the pointer, the game goes on turning at the edge of the window.
- `mouse_walk` in `settings.json` stops the mouse from walking.
- Keys act up to one frame sooner.
- Replays can move the mouse.

## 0.6.0 - 2026-12-23

The game keeps your settings, with Blood reading and writing them.

- Volumes, messages, detail, screen size, mouse speed and brightness (F11) are as you left them. Each change is kept at once, so closing the window doesn't lose it.
- They are in `settings.json`, next to the saved games. If it's damaged, the game says so and uses the usual settings.

## 0.5.0 - 2026-12-23

Doom has sound and music, all written in Blood.

- Sounds get quieter with distance and come from the side they are on, by the same rules as the C engine.
- Music plays on a copy of the FM chip in a Sound Blaster, with the instruments in the WAD. It matches the C original to the last sample.
- The Sound Volume menu works. The volumes aren't kept when you quit.
- Quitting waits for the last sound.
- Without speakers, the game says so and plays on in silence.
- `tools/compare` also compares every sound, and has a run that changes volumes and pauses.

## 0.4.0 - 2026-12-23

The game logic is now Blood: monsters, weapons, movement, doors and lifts, damage, items, level loading and saved games. Every frame matches the C version, and so does the state of the game behind it. Saved games from earlier versions still load.

- `--warp` takes an episode and a map for the first Doom, as in `--warp '1 8'`.
- The last boss of Doom II no longer crashes the game on a map with nowhere to send its monsters.
- `tools/compare` also compares the state of the game and saved games, and sets off every kind of switch, monster, item and weapon.
- `tools/layout` writes the code that joins the Blood and C halves.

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
