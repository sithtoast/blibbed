# Changes to the engine

The engine is [doomgeneric](https://github.com/ozkl/doomgeneric) at `e257a095`. The changes were made on 2026-12-23 and 2026-12-24, and everything in it is now Blood or gone. The tags in Git show each step.

## What works differently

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
- `r_segs.c`, before it became `src/walls.blood`: with an add-on, also in the game's own levels, as it can change their walls, a see-through wall that several pictures make up, or one taller than 128, is drawn one picture after another. The original took the wall's own pixels for a list of where its holes are, and drew stripes or crashed.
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
- Heretic's `mn_menu.c`, before it became `src/heretic/menu.blood`: outside a level, the menu says that you can't save. The original saved at the title and between levels too, and crashed, at once or when you loaded that game. The question about quitting also offers another game.
- Heretic's `g_game.c`, before it became part of `src/game.blood`: in a game with others, using an artifact isn't lost any more when a list of artifacts closes. The original dropped it only on the computer whose list that was, so the players' games were no longer the same. Alone and in demos it's as it was.
- Heretic's `sb_bar.c`, before it became `src/heretic/bar.blood`: with no artifacts left, the bar shows none. The original could take your armor for one, and stop.
- Heretic's `d_net.c`, before it became part of `src/net/` and `src/title.blood`: the message that a player left shows.
- Heretic's `p_setup.c`, before it became part of `src/play/switches.blood`: the host's `--timer` counts for everyone. In the original, each player had to give it.
- Heretic's `mn_menu.c`, `sb_bar.c`, `in_lude.c` and others: pictures that the original finds by counting on from another one are counted in the game's own WAD, so an add-on can replace one without the rest going astray. New Game starts at the first level that an add-on has in the episode, and the cheat for going to a level knows those of add-ons. Add-ons' floors take the places of those they replace. Chocolate Doom's `-merge` puts them last, which can stop an animation or move it on.
- Heretic's `g_game.c`, `in_lude.c`, `s_sound.c` and `am_map.c`, too: `UMAPINFO` in an add-on says what levels are called, which come next, where the game ends, and which sky, music and pictures they have. It can also have episodes for the menu, in `mn_menu.c`, and stories after any level, in `f_finale.c`, which the attack and use keys leave if the game goes on. What it says about bosses, as in `p_enemy.c`, goes for any level, in place of the usual: for `Ironlich`, `Minotaur` and `Sorcerer2`, with the lines that this game has, and 515, which kills all monsters. Names that start with `$`, which Steam's newest version has elsewhere, are only known for the game's own stories. After a level that doesn't lead to the usual one, or with pictures of its own, the scores say which comes next instead of showing the map of the way, as in the last two episodes. A name that is too long for the large letters is in small ones, and is cut off if it's still too long.
- Heretic's `deh_heretic.c` and the rest of its patch reader, before they became `src/heretic/patches.blood`: what a patch says that the game doesn't know is noted and passed over, where Chocolate Doom stops. A new text can be longer than the old one. A patch in an add-on's `DEHACKED` counts, not only one that `-deh` names. Blibbed works out which version of Heretic a patch is for, from where it says that texts and actions are, where Chocolate Doom takes 1.0 unless `-hhever` says another. An add-on can say it in `HHEVER`, as other engines have it. A few messages that Chocolate Doom forgets to look up can be changed, such as those for quick saves and for following on the map, as in the original program. A weapon whose frame has a thing's action makes the player do it, and a thing whose frame has a weapon's does nothing. Both crashed. A weapon's frame that starts itself without end stops the game with a message, in Doom too.
- Heretic's `p_enemy.c`, before it became `src/heretic/monsters.blood`: `--fast` works. The original had no such option.
- Hexen's `g_game.c` and `p_inter.c`, before they became part of `src/hexen/level.blood`: when a deathmatch starts, a body without a player tries the places where one can start, and takes nothing that lies there. The original had it pick things up for a player who wasn't there, and could stop.
- Hexen's `p_setup.c`, too: up to four can play. Chocolate Doom has eight, and the starts of the other four are kept: who comes back to life when all else is taken starts there, as in the original. A monster still draws one of eight to look for first, so that the random numbers stay the same. A start in a group beyond the eighth is left out, where the C wrote past the end of its list, as in MAP36 of Deathkings. In its network games, each player's class goes to the others as in Chocolate Doom's.
- Hexen's `p_acs.c`, now `src/hexen/scripts.blood`: "and" and "or" take both numbers off the script's stack. The original left the second there if the first said enough, so a loop with one could fill the stack, as in MAP32, and Chocolate Doom then stops. Dividing by 0 gives 0. A script that never waits ends after two million orders, where the original hung.
- Hexen's `po_man.c`, `p_plats.c` and `p_spec.c`: two polyobjects that are each other's mirror no longer hang the game when a line overrides their move, there's room for 1,024 lifts as in Doom, nothing happens when a line stops a lift and there is none, and a sector can have more than 20 higher neighbours.
- Hexen's `p_mobj.c` and `p_map.c`: a thing that is removed stays removed. A monster without a last state (the ones that leave no body) could be killed after something had removed it in the same tic, and was then taken out of its sector's list twice, which could hang the game. One that died of being blasted into a wall still slid along it, and was listed there when its memory was already free.
- Hexen's `p_enemy.c`, `p_inter.c`, `p_pspr.c` and others, before they became `src/hexen/monsters.blood` and the files beside it: a Maulator whose master is gone, a wyvern whose next place is missing or that has none to go to, and lightning whose other half is gone no longer crash or hang the game. Korax can be in a level without the scripts he starts, where Chocolate Doom stops.
- Hexen's `sv_save.c`, before it became `src/hexen/saves.blood`: a saved game has a 1 wherever Chocolate Doom writes part of an address that nothing reads, zeros after the end of a title or message, and the thing that a staff's bolt, a summoning or one of Korax's spirits knows by its number, as for the others. Chocolate Doom saved an address for those three, and crashed when they moved after loading. Sounds that a script started from nowhere are saved too, and each goes on where it was. Either program can go on with the other's saved games. When a game can't be saved, the game says so and goes on.
- Hexen's `g_game.c` and `p_acs.c`: nothing of the level before is left when another begins, such as the script that ran last. A script that pushes who started it does nothing when they are gone, as after loading, where Chocolate Doom crashed. On the map, the time is drawn over what a cheat shows.
- Hexen's `mn_menu.c`, `ct_chat.c`, `g_game.c` and `s_sound.c`, too: a demo's player has the status bar of their own class. In Chocolate Doom it was that of the game before. The menu saves only in a level, and says so elsewhere. The question about loading quickly has its question mark after the saved game's name. Escape leaves a line of chat, which Chocolate Doom took for a message to one of its eight players. A sign that the yellow letters don't have, such as the underscore in a message about a missing script, is a gap. What is heard while something moves goes on once in each step of the game, where Chocolate Doom counts each frame, and a sound that moves keeps to its own channel. `--fast` works, which the original didn't have.
- Hexen's `p_map.c` and `p_spec.c`, too: something that bounces when nothing has touched a wall yet does so as off one from north to south, which Chocolate Doom does only in a game that was loaded, and otherwise it stops. The search for a piece of a puzzle ends where the player's bag does. The original went on through the numbers after it when the player had more than 33 things.
- `m_controls.c`, before it became part of `src/input.blood`: the mouse wheel changes weapons, and fire, use and strafe have their original keys again.
- `g_game.c`, before it became `src/game.blood`: joysticks, keys for the next and last weapon, and taking pictures of the screen are gone, as nothing here could start them. When computers in a network game don't agree any more, the message says so in words. A deathmatch where one of the first players is missing no longer crashes as it starts.
- The renderer, `d_loop.c` and `f_wipe.c`, too: Crispy mode, when it's on, draws the level twice as fine, wider in a wide window, and frames between the steps of the game. The map is wider then too. Seen from thousands of units above or below, the end of a wall can still come around to the other side of the picture, but rows outside the view are left out, where the original stopped. More walls, floors and sprites can show at once then. Its extras change how some things look and add a few numbers and words, if you turn them on. It does the same in Heretic, where the view also looks up and down between the steps, and the artifact you use flashes by the steps of the game, not by frames. In Hexen, polyobjects are drawn between the steps too, and an earthquake shakes the view once for each step.
- `d_loop.c`, before it became `src/loop.blood`: of the two ways to keep several computers in step, only the newer one is here, which Chocolate Doom uses by itself. Someone else's `-oldsync` has no effect. The game no longer freezes after 17 hours, when the C ran out of room to count the time. Without Crispy mode's smoother motion, each step of the game is drawn once. The C drew the last picture again when it was time for the next step, so spectres shimmered twice as fast.

- The network follows Chocolate Doom 3.1.1, which is newer than the C engine this started from. That one had only the headers. Differences: nobody gets the others' moves before their own first ones arrived, as Chocolate Doom takes the first player's for its own if they come while it's still starting. The host is told when someone's WADs or patches differ. A game is never listed on the Internet, and there is no search for games, no help to get through a router, and no IPv6. Blibbed can't join only to watch, though programs that can may watch its games.

## What became Blood

| Part | Files in C |
|---|---|
| Maths and random numbers | `m_fixed.c`, `m_random.c` |
| WAD files | `w_wad.c`, `w_file.c`, `w_file_stdc.c` |
| Renderer | `r_*.c` |
| Game logic | `p_*.c` |
| Sound | `s_sound.c`, `i_sound.c` |
| Menus | `m_menu.c` |
| Status bar | `st_stuff.c`, `st_lib.c` |
| Map | `am_map.c` |
| Messages | `hu_stuff.c`, `hu_lib.c` |
| Cheats | `m_cheat.c` |
| Screens between levels | `wi_stuff.c` |
| Endings | `f_finale.c` |
| The melt | `f_wipe.c` |
| Start-up and the title screen | `d_main.c`, `d_iwad.c`, `d_net.c`, `w_main.c`, `doomgeneric.c` |
| Playing with others | Chocolate Doom's `net_client.c`, `net_server.c`, `net_common.c`, `net_structrw.c`, `net_packet.c`, `net_io.c`, `net_sdl.c`, `net_loop.c`, `d_loop.c`, `w_checksum.c` and `sha1.c` |
| The game itself, with its demos and keys | `g_game.c`, `m_controls.c` |
| The loop that runs it | `d_loop.c` |
| Memory | `z_zone.c` |
| Drawing pictures | `v_video.c` |
| Screen, clock, keys and quitting | `i_video.c`, `i_timer.c`, `i_input.c`, `d_event.c`, `i_system.c` |
| Options and files | `m_argv.c`, `m_misc.c` |
| Tables | `info.c`, `sounds.c`, `d_items.c`, `tables.c` |
| Variables and structures | `doomstat.c` and the headers |
| Settings | `m_config.c` and the code in other files that fed it |

## What is gone

- `dstrings.c`, as its words are in `src/menu.blood`. `doomdef.c` was empty.
- Nothing used these: `mus2mid.c`, `memio.c`, `d_mode.c`, `i_endoom.c`, `statdump.c`, `i_joystick.c`, `i_cdmus.c`, `i_scale.c`, `m_bbox.c`, `dummy.c`, and others that nothing includes.
