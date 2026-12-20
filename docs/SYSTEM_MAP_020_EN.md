# System structure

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
- **Audio:** an input take recorded against a pattern.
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
