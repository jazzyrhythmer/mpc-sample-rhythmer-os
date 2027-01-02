# RHYTHMER OS — User manual

RHYTHMER OS **0.6.0** for MPC Sample. Choose a chapter from the contents, or follow [Your first groove](FIRST_GROOVE_020_EN.md) to build and save a clip from scratch.

## Essential controls

![Essential button combinations](../runtime/docs/images/rhythmer/practice-controls.svg)

**Push** means press and release the large rotary encoder. **Turn** means rotate it. **B1 / B2 / B3** are the three buttons above the screen, from left to right. **K1 / K2 / K3** are the three knobs below it.

| Task | Controls | Result |
| --- | --- | --- |
| Return or cancel | Hold SHIFT, push the encoder, then release SHIFT | Back/cancel on most pages and in MENU. In MIXER it renames a used track; in SONG it adds a marker. |
| Open MIXER | Press PAD FX + KNOB FX together | Select and mix tracks; MENU → HERE → TRACK SETUP changes the selected track's instrument/type. |
| Select a track | Hold PAD BANK, tap pad 1–16, release PAD BANK | The header changes to that track. This does not record a note. |
| Play the selected instrument | Press SAMPLE | Pads play the selected instrument. |
| Choose clips for one track | Press SEQ, then B1 until CLIPS is shown | Pads choose clips, not notes. |
| Launch scenes across tracks | Press SEQ, then enable Settings → SEQ → Scenes and use B1 until SCENES is shown | Recall the clips or off states stored for the scene. |
| Open Step Edit | SHIFT + SEQ | Edit steps in the selected clip. |
| Open GEN | CLIPS → SHIFT + B3 | Open clip generation. Check the target before applying. |
| Fine-adjust a value | Touch its K1–K3 knob, then SHIFT + encoder turn | Fine adjustment; this is **not** Back. |
| Undo / Redo | SHIFT + − / + | Undo/redo supported project edits. Not every plug-in knob has project Undo. |
| Save / Save As | SHIFT + Pad 16 → B1 SAVE; hold SHIFT + B1 for SAVE AS | First SAVE and SAVE AS choose a folder and name. |
| Stop all current audio | Press STOP twice within 400 ms | Cut notes and effect tails. A new note or PLAY resumes sound. |

A single PAD BANK tap changes the pad bank. Holding it while selecting a track does not. If NOTE REPEAT or ARP is active, rate choices can temporarily replace soft-key menus. Turn the repeat/arp off before following a menu instruction.

## System structure

![Projects, tracks, clips and scenes](../runtime/docs/images/rhythmer/practice-map.svg)

### The four things you select

| Item | Meaning | How to select it |
| --- | --- | --- |
| Project | The complete session: tracks, clips, mix and arrangement | SHIFT + Pad 16 → SAVE / OPEN / NEW; SHIFT + B1 SAVE AS chooses a folder/name |
| Track | One part of the session; its instrument/audio, clips and mix | PAD BANK + pad 1–16, or MIXER |
| Clip | Notes and supported motion for one track; up to 128 per track | SEQ → B1 CLIPS → clip pad |
| Scene | Clip links and off states across tracks | SEQ → B1 SCENES → scene pad |

A scene remembers which clip to play on each track or which tracks to turn off. A new scene has no links yet. Launch a clip to keep a choice, then return to SAMPLE to play notes.

### What a track can contain

- **Drum / Sample Kit:** independently loaded audio pads. Load samples or an MPC kit.
- **Keygroup:** one sample or multisampled instrument played across notes.
- **Plugin:** one synth/percussion instrument. **Rhythmer Kit is a plug-in** with sixteen different pad sounds; other instruments focus on one sound across pitches.
- **MIDI:** notes/control sent to an external instrument. It needs external audio routing to be heard.
- **Audio:** an input take recorded against a clip.
- **EMPTY:** no instrument. TRACK TYPE can make a track EMPTY while keeping its clips. DELETE TRACK separately removes its sound and clips after confirmation.

A first install starts in Basic. Track types remain available in both modes. Settings → FEATURES = FULL exposes advanced pages such as Sends and Motion/Mod/Macro. Existing project content is not deleted when switching modes.

### Where a change applies

| Control | Applies to |
| --- | --- |
| P11 Volume / P11 source parameter | Selected Rhythmer Kit pad 11 |
| KIT CUTOFF / KIT RESONANCE | The whole Rhythmer Kit |
| Individual engine CUTOFF / RESONANCE | The current instrument; linked between PRESETS and EDIT |
| Track LEVEL / PAN / PERFORM | The selected track |
| SEND A–D | Sends from a track/pad to shared buses, according to track type |
| Project key/scale/tempo | Shared project settings |

### Save the right thing

- **Project:** the session, including notes, arrangement and instrument state. SAVE keeps the project; idle autosave updates a separate recovery copy. SAVE AS makes a separate project.
- **User Sound:** a reusable instrument sound, without the song's notes.
- **User Kit:** a reusable kit and its edited pad sounds, without the song's notes.
- **SD backup:** keeps source samples and all project/preset files. Saving a preset is not a source-audio backup.

### Choose the screen for the task

![Hold PAD BANK and tap a pad to select its track](../runtime/docs/images/rhythmer/103-padbankheld.png)

| Screen | What the pads do | Use it for |
| --- | --- | --- |
| SAMPLE sound screen | Play notes, kit sounds or sample chops | Audition, record notes, choose presets and edit sounds |
| MIXER | Select tracks | Track faders, pan/sends, EQ and compression; MENU → HERE → TRACK SETUP changes type |
| SCENES | Launch one scene across tracks | Change several tracks together |
| CLIPS | Launch clips on the selected track | Pick the clip you will edit or generate |
| Step Edit / Roll | Edit steps or note events | Program or correct the selected clip |
| BRK PERF | Play chops or performance commands, depending on its numbered page | Perform the Break Engine |

The header identifies the selected track. Check it before loading, editing or generating. Selecting track 2 does not automatically mean you are playing its notes: press **SAMPLE** to play its instrument. Older documents call this sound screen “Stage”.

If a pad changes a clip number instead of playing a sound, you are on CLIPS or holding SEQ. Release SEQ and press SAMPLE.

## 3. Start a project and add an instrument

![B2 creates a kit track. B3 starts empty.](../runtime/docs/images/rhythmer/103-new-000.png)

![An unused track: turn to Plugin and push; MIDI/Audio are also available](../runtime/docs/images/rhythmer/103-empty-000.png)

Save any current work first. Press **SHIFT + pad 16**, release SHIFT and press **B3 NEW**. If prompted, save the current project or cancel. On **Start a new project?** choose **B2 KIT** for Rhythmer Kit with K-WASUB / 909 on track 1, or **B3 EMPTY** to start without tracks. The complete SD installation must include Rhythmer Kit. If that plug-in is missing the kit option may open a factory sample kit instead. **B1** cancels.

To add a plug-in on a different track:

1. Hold **PAD BANK**, tap an unused track pad, then release PAD BANK. Check the track number.
2. If necessary press **SAMPLE**. An EMPTY track shows type cards.
3. Turn the encoder to **Plugin** and push it.
4. In the plug-in browser, turn to the engine name and push to load it.
5. Wait for loading to finish. Press **SAMPLE** to play it.

The type cards are **Drum / Keygroup / Plugin / MIDI / Audio**. The existing-track **TRACK TYPE** menu also offers **EMPTY**; these types are available in Basic and Full. To show Full: **SHIFT + Pad 8 → Settings → K1 FEATURES = FULL** on the main Settings page. Changing Basic/Full does not delete tracks or notes.

| Type | What it contains | What to load |
| --- | --- | --- |
| Drum | A native sample kit with independently loaded pads | Samples, an MPC kit or input recording |
| Keygroup | One sample or multisampled instrument across the keys | WAV, SFZ, MPC keygroup program, EXS, SoundFont or DecentSampler instrument |
| Plugin | One plug-in instrument | An engine from the installed plug-in list; Rhythmer Kit is also here |
| MIDI | Notes sent to external equipment | Choose an output port/channel; connect the external instrument's audio separately |
| Audio | A recorded input take on the track's clip | Configure INPUT, then record with SEQ RECORD + PLAY |

Drum and MIDI have a second source-selection step. **B1 BACK / SHIFT + encoder push** returns from sources to types, then to the previous track screen. An entirely empty project can return to MIXER.

