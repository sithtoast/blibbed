# How to play

Blibbed finds the games you have from Steam, on Windows, on a Mac and on Linux (also Steam from Flatpak or Snap, and other library folders), and lets you pick one. `./blibbed --help` lists the options, and `--list` the WADs it finds. On a Mac, the program is inside the app: `Blibbed.app/Contents/MacOS/Blibbed --help`.

- [Pick a game and add-ons](#pick-a-game-and-add-ons)
- [Heretic](#heretic)
- [Hexen](#hexen)
- [Keys and mouse](#keys-and-mouse)
- [Saved games and settings](#saved-games-and-settings)
- [Crispy mode](#crispy-mode)
- [Demos and other rules](#demos-and-other-rules)

## Pick a game and add-ons

If there's something to choose, a picker opens first: games on the left, and add-ons for the chosen game on the right. It starts on what you picked last time, so Enter is enough to play that again.

| Key | Does |
|---|---|
| Up, Down | move |
| Left, Right, Tab | go to the games or the add-ons |
| Space | add an add-on, or take it off |
| Enter | play |
| C | turn [Crispy mode](#crispy-mode) on or off |
| X | choose what Crispy mode does, and its extras |
| K | choose [the keys and other options](#your-own-keys-and-options) |
| N | [play with others](#play-with-others) |
| R | look for WADs again |
| Esc | quit |

The mouse works too. The numbers beside the add-ons are the order they load in: where two change the same thing, the later one wins.

To pick another while you play, choose Quit Game (or press F10) and then C. Esc in the picker goes back to the game you were in. It ends when another starts, so save it first.

### Your own WADs

Put WADs of your own, in folders or not, in `~/.local/share/blibbed/wads`, `%APPDATA%\Blibbed\wads` on Windows, or `~/Library/Application Support/Blibbed/wads` on a Mac. The Finder hides `Library`: choose Go to Folder in its Go menu, and type that. It also looks in `DOOMWADDIR` and `DOOMWADPATH`, which other Doom programs use, and where Linux distributions put games such as Freedoom. On a Mac, an app that you double-click doesn't see variables that you set in the Terminal.

To go past the picker, give the WADs: `--wad FILE` (or the variable `DOOM2_WAD`) for the game and `--add FILE` for each add-on, also for DeHackEd patches.

### Which add-ons work

Add-ons for the original Doom and Doom II work: levels, pictures, sprites, floors, sounds and music. If one has no first level, New Game starts at the first it has. Those that need a newer engine, such as Legacy of Rust, are shown dimmed. Not every such add-on says so. One that the game can't play stops it with a message.

Sigil and Sigil II work, with the Ultimate Doom, and so do other add-ons with more or bigger levels than the original could take. Their episodes are in the menu, in place of the game's own, as they ask for. An add-on can say what its levels are called, which music and sky they have, which comes next and how the story goes, in a lump called `UMAPINFO`, and its music can be MIDI, which plays on the same FM chip. Those with the kinds of lines and floors that Boom added don't work, nor do levels in the formats of Hexen and UDMF. A few levels of other add-ons have walls taller than 128, which repeat after that, as in the original.

### DeHackEd patches

DeHackEd patches work too. They change the rules: monsters, items, weapons, ammunition, sounds, cheats, par times and the game's texts. They come inside an add-on, or as a file whose name ends in `.deh` or `.bex`, which you put with the WADs and choose in the picker like any other add-on. With several, the later one wins. What Boom added to them works: texts, par times and actions by name. Where a patch says something the game doesn't understand or can't do, it prints which line, and does the rest. It can't do things and frames beyond the 137 and 967 of the original, as in patches for MBF21 or DSDHacked, or `INCLUDE`, which reads another file. A demo or a saved game needs the patches it was made with.

## Heretic

Blibbed plays Heretic's version for DOS, 1.3, also called Shadow of the Serpent Riders. It comes with Steam's Heretic + Hexen, and the picker finds it there. If you have it from elsewhere, put its `HERETIC.WAD` with [your own WADs](#your-own-wads). The WAD of the newest version doesn't work here.

It has the [keys below](#keys-and-mouse), and these:

| Key | Does |
|---|---|
| Page Down, Delete | look up, look down |
| End | look ahead |
| Page Up, Insert | fly up, fly down, with the Wings of Wrath |
| Home | stop flying |
| `[` and `]` | go along the artifacts you carry |
| Enter | use the chosen artifact |
| Backspace | use a Tome of Power |

To change those, or to give each kind of artifact a key of its own, press K in the picker and then 3.

Its saved games are in `games/heretic`, in [the folder of the others](#saved-games-and-settings). They and its demos are the same files as in Chocolate Doom's Heretic, so each can go on with the other's.

[Crispy mode](#crispy-mode) works in Heretic too, with the graphics chip and all the extras.

Add-ons for Heretic work too: levels, pictures, sprites, floors, sounds and music. Choose them in the picker, which shows those that are for Heretic, or use `--add`. They can say in `UMAPINFO` what Doom's can: names, skies and music of levels, which one comes next, also in another episode, the episodes in New Game, stories, pictures between levels, how the game ends, and what happens when the last Iron Lich, Maulotaur or D'Sparil of a level dies. In a story between two levels, the attack and use keys go on. An episode that ends in its own way has no story unless the add-on brings one. As in Doom, levels with Boom's or Hexen's kinds of lines don't work, and walls taller than 128 repeat after that. An add-on that only has pictures with names that Doom has too can show up under Doom. `--add` works for it all the same.

DeHackEd patches for Heretic, which are also called HHE, work like [those for Doom](#dehacked-patches): inside an add-on, or as a file of their own, whose name can also end in `.hhe`. They change monsters, items, weapons, ammunition, sounds, and the game's texts and pictures. Each was made for one version of Heretic, 1.0, 1.2 or 1.3, and doesn't say which. Blibbed plays them all with your version 1.3, works out which one a patch is for, and prints it. If monsters or weapons look or act wrong, give the version yourself, as in `--hhever 1.0`. A small patch often fits them all, and then it's taken for 1.0. An add-on can say it in a lump called `HHEVER`.

## Hexen

Blibbed plays Hexen's version for DOS, 1.1. It comes with Steam's Heretic + Hexen, and the picker finds it there. If you have it from elsewhere, put its `HEXEN.WAD` with [your own WADs](#your-own-wads). The WAD of the newest version and the one with only the first levels don't work here.

New Game asks which class you are before it asks how hard it should be. With `--warp`, `--class` says it: `fighter`, `cleric` or `mage`. The number for `--warp` is the original's, from 1 to 31.

It has the [keys below](#keys-and-mouse), with 1 to 4 for the weapons, those of [Heretic](#heretic) for looking, flying and choosing an artifact, and these:

| Key | Does |
|---|---|
| `/` | jump |
| Backspace | use one of each artifact |
| `\` | use a Quartz Flask |
| 0 | use a Flechette |
| 9 | use a Disc of Repulsion |
| 8 | use a Chaos Device |
| 7 | use a Banishment Device |
| 6 | use a Porkalator |
| 5 | use an Icon of the Defender |
| F5 | give up this life |
| F12 | start the level again, when you play alone |

To change those, press K in the picker, and then 3 until Hexen's page shows. F5 and F12 stay as they are.

Its saved games are in `games/hexen`, in [the folder of the others](#saved-games-and-settings). Each is several files, one for every level of the hub that you've been in. They and its demos are the same as in Chocolate Doom's Hexen, so each can go on with the other's.

Up to four can [play together](#play-with-others) or against each other, and each chooses a class. [Crispy mode](#crispy-mode) works in Hexen too, with the graphics chip and the extras.

Add-ons for Hexen work: levels, pictures, sprites, floors, sounds and music, with the scripts of their levels, and what they say in Hexen's own lists, such as `MAPINFO` and `SNDINFO`. Choose them in the picker, which shows those that are for Hexen, or use `--add`. Deathkings of the Dark Citadel is one of them. It comes with Steam's Heretic + Hexen too, as `HEXDD.WAD`, and the picker finds it there. With it, New Game starts its own three hubs, and `--warp` takes 1 to 20, and 33 to 38 for its deathmatch levels. Each set of levels has saved games of its own.

Add-ons made for newer engines are shown dimmed, such as Vestiges of Grandeur, the Enhanced Maps and others of Steam's newest version, which need walls or things that only that has. So are Doom's that use Hexen's kind of levels. An add-on that only has pictures or music can show up under the other games too, if nothing in it says which one it's for. DeHackEd patches don't work in Hexen.

## Keys and mouse

These are the keys at first, those of 1994. You can [choose others](#your-own-keys-and-options).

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
| Alt+X | [what Crispy mode does](#crispy-mode), and its extras |
| Alt+G | in Crispy mode: draw the level with the graphics chip, or back |

| Mouse | Does |
|---|---|
| Move | turn, and walk forward and back |
| Left button | fire |
| Right button | strafe while held; double-click to open doors and use switches |
| Middle button | walk forward |
| Wheel | next and last weapon |

The game keeps the pointer while you play and lets go of it in the menu, when paused and between levels. The menu works by keyboard. If you'd rather the mouse only turned, turn that off on the page of keys and options.

On the map, `=` and `-` zoom, 0 shows the whole level, F stops it following you so the arrows move it, G shows a grid, M marks the middle and C clears the marks.

Esc, then Options and Sound Volume, sets the volume of sounds and music.

### Your own keys and options

Press K in the picker. While you play, choose Quit Game (or press F10), then C and K. Esc goes back, one page at a time. If the picker doesn't show at the start, as there's only one game, `./blibbed --pick` shows it.

- Each thing you do can have two keys. Move to one, press Enter and then the key to use. Backspace takes a key away.
- 2 chooses W, A, S and D to walk, E to open doors, and turning with the mouse only. The arrows and Space still work. 1 goes back to the keys of 1994.
- The next and last weapon can have keys too.
- You can also choose to always run, and whether the mouse walks.

Esc, Tab, Enter, Pause, F1 to F12, `-`, `=` and 1 to 8 always do what they did. So do the letters of the map while it's open. Only in Hexen can 5 to 8 do something else, as it has four weapons. The menu keeps the arrows and Enter, and the mouse buttons can't be changed. The keys are kept in `keys.json`, next to `settings.json`.

### On a Mac

- Alt is the Option key, so Option+Enter fills the screen, Option+C is Crispy mode, Option+X opens its options, and Option+G switches to the graphics chip and back.
- For F1 to F12, most Mac keyboards need Fn held down too, unless System Settings says otherwise.
- Two fingers up or down on a trackpad are the wheel.
- The shortcuts of macOS rest while the game has the pointer, as Ctrl with an arrow would go to another desktop instead of firing. They're back while you hold Command, so Command+Tab goes to another program and Command+Q quits.
- The menu bar has the picker's pages, Crispy mode, the graphics chip and Crispy mode's options too. Press Esc first, which opens Doom's menu and lets go of the pointer. Command and the comma opens the keys. In a game with others, everyone waits while your menu bar is open, and only F10 and then C goes to the picker, as that leaves the game.

### Under WSL

Windows doesn't let a Linux window keep the pointer, so on Windows the Windows version is the one to play. The Linux version under WSL follows the pointer, and goes on turning while it's at or past the left or right edge. Play in full screen there, or clicks outside the window go to whatever is under them.

## Saved games and settings

Saved games are in `~/.local/share/blibbed`, in `%APPDATA%\Blibbed` on Windows, or in `~/Library/Application Support/Blibbed` on a Mac. Those of games other than Doom II, or with add-on levels, are in a folder each below that, in `games`. Next to them is `settings.json`, which keeps what you choose in the menu (volumes, messages, detail, screen size, mouse speed), the brightness you set with F11, Crispy mode, and the options you choose in the picker. Delete it to go back to the usual settings. Until version 0.18.0, Blibbed was called Doom Blood. On Linux and Windows, a folder from then, `doom-blood` or `Doom Blood`, gets the new name, with everything in it, the first time you play.

## Crispy mode

Blibbed looks and moves as Doom did in 1994, unless you turn Crispy mode on, with Alt+C while you play, C in the picker, or `--crispy`. It's named after [Crispy Doom](https://github.com/fabiangreffrath/crispy-doom), which does the same and more. It's kept for next time.

- The level is drawn at 640 by 400 instead of 320 by 200. The menus, the status bar, the messages and the map are as coarse as before.
- Everything moves smoothly between the 35 steps a second that the game takes, with as many frames as your display shows.
- In a wide window, and in full screen on a wide display, you see more of the level to the left and right, up to 32:9, where there are black bars otherwise. The middle shows what it did. The map, the melt and the stories fill the window too, and stone goes beside the status bar. So do pictures made for wide screens, which Steam's newer versions of the games have. Others keep their bars, and so does the picker.

The window starts at 16:9 if Crispy mode was on when you last played, and at 4:3 if not. Make it wider, or press Alt+Enter, to see more.

The graphics chip can draw the level, with Alt+G. Then it's as fine as the window has pixels, instead of 640 by 400. The menus, the status bar, the messages and the map stay as they are. This is a trial, so it's off until you turn it on. If the chip can't draw, as on a PC whose driver has no Vulkan 1.1, the processor goes on doing it. On Linux it also needs `libvulkan.so.1` and `libxcb.so.1`. If the only driver there is one that draws with the processor, such as Mesa's `llvmpipe`, Blibbed draws by itself, as that's quicker. On Linux it was played with a chip from NVIDIA. Those from AMD and Intel haven't been tried there yet.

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

To choose, press Alt+X while you play, or X in the picker. Esc goes back to the game, which waits meanwhile, unless you play with others. That page has the parts above too, so you can have only some of them.

In Heretic:

- The map, the stories and the scores fill a wide window, but for the picture of the way to the next level. That and the other pictures keep their bars.
- **Numbers without the bar** are armor, ammunition and keys, as your health and the chosen artifact show there anyway.
- **See-through effects** are what weapons and monsters shoot, but for solid things like axes and the balls of the mace, and explosions and the glitter of teleporters.
- The graphics chip draws its levels too. Ghosts, and the boxes for artifacts and keys over the level, mix smoothly with what's behind them there.
- **Coloured numbers** go by the 30 that a chicken has at most, while you are one.
- **Coloured blood** goes by how they die: undead warriors bleed green, Disciples of D'Sparil violet, and D'Sparil blue once he's off his serpent.
- **Brightmaps** are runes at the exit, lit switches, gems and a skull's eyes in walls, stained glass, lava, teleporters, torches, chandeliers and volcanoes, most ammunition, the eyes of Iron Liches and weredragons, and the fire and magic of undead warriors, Disciples and D'Sparil.

In Hexen:

- The map and the stories fill a wide window. Other pictures keep their bars. Walls that swing and slide move smoothly too.
- **Level counts** are how many monsters are left and the time. Hexen has no secrets and doesn't count what you kill, so **Secret found** does nothing.
- **Numbers without the bar** are armor, keys and both kinds of mana, as your health shows there anyway.
- **Coloured numbers** are for health, armor and mana. How much armor is enough depends on your class.
- **See-through effects** are explosions, the glitter of teleporters, and the magic of weapons, monsters and traps. Much else is see-through without them.
- **Coloured blood** is green for Korax and gold for Afrits.
- **Brightmaps** are the gates between levels, stained glass, fire in walls, gems, lava, pools that take you elsewhere, and some monsters' eyes. In levels with fog, nothing shines.
- The graphics chip draws its levels too, with fog, moving skies and all that's see-through.

Crispy mode changes only what you see: the rules, demos and saved games are the same.

## Play with others

Up to four can play over a network. Press N in the picker, or, while you play, F10, then C and N. To open a game, choose how it's played and press Enter there. A page then shows this computer's addresses, and who has joined. The others type one of those addresses on the same page of theirs, and press Enter. If that doesn't work, you're back on the page, which says why. Blibbed remembers what you typed and chose, but for the level. To type a colon, press the key with the semicolon, or Shift and the dot.

It works without the picker too. One of you opens a game:

```sh
./blibbed --host
```

The others join it, with the address of that computer:

```sh
./blibbed --join 192.168.1.20
```

Everyone needs the same game, with the same add-ons in the same order. You're told if they differ. A page shows who has joined. When everyone is there, the host presses Enter. Nobody can join after that.

The host's options say how it's played:

- `--warp`, `--skill`, `--fast`, `--respawn` and `--no-monsters` work as they do alone. Without `--warp`, it starts on the first level.
- `--deathmatch` has the players fight each other instead of the monsters. With `--altdeath`, items come back too. `--timer 10` ends each level after ten minutes. Heretic and Hexen have only one kind of deathmatch, so there `--altdeath` does the same as `--deathmatch`.
- `--players 3` starts by itself once three are there.
- `--port 2343` uses another UDP port than 2342. Then the others add it to the address, as in `--join 192.168.1.20:2343`.

`--name Ann` is what the others see on that page. In the game, players go by their colours: green, indigo, brown and red, in Heretic green, yellow, red and blue, and in Hexen blue, red, yellow and green. There, each player gives a class with `--class mage`, also with `--join`. Press T to write to all of them. Everyone can have Crispy mode as they like it, as it doesn't change the game.

Some things to know:

- The host's firewall has to let the others' UDP packets through to the game. Windows and a Mac may ask you. Over the Internet, the host's router also has to pass that port on, or you all use a VPN. What you send isn't encrypted, and whoever can reach the port can join, so don't leave a game open that you don't need. Blibbed only uses IPv4, and never lists your game anywhere.
- The game waits for whoever is slowest. If someone doesn't answer for half a minute, it goes on without them. If the host leaves, everyone goes on alone.
- Saving in such a game saves it on everyone's computer, in the same place of the list, over what was there. To go on with one, the host adds `--load 1`, for the first place in the list, and everyone needs that file there.
- F10 and then C leaves the game and opens the picker. The others go on without you.

Players with [Chocolate Doom](https://www.chocolate-doom.org/) 3 or [Crispy Doom](https://github.com/fabiangreffrath/crispy-doom) can join too, with `-connect` and the address, and Blibbed can join a game on their server. There, whoever joins first has the options above and starts the game. Heretic and Hexen should work with Chocolate Doom's too, but that hasn't been tried yet.

## Demos and other rules

`./blibbed --record FILE` records what you do to `FILE.lmp`, in the folder you start it from, until you press Q or quit. It starts on the first level at once, or where `--warp` and `--skill` say. If you play with Q, quit instead. It never writes over a file. `--demo FILE` plays it again. It has to be the same game, with the same add-ons. The files are in the format of Doom 1.9, of Heretic 1.3, or of Hexen 1.1. As in the original, a demo of Heretic or Hexen ends with the level, or when you start again after dying.

`--fast` makes monsters faster, `--respawn` brings them back and `--no-monsters` leaves them out, in every game you start or load until you quit or change to another in the picker. You can't record a demo of Heretic or Hexen with `--fast`, as their format has no place for that.