An intentionally empty **Sample Kit** is not the same as an EMPTY track. On its **SOUND / TRIM** page, encoder push opens **SAMPLES** for the selected empty pad, even when every pad is empty. To change this track’s type, use **MIXER → hold encoder → HERE → TRACK SETUP → TRACK TYPE**. The printed **SAMPLE SELECT** button opens the same sample browser; **SAMPLE RECORD** opens input recording.

## 4. Replace an instrument or change track type

![MIXER → hold encoder → HERE: select TRACK SETUP](../runtime/docs/images/rhythmer/103-menumixer.png)

![TRACK SETUP: replace an instrument, change type or delete separately](../runtime/docs/images/rhythmer/103-trackactions.png)

![TRACK TYPE changes the selected track’s role while retaining its clips; all six types are available in Basic and Full](../runtime/docs/images/rhythmer/103-tracktypes.png)

**Start:** select the target track, then press **PAD FX + KNOB FX → hold encoder → HERE → TRACK SETUP**.

| Item | What it changes | What it keeps |
| --- | --- | --- |
| CHANGE PLUG-IN | The selected track's plug-in | Clips and track mix; confirm replacement when asked |
| LOAD SAMPLE on a sample track | The selected pad's sample | Other pads and the track's clips |
| TRACK TYPE | Plugin / Sample Kit / Keygroup / MIDI / Audio / Empty in Basic and Full | All 128 clips, selected clip and track mix; type-specific sound state is replaced |
| LOAD MPC KIT | The kit from a project/program | Destination clips; it does not open the whole source project |
| DELETE TRACK | Sound and clips | This is a separate confirmed deletion; Undo can restore it |

You can also open an instrument's preset list and press **B2 PLUG-INS**, or press **SAMPLE SELECT** on its plug-in track. These enter the instrument browser. Effect preset lists do not replace track instruments.

**Back before confirming** keeps the current instrument. Recording and frozen tracks have additional protections: finish the recording, or answer the thaw/unfreeze prompt before replacing them. Selecting another track from an instrument-owned browser closes that browser and opens the new track's sound screen. Bus/master effect screens remain shared.

## 5. Find and load presets

![Rhythmer Kit PRESETS: DRUM-X, whole-kit CUTOFF / RESONANCE and TRACK LEVEL](../runtime/docs/images/rhythmer/103-drums-home-000.png)

![FM-106: A68 Synth Pad in the original bank](../runtime/docs/images/rhythmer/103-chords-home-000.png)

1. Select the plug-in track and press **SAMPLE**.
2. Press **B1** until its **PRESETS** page is selected. The engine and current preset name are shown.
3. Turn the encoder to step through presets from the main page. Push it to open the full list.
4. In the list, turn to an item, then **push / B3 LOAD** to load it. Moving the list cursor alone does not load it.
5. Use **B1 BACK** or **SHIFT + encoder push** to return. B1 moves up a preset folder before leaving it.

Encoder and −/+ navigation wrap from the last preset to the first, and back. This applies inside the current preset folder; User Sound / User Kit entries participate in the list. Loading a factory preset can replace your unsaved sound edits. Save a User Sound/Kit first if you want to keep them.

A normal instrument plays **one sound across pitches**. It does not assign a different factory preset to every pad. Use Rhythmer Kit when you want sixteen different sounds on one track.

### Factory presets

| Engine | Included original presets | Notes |
| --- | --- | --- |
| Amino | 324 | The original factory bank and embedded waves |
| Fizzik | 31 | The original factory bank |

### Install an instrument or effect from GET MORE

Insert the card and connect to the internet. Open **PLUG-INS** from the destination slot. Choose **GET MORE** at the bottom of the list or open **Schwung → Get more**. An instrument, an audio insert and a MIDI FX slot show different compatible items. Turn to an item, push for details and follow **B3 INSTALL / UPDATE / LOAD**. Allow the download to finish. Leaving the list does not cancel a transfer. Updating an active plug-in can interrupt sound briefly. Use **B2 REMOVE** only after checking the selection and confirmation.

For a browser install, use **Get more** on the device web page. Under Schwung use **Install from a file** for a local module archive. A cached list may appear offline. A visible title alone does not mean the plug-in is installed.

## 6. Edit the sound, then save a reusable preset

![FMini-1: source sound-design controls](../runtime/docs/images/rhythmer/103-fmini-edit-000.png)

![User Sound: choose a slot and save](../runtime/docs/images/rhythmer/103-fmini-save-000.png)

On a plug-in sound screen, **B1 cycles PRESETS / EDIT**. Press it until **EDIT** is selected.

- Turn the encoder to move through rows of up to three controls. The visible names identify the current row.
- Turn **K1 / K2 / K3** to edit the corresponding visible values.
- To fine-adjust, touch that knob first and hold **SHIFT** while turning the encoder.
- ENV/LFO/FX controls appear when the original engine provides them. They are sound controls, not a requirement to add a separate project modulator.
- The PRESETS main filter and its matching EDIT control are linked. They do not create a second filter.

Look at the header. On **EDIT**, scroll past the save controls to reach the sound parameters. On **SAVE SOUND**, **SAVE KIT** or **PAD SOURCE**, press **SHIFT + encoder push** to return to the previous EDIT row.

To save a User Sound:

1. From the sound screen's **EDIT**, push the encoder to open its tools.
2. Select **SAVE** if it is not already open.
3. Set **K1** to a slot, turn **K2 SAVE SOUND**, and wait for **K3 STATUS = READY**.
4. Return to **PRESETS**, open the list, select the saved **User Sound** and push / LOAD to reload it.

The same slot is overwritten. User presets save instrument settings, not the song's notes or original sample files. Save the project separately and keep source samples on the card.

### MIDI Learn

Use an external knob to change the visible control, follow the selected track or keep one part of the mix under your hand while playing another track. A pad can switch one effect on and off.

#### Start here · assign a knob to K1

1. Connect the controller. For the MIDI input jack choose **MIDI port → External**. For a USB connection choose **USB**. A USB controller plugged directly into the MPC needs USB host mode. Set a knob to **Absolute CC**, channel 1, CC 71, range 0–127. The numbers below are examples. Use unused channel and CC pairs.
2. Select a track. Press **SHIFT + Pad 8**. Turn the encoder to **MIDI** on the bottom row and push it. On **MIDI CONFIG**, check the port and look for **IN** as you move a control. The Remote channel can stay off.
3. Turn the encoder down past the Remote and CV/sync rows to **Learn K1 CC**. Push once. While **Learning** is visible, move the external knob within **10 seconds**. Look for **Ch 1 CC 71**.
4. Stop moving the knob for a second. Press **B1 BACK** to return to Settings, then **B1 BACK** again to return to the previous page. Turn the external knob slowly. Learning itself leaves the value alone. The next movement can jump to the knob position.
5. On a Filter effect, K1 changes **CUTOFF**. Select another sound control row and the same knob follows its first supported sound control. It cannot choose a file or change a menu selection.

![Choose MIDI on the bottom row of Settings](../runtime/docs/images/screens/midilearn-door.png)

![K1 assigned to channel 1, CC 71](../runtime/docs/images/screens/midilearn-cards.png)

#### Control a row or a track

**Learn K1 CC**, **Learn K2 CC** and **Learn K3 CC** follow the visible sound controls. **Learn Shift+K1 CC**, **Learn Shift+K2 CC** and **Learn Shift+K3 CC** address the second set directly, without holding SHIFT. A card with no supported sound control does nothing. Try CC 72 on K2 to change **RESO** next to cutoff.

**Learn track level CC** and **Learn track pan CC** follow the selected track on supported sound and mixer pages. For example, assign two faders to CC 75 and CC 76. Select track 1 to mix the drums, then track 2 to mix the bass. These are track controls, not individual kit pads.

#### Follow the selected track or stay on track 1

1. Select track 1 and press **SHIFT + KNOB FX**. Turn the encoder to **Filter**. If needed, push on **+**, choose the effect family and load Filter. Turn the MPC's own **K1 CUTOFF** slightly. This tells Learn exactly which parameter to use.
2. Open **SHIFT + Pad 8 → MIDI**. Choose one of the two rows below, push the encoder and move an unused knob. Leave the knob still for a second and go back twice.
3. For **Learn parameter CC**, try CC 70. Turn the knob on Patterns. The cutoff still moves. Select track 2. If it has Filter in the same slot, its cutoff now moves. If the slot contains Room instead, Room stays unchanged.
4. For **Learn global CC**, first return to track 1 and turn its cutoff again. Repeat the learning steps with CC 74. Now select track 2 and turn CC 74. Return to track 1 to check its cutoff. The control addressed track 1 while you stayed on track 2.

![Turn K1 on the MPC to identify Filter cutoff](../runtime/docs/images/screens/midilearn-filter.png)

![Move the controller while the global row says Learning](../runtime/docs/images/screens/midilearn-global.png)

Global also supports track level, pan and sends, bus returns, the master compressor and compatible track, bus or master effects. Try turning a send on the MPC before learning. Track changes can write automation when recording. Bus and master changes do not write to the selected track's Motion lane.

#### Switch an effect with a pad

1. Set an external pad to **Momentary CC**, for example channel 10, CC 80. Send **127 on press** and **0 on release**. A note pad plays notes. A toggle pad may need two presses.
2. On the chosen track, bus or master effect, turn one physical effect knob. Tapping that effect's **MUTE** also selects it but changes its bypass state.
3. Open **SHIFT + Pad 8 → MIDI → Learn FX bypass CC**. Push the encoder and press the external pad once. Release it and wait a second. Back out to the effect.
4. Press once to bypass an active effect. Release leaves it bypassed. Press again to hear the effect. You can select another track without redirecting the pad.

![Two assignments share the named mapping list. The number is a count, not a CC number](../runtime/docs/images/screens/midilearn-bypass.png)

#### Cancel, remove or troubleshoot

- **Cancel** with another push, a turn to a different row or **B1 BACK**. The prompt also expires after 10 seconds.
- **Remove** a K, shifted K, track level or pan assignment with **Minus** on its row. For a parameter, global or bypass assignment, push on **Forget parameter CC** and move the assigned knob or press its pad.
- **Storage** uses device settings across projects and restarts. The eight row assignments are separate from 16 shared parameter, global and bypass slots. On the parameter Learn rows, **2 / PUSH** means two shared slots are in use. A global target uses an address such as track 1, slot 1, Filter. Check that address when loading a different project.
- **No response** can mean that the controller is still moving from learning. Stop for at least 0.6 seconds. Check the channel and CC, even on a different MIDI port. A channel and CC pair can have only one Learn assignment. Reusing it moves the assignment. **CC used by Remote** means you need another pair. Avoid CC 0, 1, 4, 6, 32, 38, 64, 96–101 and 120–127.
- **Turn sound knob first** means you need a supported physical control. **No target / maps full** means check the target or clear a shared slot. Named plug-in mappings check the plug-in and parameter identity. For changing Sound Rack layouts use K1–K3. Pad, input, loop and submix effects and Knob FX A/B performance controls are outside global mapping.
- **Where to test** · Return to a sound, mixer or track FX page. Named controls also work on Patterns, Song and Roll. Global controls add pages such as Steps, Motion and Looper. Close GEN, JAMS, export and other dialogs first. Browsers and Settings do not audition mappings. Mapped CCs are consumed even where a control is inactive.

#### Clear all MIDI Learn

1. Press **SHIFT + Pad 8**, open **MIDI** and scroll past **Forget parameter CC** to **Clear all MIDI Learn**.
2. Check the total before you press the encoder. It includes K1–K3, their shifted controls, track level and pan, parameter and global mappings, and FX bypass pads across all projects.
3. Press **B1 CANCEL** to keep everything or **B3 CLEAR** to remove all learned assignments. The count returns to zero. This cannot be undone. Remote CC settings, MIDI channels, sync and project files stay unchanged.

![The total includes all learned controls.](../runtime/docs/images/screens/midilearn-clear.png)

![B1 cancels. B3 clears all MIDI Learn assignments.](../runtime/docs/images/screens/midilearn-confirm.png)

MIDI Learn contributed by [righteousbanana](https://github.com/righteousbanana94).

### Put MIDI FX before the instrument

![Choose a MIDI effect](../runtime/docs/images/rhythmer/103-stagenotefxpicker.png)

![Adjust Strum before playing chords](../runtime/docs/images/rhythmer/103-stagenotefxstrumpage.png)

Press **SAMPLE** and cycle **B2** to **MIDI FX**. Push on **+**, turn to an effect, then press **B3 ADD** or push. **B1 BACK** exits the picker. Play the same clip and compare the effect enabled and bypassed. Up to four effects process notes from left to right, after Chord, Arp and Note Repeat. They also process live pads and MIDI input.

On a kit the chain applies to the whole kit. Try STRUM, ECHO or RANDOM. Check the chain after changing track type. For delayed audio use a mixer effect instead. GEN writes clip events while MIDI FX changes what those events play.

## 7. Use Rhythmer Kit

![User Kit: choose a slot and save the complete kit](../runtime/docs/images/rhythmer/103-kit-save-000.png)

![Rhythmer Kit: selected pad sound controls](../runtime/docs/images/rhythmer/103-kit-edit-000.png)

![Rhythmer Kit: choose a pad engine and sound](../runtime/docs/images/rhythmer/103-kit-source-000.png)

Load **Rhythmer Kit** from the top of the plug-in list. It has **complete factory kits**, with pads 1–16 filled. Start with bank A.

Rhythmer Kit includes 32 Weird Dreams kits made by pairing its 64 original eight-voice banks, plus one KrautDrums kit with all 16 original voices. Source patches keep their original values. Pad routes are ordered for Rhythmer's GEN lanes. KrautDrums uses its second snare in the clap lane; the original source has no clap instrument. Both sources are selected inside Rhythmer Kit rather than as separate instruments in the main plug-in list.

| Task | Procedure | Check |
| --- | --- | --- |
| Change the whole kit | PRESETS → choose another kit | Multiple pad sounds change |
| Change one pad's source | Sound screen EDIT → encoder push → PAD SOURCE; hit the pad, then K2 ENGINE / K3 SOUND | The selected P number and engine/sound name match the pad |
| Mute / unmute one pad | SAMPLE → MUTE → hit the pad; hit it again to unmute | Only that pad stops starting new notes |
| Change one pad's volume | Return to the sound screen's EDIT; hit the pad; use the first row's K1 Pxx Volume | Only that pad's level changes |
| Shape the whole kit | PRESETS KIT CUTOFF / KIT RESONANCE | All pads pass through the same whole-kit filter |
| Save the whole kit | Tools → B3 SAVE → K1 slot → K2 SAVE KIT → STATUS READY | User Kit appears in KIT PRESETS |

The tool's **B3** cycles **PAD SOURCE → SAVE → EDIT**. Its **B2 KIT PRESETS** opens the preset list. **SHIFT + encoder push** returns to the original sound-editor position.

**KIT …** means a whole-kit control. **P01 … / P11 …** means that selected pad's control. Hit a different pad to edit it. A pad's engine can also have its own filter. This is separate from the whole-kit filter. Do not expect the KIT CUTOFF value to change when selecting another pad.

### Mute and solo kit pads

1. Select the Rhythmer Kit track and press **SAMPLE**. Use its **Drums** pad layout and leave **16 Levels** off.
2. Tap **MUTE** to latch mute mode, then hit a pad to mute/unmute it. Alternatively, hold MUTE while hitting pads and release MUTE afterwards.
3. While mute mode is active, **SHIFT + pad** solos that populated pad across banks A–D. Repeat on the soloed pad to restore the populated pads.
4. Tap **MUTE** again to leave latched mute mode. Pad mute settings remain active while clips and live notes play.

Muted pad LEDs are red; a soloed pad is white. The screen says **Mute: pads** and shows the affected pad number after a change. **SHIFT + MUTE** clears all pad mutes and track mute/solo states across the project. On **MIXER**, MUTE + pad still operates on whole tracks. Hold PAD BANK to select a different track as usual.

Pad mute blocks new notes from the pads, sequencer and incoming MIDI; existing release and effect tails decay naturally. It does not change pad volume, the sound design or the recorded pattern. Mutes belong to the project, survive project save/load and remain when changing the kit preset. User Kit presets do not store track mute settings. A frozen kit plays a stereo print: accept the existing UNFREEZE prompt, then repeat the mute action to edit its individual pads.

### Change one rhythm with KIT LANE

![Select KIT LANE on the kit track](../runtime/docs/images/rhythmer/103-gen-000.png)

![Pad 4 selected with HAT as the role](../runtime/docs/images/rhythmer/103-lane-000.png)

![B2 reads REVERT while the temporary lane plays](../runtime/docs/images/rhythmer/103-preview-000.png)

1. Select a Rhythmer Kit track. **SEQ → B1 CLIPS → SHIFT + B3 → KIT LANE**. Turn the encoder to select each menu item and push to open it.
   Shortcut — **SAMPLE → hold encoder → HERE → KIT LANE**. KIT LANE is unavailable on native Drum tracks.
2. Tap the pad to edit. Check the bank, pad number and voice. A2 and B2 lock independently. Hold **SHIFT** and tap a pad to lock or unlock it against lane generation. A lock does not mute the pad.
3. Turn to **ROLE** and push through Kick, Snare, Hat, Perc, Tom and Clap. Check the suggested role and change it as needed. This leaves the loaded sound alone. Set **K1 DENSITY** for hits, **K2 GHOST** for quieter notes and **K3 END FILL** for the final four steps. Change **VARIATION** for a new seed. If the main hits stay in place, raise **SYNCOPATION** to move some accents to neighbouring steps.
4. The strip shows the first 16 steps. Turn K3 to see the final 16. Taller bars indicate louder hits. Short grey marks indicate rests. Start playback of this clip and wait for the count-in. **B2 PREVIEW** temporarily plays the new lane. **B2 REVERT** restores the original. Listen as you turn the knobs. The latest setting takes effect on the next sixteenth. Wait for that step before applying. Changing pads or leaving the sheet cancels preview.
5. **B3 APPLY** replaces only the chosen lane. If it contains no new hits, press APPLY again within four seconds only if you want to clear it. **B1 BACK** exits without applying a preview. A locked pad, an unloaded pad, a Euclidean lane or a full clip can prevent an edit. Save the project to keep the notes. Locks are session controls.

## 8. Load samples or an MPC kit

![Sample browser: choose and preview a file for the selected pad](../runtime/docs/images/rhythmer/103-samplespreview.png)

### Load a file onto one pad

![Empty sample pad: push to load; SAMPLE SELECT browses files and SAMPLE RECORD records input](../runtime/docs/images/rhythmer/103-padempty.png)

1. Select a **Drum / Sample Kit** track. Press **SAMPLE** and hit the destination pad.
2. Press **SAMPLE SELECT**. Check the destination track/pad in the browser header.
3. Use the encoder to choose folders/files. **B2 CARD / INTERNAL** switches storage. **B3 PREVIEW** auditions files as you select them.
4. Push on a file to load it onto that pad. Wait for loading to finish.
5. Press **SAMPLE**, then hit the pad to check it. Other pads remain as they were.

WAV, MP3, FLAC, Ogg Vorbis and AIFF are supported. A long file may be streamed or cached; allow preparation to finish. On SOUND/TRIM, encoder push on an empty selected pad opens the same sample browser, including when all pads are empty. SAMPLE SELECT opens it directly; SAMPLE RECORD opens input recording.

### Change one pad or the whole sample kit

On a native sample kit, select a pad first. Cycle B3 to **FILTER**. The normal knobs affect the pad. In FULL, hold SHIFT on FILTER to edit the kit and check for the KIT label. Release SHIFT before adjusting the pad again. For Rhythmer Kit use the plug-in PRESETS controls in chapter 7.

### Load only a kit from another MPC project

Select the destination track, open **MIXER → hold encoder → HERE → TRACK SETUP → LOAD MPC KIT** and choose the project/program. Use **B2** to choose card/internal storage when offered. This loads its kit onto the selected track; opening a project from the **Project OPEN** screen is a different action and replaces the current project.

On the native sample track, press **B1/B2/B3 repeatedly until the required caption appears**: SOUND, TRIM, TUNE, AMP ENV, PLAY, MIX, FILTER and FILT ENV are available in Basic. Full adds layers, colour, sends, follow, cloud and kit-filter pages. A direct Trim shortcut can enter TRIM instead of SOUND.

### Load kit layers and decide whether to bring the buses

In LOAD KIT start on **WHOLE KIT**, push to browse and check the current track before replacing its sounds. Use **B2 SEND FX** to exclude the source send effects when keeping your own mix. A native sample pad can use up to eight layers. Check the layer and its velocity range before changing a sample. This differs from selecting a Rhythmer Kit pad engine.

### Sustain a sample and save its settings

Select a loaded sample pad. Cycle **LOOP** through On, Ping-pong, Quantum and Off. Ping-pong reverses at the end and comes forward again at the loop point. Quantum sustains the tail while you hold the pad. Adjust END to change the sound it holds. Use **SHIFT + SAMPLE SELECT** to save the sample with its pad settings. For gentle finger drumming try **Settings → PADS → Pad response → Light**.

## 9. Record and play clips

![A1 on track 2. The bottom row sets length, grid and swing.](../runtime/docs/images/rhythmer/103-drums-clip-000.png)

![The playhead moves through the recorded hits](../runtime/docs/images/rhythmer/103-drums-roll-020.png)

A clip contains notes, step timing and motion for one track. The same pad number on two tracks can play two different parts. A scene recalls those choices together.

1. Select the track. Press **SEQ**, then **B1 CLIPS**.
2. Select the clip pad you want to use. Bank A pad 1 is clip 1.
3. Set **K1 LENGTH**, **K2 Q** and **K3 SWING** on the clip settings row. Start with 4 bars, 1/16 and 50%.
4. Press **SAMPLE** to return to note-playing pads.
5. Press **SEQ RECORD**, then **PLAY**. Play the pads after any count-in.
6. Press **SEQ RECORD** again to stop recording while playback continues. Press **STOP** to stop playback.

If pads switch clips, return to SAMPLE before recording. If you hear no click, use TAP TEMPO's click controls; you can also enable the count-in with **SHIFT + Pad 4**. Use **SHIFT + SEQ** for Step Edit, or the SEQ editor's Roll page to correct notes. Read the editor's current header to confirm the track and pattern.

### Edit notes and nudge a group

Open **SEQ → B2 ROLL**. With SEQ RECORD off, a pad auditions the sound and selects its row. To enter notes at the cursor, stop and enable SEQ RECORD. Turn it off before auditioning again. The ruler reads bar, beat and step.

Double-tap **SHIFT** for SELECT. Move with the encoder and −/+ and push to mark individual notes. Use **SHIFT + K1 NUDGE** to shift marked notes by ticks. Check the result against the kick. For a linked group of notes, moving the selection keeps their spacing.

### Launch a scene and insert it into Song

![Choose the scene pad and check its follow settings](../runtime/docs/images/rhythmer/103-scenes.png)

![Capture the current clip choices](../runtime/docs/images/rhythmer/103-scenescapture.png)

Enable **Settings → SEQ → Scenes**. Press SEQ and cycle B1 between **SCENES** and **CLIPS**. Pick a scene first, then choose the clips for its tracks. **SEQ + STOP** turns the selected track off in that scene. To change one scene without editing a shared clip, copy the clip to an empty pad and select the copy.

On SCENES press the scene pad, hold the encoder and choose **INSERT INTO SONG**. Choose the bar and use **B3 PLACE**. On SONG hold the encoder on an existing clip and choose **MOVE CLIP** to reposition it on free bars of its own track. Confirm with **B3 PLACE**. To build a complete arrangement in one step see ARRANGE SONG below.

On CLIPS, hold **SEQ** to use the track's launch pads. Hold a pad while adding more clip pads to build a chain. In Full, try **SHIFT + B2 FOLLOW → Return** on a fill so the previous clip resumes after the fill. K3 swing on CLIPS and K3 in Time Correct change the same clip swing. Use Settings → SEQ → Metronome to change the click sound.

### Record movement and mutes

With **SEQ RECORD** on, open MIXER, hold **MUTE** and tap a track pad to write **TRACK MUTE** into its playing clip. Check MOTION on that track. A Rhythmer Kit pad mute affects a voice inside the track. To record a performance effect, play the pads on Flex Beat with SEQ RECORD on. Turn recording off before trying another effect.

![MOTION for recorded changes](../runtime/docs/images/rhythmer/103-motion.png)

![MOD: connect a project modulator to a target](../runtime/docs/images/rhythmer/103-modlfo.png)

Full exposes Motion/Mod/Macro; B3 cycles them and SHIFT + B3 ADD adds a supported target. A plug-in's internal LFO and the project's MOD page are different systems.

### Set input monitoring before a take

On Record press **B2 FX** to open the input effects. On that screen check MONITOR to hear the input and REC WET to include effects in the take. For the knob effects from Record use **SHIFT + B2**. Start with monitoring off if the input already reaches the speakers through another route.

### Turn a recorded phrase into notes

![Check the input meter first](../runtime/docs/images/rhythmer/103-record_notes_ready.png)

![Choose the input sound and detection mode](../runtime/docs/images/rhythmer/103-record_notes_settings.png)

1. Choose a **plug-in, keygroup or MIDI** track and an unused clip. Connect the input and check its level. Press **SAMPLE RECORD**. For a recent phrase use **SHIFT + SAMPLE RECORD**.
2. Open **SHIFT + B1 NOTES**. Choose Voice, Guitar, Bass, Piano or Other. Use Mono for a single line and Poly for chords. Record the phrase. Use **PLAY** to check it and adjust **SENSITIVITY** if notes are missing or doubled.
3. Set **BENDS** to Off for steady notes, Steps for separate semitones or Bend for a continuous pitch lane. Open **ROLL** and use the bar, beat and step ruler to correct the result, especially for chords.
4. For single-note guitar or bass monitoring use **SHIFT + B3 LIVE** on Record. To print a plug-in or keygroup to audio, use **B3 PRINT** on Record.

## 10. Generate notes without losing the wrong track

![GEN main menu: check the target tracks before applying](../runtime/docs/images/rhythmer/103-main-000.png)

![GEN setup: select a four-track group and sound replacement mode](../runtime/docs/images/rhythmer/103-setup-000.png)

**Entry:** select the target track → **SEQ → B1 CLIPS → SHIFT + B3 GEN**.

| Operation | Result | Instruments |
| --- | --- | --- |
| GEN 4 TRACKS | Generate the selected 4-track group | SOUND + MIDI assigns a kit to its first track and instruments to the next three |
| MUTATE 4 TRACKS | Vary that group's current clips | Existing instruments stay |
| GENERATE Tn / MUTATE Tn | Existing engine-adapted generation on the selected track | Its instrument stays; Rhythmer Kit receives drum clips |
| CHORD GEN | Explicit chord progressions, Block / Arp / Strum, on the selected instrument track | Its instrument stays; separate from GENERATE Tn |
| GENERATE MIDI / MUTATE MIDI | Work on the range in GEN SETUP | MIDI ONLY keeps the instruments |
| ACID GEN / BREAK GEN | Open engine-specific generation | Shown only for the matching track |

For four-track generation, open **GEN SETUP**, set **K3 GEN MODE = SOUND + MIDI**, choose **K1 SONG GROUP = 1–4 / 5–8 / 9–12 / 13–16**, and confirm. This can change that group's instruments and clips. Use an unused group if you want to keep an existing part.

For one track or a range without instrument replacement, choose **MIDI ONLY** in GEN SETUP and set **MIDI FROM / TO**. Identical start/end track numbers target one track. A GENERATE Tn command is also a direct one-track action.

Back returns **sub-generator → GEN main → CLIPS**. Applying generation remains in the generator so you can compare another result. **SHIFT + −** undoes a supported generation operation. General GEN exposes Seed; Acid GEN does not.

### Track GEN and Chord GEN are separate

**GENERATE Tn / MUTATE Tn** retain the original engine-adapted track workflow and its genre/energy/seed controls. They do not switch to Chord GEN after you have used it. A melodic part can include chords when its original genre/role calls for them. Rhythmer Kit receives the selected genre's drum part; Acid and Break retain their specialized routes.

**CHORD GEN** explicitly controls a harmonic progression and how its notes are played. Only NEW CHORDS / MUTATE CHORDS inside that screen use its settings. It changes the selected track's current clip, keeps the instrument and other tracks, and leaves project BPM/key/scale unchanged.

### Generate chords on one track

1. Select the instrument track and open GEN.
2. Select **CHORD GEN** and push the encoder. The sound remains loaded. **GENERATE Tn / MUTATE Tn** remain separate, engine-adapted single-track generation commands.
3. **B2 PAGE** cycles five pages; the header shows the page count and current key/scale.
4. Set **CHORDS** (1–8 chord changes across the phrase) and **BARS** (1–16). **CLIP** changes rhythmic density; **CHORD COLOR** changes harmonic complexity.
5. Set **ENERGY** for accents/dynamics, **PLAY STYLE** for block chords, arpeggios or strum, and **GATE** for note length. **PLAY RATE** is arp subdivision or strum spacing; it is inactive for block chords.
6. Use **VOICING / REGISTER** to set spacing and pitch range. Mono instruments play successive chord tones.
7. **KEY SOURCE = PROJECT** follows the project. Changing KEY or SCALE selects **LOCAL**, affecting only generated notes. Advanced, borrowed and chromatic progressions may contain intentional non-scale tones.
8. Choose **NEW CHORDS** and push. **MUTATE CHORDS** retains the harmonic progression and varies articulation. Undo restores the notes and generation state. Back returns to GEN.

![Chord GEN page 1: genre, progression family and number of chord changes](../runtime/docs/images/rhythmer/103-chordgen-000.png)

![Chord GEN page 2: phrase bars, rhythmic density and chord complexity](../runtime/docs/images/rhythmer/103-chordgen-001.png)

![Chord GEN page 3: energy, Block or Arp or Strum, and gate](../runtime/docs/images/rhythmer/103-chordgen-002.png)

![Chord GEN page 4: voicing, register, arp subdivision or strum spacing](../runtime/docs/images/rhythmer/103-chordgen-003.png)

![Chord GEN page 5: follow project key and scale or select a local override](../runtime/docs/images/rhythmer/103-chordgen-004.png)

CHORDS means harmonic changes across the whole phrase: 4 chords over 4 bars gives one chord per bar; 4 chords over 8 bars gives two bars per chord. CLIP controls repeated hits within each chord rather than adding more chord changes. Start with CLIP 0% to compare Block, Arp and Strum clearly.

CHORD COLOR selects triads, sevenths, ninths or advanced extensions. Jazz/neo-soul profiles use genre-aware progressions and voice leading. Borrowed/chromatic progressions and advanced dominants can intentionally contain non-scale notes. AUTO voicing may omit a root or fifth; choose CLOSE if you want a more explicit chord stack.

PLAY RATE sets arp quarter/eighth/sixteenth/thirty-second notes, or strum TIGHT/NATURAL/LOOSE/WIDE spacing. It is inactive for BLOCK. ENERGY controls accents/dynamics; GATE controls note duration. Mono engines play successive chord tones instead of a simultaneous block/strum.

Acid Engine, Break and Rhythmer Kit use their dedicated generators. Chord generation does not change project BPM, swing, time signature, key or scale. New SOUND + MIDI Song generation keeps its existing global tempo/key/scale behavior; GEN SETUP LENGTH chooses AUTO or a target-pattern length of 1–16 bars. For Rhythmer Kit, select GENERATE Tn and choose the desired genre. If that genre has no drum vocabulary (for example Neo Classic), no drum part is shown and the existing rhythm stays intact.

### Turn four clips into a song

![Pad 2 selects tracks 2 through 5](../runtime/docs/images/rhythmer/103-arrange-000.png)

![Read which tracks play in each section](../runtime/docs/images/rhythmer/103-arrange-004.png)

![The resulting song with section markers](../runtime/docs/images/rhythmer/103-song-021.png)

**GEN 4 TRACKS** can create sounds and notes. **ARRANGE SONG** uses four existing, consecutive tracks. For a new arrangement, stop playback and recording, select a non-empty MIDI clip on each track and unfreeze the tracks if needed. Audio clips cannot be used here.

1. Stop playback and recording. **SEQ → B1 CLIPS → SHIFT + B3 → ARRANGE SONG**. Turn the encoder to select each menu item and push to open it.
   Shortcut — **SONG → hold encoder → HERE → ARRANGE**.
   Tap pad 1–13 to set the first track. Pad 2 selects tracks 2–5. The four pads light together if pad lights are on. B2 steps through the standard four-track groups.
2. Choose 16, 40 or 64 bars under **LENGTH**. Choose **CLASSIC**, **JUNGLE** or **TECHNO** under **PARTS** to change which tracks play in each section. Check the section cards. For a separate Break track, choose **BREAK TRACK**, select the saved **BREAK CLIP** and push on a section to toggle **+B**. Drop and Variation start enabled. Leave BREAK TRACK off to follow the original example. The table below uses the First Groove example. Choose **B1 BACK** to leave the song untouched.
3. Press **B3 APPEND** once. The project needs room for seven unused scenes, markers and song clips. Check the start and end bars in the header. The default adds 40 bars after the existing song. To repeat the same arrangement, confirm APPEND within four seconds of the prompt. Check SONG before saving. Use **SHIFT + −** immediately to undo the whole append.

![Optional example. T1–4 with T6 clip A2 added to Drop.](../runtime/docs/images/rhythmer/103-arrange-detail-000.png)

| Section | Bars added | Tracks in the lesson |
| --- | --- | --- |
| Intro | 4 | 4 |
| Groove | 8 | 2, 3, 4 |
| Build | 4 | 2, 3, 5 |
| Drop | 8 | 2, 3, 4, 5 |
| Breakdown | 4 | 4, 5 |
| Variation | 8 | 2, 4, 5 |
| Outro | 4 | 2 |

**Refine the arrangement.** The 40 bars show one way to combine four clips. Once the structure feels right, try a short drum fill at the end of the Build or leave one beat of silence before the Drop. In the Breakdown, slowly open the pad filter. Vary the hi-hats in the second half of the Variation, then shape the ending. These are edits to try after the example.

## 11. Use Acid GEN

![Acid GEN: Density, Accent and Slide](../runtime/docs/images/rhythmer/103-acidgen-000.png)

1. Load **Acid Engine** on the selected track and choose a preset, for example **SQUELCH** or **Acid Squelch**.
2. Open **SEQ → B1 CLIPS → SHIFT + B3 GEN → ACID GEN**.
3. On **SETTINGS 1 OF 2**, K1 DENSITY changes note density, K2 ACCENT the accented-note amount, K3 SLIDE the slide amount.
4. Press **B2 SETTINGS** for **2 OF 2**: OCTAVES, BASE OCTAVE and AUTO MUTATE. Keep AUTO MUTATE off for the first test.
5. Select **GENERATE ACID**, then push / **B3 APPLY**. Press PLAY to hear it.
6. Use **MUTATE ACID** to vary the current line. Back returns to GEN; another Back returns to CLIPS.

The project key/scale is used. Seed is managed internally; there is no SEED knob or REPLAY SEED item. AUTO MUTATE changes the line at the chosen bar interval during supported clip playback; it is disabled during recording and song playback. Turn it off when you want a repeatable recorded part.

## 12. Load a Break and return to its controls

![GEN on a track with a loaded break](../runtime/docs/images/rhythmer/103-breakgen-000.png)

Use a loop that you own or can use. Know its actual length in bars; this guide starts with **2 bars**.

1. Select an unused track → **Plugin → Break Engine**.
2. In the browser, check **LOAD A** and set **K1 LOAD BARS = 2** for the two-bar loop. Select its WAV and push.
3. Wait for preparation. The **BREAK GEN** menu stays open. A previously empty clip receives a straight clip; an occupied clip is preserved.
4. Press PLAY. If the bar count is correct, the loop should follow project tempo. If it runs at half/double the intended speed, check the source bar count before generating more clips.
5. Choose **BRK PERF** for performance pages. To reopen the generator later: select the Break track → **SEQ → B1 CLIPS → SHIFT + B3 GEN → BREAK GEN**.

Selecting Break Engine is not the same as loading its source audio: the change is committed after successful file loading. **B1 CANCEL / SHIFT + push while loading** cancels assignment. A later completed decode must not replace another selected track.

For a new rhythm, select **Straight / Genre / Random / Mutate / Tail Fill** in BREAK GEN and apply it. These change notes/chop order in the clip. They do not by themselves enable LOOP variation or a STRETCH performance command.

### BRK PERF: what each page does

![BRK PERF 1: hold and release performance commands](../runtime/docs/images/rhythmer/103-perf-000.png)

![BRK PERF 2: play sixteen chops](../runtime/docs/images/rhythmer/103-perf-001.png)

![BRK PERF 3: source A, source B and Return](../runtime/docs/images/rhythmer/103-perf-002.png)

![BRK PERF 4: LOOP variations](../runtime/docs/images/rhythmer/103-perf-003.png)

![BRK PERF 5: Grain controls while STRETCH is active](../runtime/docs/images/rhythmer/103-perf-004.png)

![BRK PERF 6: track mix](../runtime/docs/images/rhythmer/103-perf-005.png)

Turn the encoder to move through the six numbered pages. The caption shows your position. Hold a performance pad while changing pages to keep its effect active; releasing the pad ends it. Performance-pad velocity does not lower the break’s level. Use TRACK MIX or MIXER to set its level.

| Page | Action to try | What must be true / expected result |
| --- | --- | --- |
| 1 ROLLS / HOLD PADS | Hold a repeat pad while the clip plays; release it | Hear the held command; releasing ends it. Pad 3 is STRETCH. |
| 2 CHOPS | Hit pads 1–16 | Play the loop's sixteen slices. B2 LOAD A browses source A. |
| 3 SOURCE A / B | B2 LOAD B, then choose B; pad 1 selects A, pad 2 selects B | B must be loaded first. Pad 3 / RETURN restores straight playback. |
| 4 LOOP VARIATIONS | Set SOURCE's PLAY MODE to LOOP; set PATTERN HOLD off; raise Variation or Drift | These variations act in LOOP playback. They do not vary ordinary CHOP playback. |
| 5 GRAIN / STRETCH | Hold pad 3 on page 1, keep it held and turn the encoder to page 5 | Adjust grain processing while STRETCH is active. Merely turning these knobs does not start STRETCH. |
| 6 TRACK MIX | Adjust level, pan and send A | Mix the Break track; these are not source-bar or chop controls. |

**PATTERN HOLD** stops internal LOOP-pattern regeneration. It is not audio freeze, a sustained-note switch or the switch for Grain. If the status says **INACTIVE**, **WAITING** or **READY**, read its condition before expecting a change. Page 5 needs STRETCH; page 4 needs LOOP, playback and Hold off.

Load A and Load B are different actions. On source B changes, the bar structure must match the prepared loop. Replacing A with a different length asks for confirmation; Back cancels it. Use Undo/Redo to compare a completed source replacement. Keep the audio files on the card when saving the project.

### Save a live break with KEEP PERF

![Select KEEP PERF after stopping](../runtime/docs/images/rhythmer/103-return-000.png)

![Read the destination before pressing KEEP](../runtime/docs/images/rhythmer/103-keep-000.png)

![Saved to A2 in this example. Your free clip may differ.](../runtime/docs/images/rhythmer/103-kept-000.png)

1. Select the Break track. **SEQ → B1 CLIPS → SHIFT + B3 → BREAK GEN → BRK PERF**. Turn and push the encoder to open each item. Play the clip outside Song with recording off. Wait through the count-in, then play a roll or switch between loaded A and B sources.
2. In BRK PERF, press **STOP → B1 GEN → KEEP PERF** just after the phrase. Choose KEEP PERF before you restart playback.
   If you closed the menu, stay on the same track. **SEQ → B1 CLIPS → SHIFT + B3 → BREAK GEN → KEEP PERF**. Turn the encoder to select each menu item and push to open it.
   Shortcut — **SAMPLE → hold encoder → HERE → KEEP PERF**.
3. Choose **LENGTH** and push to cycle through 1, 2, 4 or 8 bars. Leave **END** at **LAST BAR LINE** to drop the unfinished tail. If you stop just after bar 4, a two-bar copy uses bars 3 and 4. For an exact cut at the stop point choose **AT STOP**. Both end modes need at least the selected length. With playback stopped and recording disarmed, press **B2 PREVIEW** to play the copy and **B2 REVERT** to stop preview. Check the destination bank and pad. Press **B3 KEEP**. The source clip stays selected. The copy includes Motion for the chosen range. At a shared A/B switch point, the live switch wins. If the clip has its own tempo or meter with per-pattern timing enabled, KEEP needs a free column across tracks to copy that timing. On CLIPS select the displayed destination to hear the copy, then save the project.
4. If there are too few full bars, shorten LENGTH or play longer. Play an effect inside the selected range. A roll played entirely after the last bar line is trimmed away. If the destination changed, check it before confirming. If there is no free clip, save your work and make room first.

The copy holds repeating slice notes and performance commands including the starting A/B side. It still needs the source samples. It is not a rendered WAV. A pending take is temporary.

## 13. Mix and identify the filter/effect you are changing

![MIXER overview: select a track; the fader sets its level and K1–K3 control sends A–C](../runtime/docs/images/rhythmer/103-mix-034.png)

![FULL SENDS, second row: tap + for PAN / OUTPUT / SEND D](../runtime/docs/images/rhythmer/103-mixerrow.png)

![Hold +: selected-channel card, with K1–K3 on SEND A / B / C](../runtime/docs/images/rhythmer/103-mixercard.png)

### Track levels and sends A–D

1. Press **PAD FX + KNOB FX** together to open **MIXER**. Turn the encoder or press the track's pad to select it. Use the **fader** for that channel's level. Hold **+** to open the selected-channel card; release it to keep that view. Hold **−** to return to all strips. Short + / − taps change parameter rows; they do not switch these views.
2. In BASIC, **B1 SENDS** offers **ENABLE FULL** for the advanced mixer. **B1 CANCEL** keeps BASIC; **B3 ENABLE FULL** changes the existing FEATURES setting without changing sounds or clips.
3. In FULL, press **B1** until **SENDS** is selected. **K1 / K2 / K3** adjust this channel's sends **A / B / C** directly. Press **+** for the second row: **PAN / OUT / SEND D**; K3 adjusts D. Press **−** for A / B / C again. SHIFT temporarily shows the other row.
4. Press **PAD BANK** to show the other mixer channels. Select the labelled bus A–D and use the **fader** for its shared return level. Press PAD BANK again for the tracks.
5. **B1** switches SENDS and FX. **B2 EQ** and **B3 COMP** select the other mixer blocks in FULL. Turn NOTE REPEAT off to use those page buttons when its rate overlay is active.

![BASIC: confirm FULL mode before opening SENDS](../runtime/docs/images/rhythmer/103-sends-enable-full.png)

![BASIC channel card: K1 is SEND A; SHIFT + K1 is PAN](../runtime/docs/images/rhythmer/103-mixerbasic.png)

![PAD BANK selects the bus row; use the selected bus’s fader for its return level](../runtime/docs/images/rhythmer/103-mixerbus.png)

![B2 EQ: press again for the next band group; K1–K3 edit the visible bands](../runtime/docs/images/rhythmer/103-mixereq.png)

![B3 COMP: K1–K3 edit the visible compressor controls; a short + tap selects its second row](../runtime/docs/images/rhythmer/103-mixercomp.png)

**SHIFT + encoder push** cancels the confirmation. In the Mixer itself, that gesture names a selected used track; press **SAMPLE** to return to its sound. **MENU → HERE → TRACK SETUP** opens instrument/type changes. Its BACK/SELECT buttons retain their own jobs while Note Repeat continues running.

| Control | Scope | Where |
| --- | --- | --- |
| Main engine CUTOFF / RESONANCE | The loaded instrument; whole kit for Rhythmer Kit | Plug-in PRESETS; linked to the corresponding EDIT controls |
| Pxx controls | One Rhythmer Kit pad | Sound EDIT after selecting the pad |
| Native sample FILTER | One sample pad | Sample track B3 FILTER |
| Native sample kit filter | All pads of that native sample kit | SOUND, or B3 FILTER with SHIFT in FULL |
| DJ FILTER / ECHO / SPACE | Separate OS performance processing on the track | Plug-in B2 PERFORM |
| SEND A–D | Sends to shared buses | MIXER → B1 SENDS; BASIC offers FULL first. B1 also switches to FX |
| Engine FX / track inserts / bus FX | Different processing stages | Engine EDIT or the appropriate FX chain |

**ECHO is not simply SEND A and SPACE is not simply SEND B.** If effects sound excessive, reduce PERFORM ECHO/SPACE and track sends, then check the engine's own FX and inserts. Turning an effect input down does not erase an existing tail; double STOP cuts current audio.

MIXER uses the **fader** for level. In FULL SENDS, K1–K3 are A/B/C; the second row is PAN/OUT/D. The default black-and-white screen keeps colour names/metadata for kits without requiring colour to identify the selected track or pad.

### Recall a mix with MIX SNAPSHOTS

![Check for an empty slot before storing](../runtime/docs/images/rhythmer/103-mix-empty-000.png)

![The first slot is lit](../runtime/docs/images/rhythmer/103-mix-one-000.png)

![One bar at full amount with a linear curve](../runtime/docs/images/rhythmer/103-timed-000.png)

1. Finish recording. **SEQ → B1 CLIPS → SHIFT + B3 → MIX SNAPSHOTS**. Turn the encoder to select each menu item and push to open it.
   Shortcut — **PAD FX + KNOB FX together → hold encoder → HERE → MIX SNAPSHOTS**.
   **SHIFT + pad 1** stores the current mix in slot 1. Bright marks show saved slots in groups of four.
2. Leave with **B3 DONE**. Change one channel level in MIXER. Return and store slot 2. To replace a filled slot, repeat **SHIFT + the same pad** within four seconds. To clear a slot repeat **ERASE + that pad** within four seconds.
3. Press PLAY. Set **K1 TIME** to NOW, one beat, one bar, two bars or four bars. **K2 CURVE** shapes the transition. Use LINEAR for a steady fade. **K3 AMOUNT** sets how far the mix travels toward the saved values. With SCOPE set to MUTES, the amount stays at 100% and K3 is inactive. Tap pad 1 without SHIFT. With transport stopped the change is immediate.
4. At **100%**, track mutes, Rhythmer Kit pad mutes and matching internal effect bypass states switch at the end. For ALL, use a smaller amount to keep those switches as they are. Clearing or replacing the destination slot during a timed transition stops the fade at the current mix. Save a return slot before experimenting. Recall changes the live mix directly.

**Move between two mixes by hand**

![Fader halfway between slots 1 and 2](../runtime/docs/images/rhythmer/103-fader-000.png)

1. Store two mixes on different pads first. From MIXER you can also hold the encoder and choose **HERE → MIX SNAPSHOTS**.
2. Set **K1 TIME → FADER**. Tap the first saved pad for A, then a different saved pad for B. Selecting them leaves the current sound alone.
3. Lower the physical fader to the bottom to recall A. Raise it toward B, stop anywhere, or move it back. **K2 CURVE** shapes the response. In this mode the fader replaces K3 AMOUNT. Mutes and matching internal FX switches change only at the endpoints.
4. Choose **SCOPE** for all controls, level and pan, mutes, sends or sampler filter. Lower the fader again after changing scope. **DONE** keeps the current mix and releases the fader. Store a new slot to keep an intermediate mix. Save the project to retain your slots.

During timed transitions, STOP holds the current mix. Newly saved kit mutes cover banks A–D. Older slots only recall A. The slots hold levels, pan, sends A–D and sampler filter/resonance for matching live tracks. They do not switch presets, rewrite clips or capture every plug-in knob. Save the project to keep the slots. After reopening, return here and tap a filled pad.

## 14. Save, reopen and recover

**SAVE keeps your project. Autosave keeps a separate recovery copy.** Autosave never overwrites your manually saved project and never creates numbered projects in your normal project folder.

### First SAVE: choose a folder and name

![Choose the destination](../runtime/docs/images/rhythmer/103-folder-000.png)

![Name the project](../runtime/docs/images/rhythmer/103-name-000.png)

![Wait for SAVED before leaving](../runtime/docs/images/rhythmer/103-saved-000.png)

1. Stop playback and finish recording or printing.
2. Press **SHIFT + Pad 16**, release SHIFT, then press **B1 SAVE AS**. A folder browser opens.
3. Turn the encoder to choose a folder; push to enter it. **SHIFT + encoder push** goes up a folder. The header shows the current location.
4. Press **B3 USE FOLDER** to choose the displayed folder. **B2 NEW FOLDER** creates a folder there; enter that folder if you want to use it.
5. Enter the project name and press **B3 SAVE**. If that name already exists, **REPLACE** asks before overwriting it.
6. Wait for **SAVED**. A failed write leaves your previous project path and unsaved changes intact.

On a project with its own saved file, **B1 SAVE updates that same file** without asking for a folder each time. To choose a different folder or make a separate project, hold SHIFT and press **B1 SAVE AS** on the Project page. SAVE AS gives the new project its own recovery identity.

Save destinations are writable SD folders. INTERNAL, stock MPC project folders, system folders and Rhythmer's recovery/cache folders are not manual-save destinations. Selecting one does not silently save somewhere else. Back from the name sheet returns to folder selection; **B1 CANCEL** in the folder browser cancels the save.

### Name and return to a project

In the Name screen, pad 8 turns T9 off for repeated taps through the letters. A project saved from SEQ or SAMPLE returns to that workspace and selected track. Older saves may open on SAMPLE. Check the header before playing pads.

### OPEN and NEW

Project → **B2 OPEN** → choose the project → push → LOAD. If the current project has changes, choose **SAVE**, **DISCARD** or **CANCEL**. SAVE must finish successfully before switching. DISCARD leaves the manually saved file unchanged; CANCEL keeps the current project open. NEW uses the same protection before offering a normal or empty new project.

### Find, star and reopen a session

![The original and the performance copy](../runtime/docs/images/rhythmer/103-list-000.png)

![Search within OPEN](../runtime/docs/images/rhythmer/103-projectfind.png)

In **OPEN**, hold **SHIFT + B2 FIND** to search by name. Highlight a project and press **SHIFT + B3 STAR** to mark it. At the card or Projects root open **STARRED** or **RECENT**. Removing a list entry leaves the project file in place. Use the file's actions outside these lists for file operations. Press Back to return to the project tiles.

### One recovery copy per project

![Hold SHIFT on the project tiles](../runtime/docs/images/rhythmer/103-shift-000.png)

![Select the recovery by name and tempo](../runtime/docs/images/rhythmer/103-07-recovery.png)

![Review the recovery prompt](../runtime/docs/images/rhythmer/103-08-recover.png)

On the Project tiles, **SHIFT + B2 AUTOSAVE** turns periodic checkpoints on or off. In the OPEN list the same combination means FIND. Keep a manual SAVE even when autosave is enabled.

With Autosave on, after a pause in control input, while playback, recording, printing and loading are stopped, changed work is checkpointed under **Rhythmer/Autosave**. The same project updates the same recovery entry. Names do not determine identity, so two projects called Session can have separate recovery entries. A never-saved session also has one recovery entry; its first manual SAVE keeps that identity.

**UNSAVED** means changes have not been kept by your own SAVE. **RECOVERY SAVED** only confirms a recovery checkpoint. These are different states.

On startup, an available last-work checkpoint offers **RECOVER** or **LATER**. To find it later: open the Project home tiles (**SAVE / OPEN / NEW**), then hold SHIFT and press **B3 RECOVERY**. Select the project recovery entry and LOAD. A recovered copy is unsaved; use SAVE, select a folder and name, and confirm any replacement before keeping it. Recovering does not overwrite your manual file. Discarded work is not automatically offered at the next startup, but its existing recovery entry remains available in RECOVERY.

Recovery writing uses a temporary manifest and bounded staging for its loop/take/print data. Wait for work to finish before removing the card. Recovery is not a replacement for a separate SD backup.

| Save | Contains | Does not replace |
| --- | --- | --- |
| Project | Tracks, clips, mix, supported modulation and instrument state | Backup of source audio / SD card |
| User Sound | The edited instrument sound | Project notes/arrangement |
| User Kit | Kit-wide and pad sound settings | Source sample backup or the project |

Back up **Rhythmer**, every manually chosen project folder, **Samples** and other original sample folders. Source samples remain referenced; saving a project does not collect every external sample into its destination. Existing numbered projects are left untouched.

## 15. Sampling, USB and network connections

Choose the task first. If your computer needs the USB connection, leave USB HOST off.

| Goal | Entry and first action |
| --- | --- |
| Record input audio | In Full, choose Audio on an empty track, configure INPUT, then SEQ RECORD + PLAY for a pattern-length take |
| Auto-sample a plug-in or external MIDI instrument | On that Plugin/MIDI track outside Song, SHIFT + Pad 11 opens AUTO SAMPLE; allow its check to finish, set the key/note/sound rows with B2, then B3 SAMPLE |
| Separate a sample into stems | Native kit TRIM → SHIFT + B3 STEMS, or hold encoder → HERE → STEMS; use a source pad with four empty pads after it; completion places the parts as one undoable operation |
| Freeze a track | In Full, hold encoder → HERE → FREEZE; inspect the print options before starting. Deep freeze unloads the plug-in until thawed |
| Export MPC 3 | Song → B1 EXPORT → MPC 3. Export omits effects/sends/song tempo changes and non-WAV source samples; check it in MPC software |
| Use the USB web page | Connect USB-C networking and open rhythmer.local; its Files/guide/update pages are separate from audio plug-in editing |
| Mirror the screen over USB | Settings → SCREEN; enable screen mirror and on 1.3.0.12 choose MPC Sample as the camera. On 1.4 open http://rhythmer.local/mirror over the network |

MIDI clock display is stabilised, but the clock-following algorithm is unchanged. For the first tutorial, disconnect external MIDI clock so you can set tempo locally.

### Split a loop or control the Looper

![Effects on a looper track](../runtime/docs/images/rhythmer/103-looperfx.png)

On the STEMS page use **K1 MAKE** to choose four stems, vocals with an instrumental, just one of those two, or drums and the rest. Check free space first. In MIDI settings assign different CC numbers to Remote loop record, Remote loop play, Remote loop undo and Remote next loop. Test with playback stopped before using a foot pedal on stage.

### Screen mirroring and browser access

![SCREEN settings for mirroring](../runtime/docs/images/rhythmer/103-settingsmirror.png)

![Use the address shown on your device](../runtime/docs/images/rhythmer/103-settingsmirrornetwork.png)

For a direct USB connection to your computer use device mode. Share your computer's internet for downloads. For a USB Ethernet adapter or an iPhone Personal Hotspot, enable **USB HOST** and use a powered hub. On iPhone accept Trust if asked. Switch back to device mode for the computer's USB audio, MIDI or camera connection.

Open **Settings → SYSTEM → NETWORK**. On the same network go to **http://rhythmer.local** or use the address shown. Enter the device PIN. **B3 NEW PIN** signs existing browser sessions out. On firmware 1.3.0.12 turn on **SYSTEM → FILE SHARING** when needed and turn it off when done. If the mirror reads IN USE, close the application using the camera before changing its settings.

## 16. When the result is not what you expected

| Symptom | Check first | Next action |
| --- | --- | --- |
| Pads change clips, not sounds | Screen says CLIPS / SCENES, or SEQ is held | Release SEQ; press SAMPLE |
| No plug-ins listed | Installation and card folder | Use the full SD ZIP; plug-ins belong in Rhythmer/Plugins |
| Loaded a different track, but an old browser was visible | Header's selected track | Select the track again and press SAMPLE; instrument-owned browsers should follow the new track |
| Expected sound controls but see SLOT / SAVE / STATUS | Save tools are open | SHIFT + encoder push to return to sound EDIT |
| Kit knob changes the wrong sound | Selected P number | Hit the intended pad; check its Pxx label before turning the knob |
| Sound is quiet or silent | Track/pad level, main filter, mute and outputs | Try a known factory preset; open cutoff; check native/engine effects and MIDI input/port |
| Sound continues after STOP | Sustained notes/effect tails | Double STOP within 400 ms |
| Mixer soft keys show repeat rates | NOTE REPEAT / ARP | Turn that feature off. Hold encoder → HERE → TRACK SETUP changes track type. |
| Break is half/double speed | LOAD BARS | Reload using the source's actual bar count |
| LOOP variation or Grain does nothing | CHOP vs LOOP; Hold; STRETCH status | Use the conditions in the six-page table above |
| Save says error or a User preset is missing | Card space/write access; STATUS | Fix storage and save again. Do not assume the preset exists until READY |

## Credits

RHYTHMER OS is developed by jazzy rhythmer and built on Melodee by Kerem Kiliç (Ellic Studio), sample-base and the credited engine projects. Original licences and notices accompany the installation. This is an early beta. 
