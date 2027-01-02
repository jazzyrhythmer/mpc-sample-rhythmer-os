# MIDI and sync

Previous: [Mixer and effects](mixer-and-effects.md) · [Contents](../GUIDE.md) · Next: [Projects and files](projects-and-files.md)

Press **SHIFT** + **Pad 8**, then open **MIDI**. Turn the encoder to a row.
**K1** sets it: its card (**VALUE**) shows the row's value. **−** / **+** step
it one value at a time. **MIDI panic** is done with **Push**. **Push** on a Remote CC row learns it: move a control on
the controller, and the row takes its CC and **Remote channel** its channel. **B1** goes back. The header lights **IN** and **OUT**
as MIDI passes.

![MIDI Config](../images/screens/midiconfig.png)

| Row | Setting |
| --- | --- |
| MIDI port | External (the MIDI jacks) or USB |
| MIDI in channel | All or 1–16. Notes on this channel play the selected track. |
| MIDI out channel | The channel for pads and clips |
| Track channel | Off or 1–16: the selected track's own channel. It plays that track whichever track is selected, and the track's notes go out on it. |
| Track MIDI in | Where the track's own channel is heard: Any, External or USB |
| Pad MIDI in | On or off: whether notes and pressure in play the tracks |
| Scale on white keys | On or off. On a Scale or Chords track, the white keys play the scale with the root on C4, and the black keys play nothing. See [Play the scale on the white keys](#play-the-scale-on-the-white-keys). |
| Pad MIDI out | Never, Always or Empty (only pads and tracks with no sound of their own send notes) |
| MIDI sync in / out | Off, MIDI Clock or MTC |
| MIDI thru | On or off |
| Receive program change | Off, Scene or Plug-in. Scene: a program change launches that scene, as a pad on Scenes does. Plug-in: it loads that preset into the plug-in of the track it plays. See [Example 5](#example-5-change-plug-in-presets-from-a-controller). |
| Send program change | On or off. On: when you pick a preset on a plug-in track, it goes out as a program change. See [Send program changes](#send-program-changes). |
| Remote channel | Off or 1–16: the channel of the Remote CCs |
| Remote track CC | Selects a track. Value 0 is track 1. Default CC 102. |
| Remote clip CC | Launches a clip on the selected track. Value 0 is A1. Default CC 103. |
| Remote scene CC | Launches a scene. Value 0 is the first scene. Default CC 104. |
| Remote play CC | Off or a CC: a press plays, and stops while playing. See [Example 7](#example-7-start-and-stop-with-a-foot-pedal). |
| Remote record CC | Off or a CC: a press does what **SEQ RECORD** does |
| Remote loop record CC | Off or a CC: a press records, closes, overdubs or plays the loop in hand, as its top pad on **LOOPER** does. With the Looper off, the first press turns it on. See [Example 8](#example-8-work-the-looper-with-foot-pedals). |
| Remote loop play CC | Off or a CC: a press plays or stops the loop in hand at the next boundary |
| Remote loop undo CC | Off or a CC: a press undoes the last overdub, and the next press brings it back |
| Remote next loop CC | Off or a CC: a press takes the next loop in hand, L1 to L4 and round again |
| Remote preset CC | Off or a CC: a knob that steps the selected track's presets. See [Example 6](#example-6-step-presets-with-a-knob). |
| Remote preset knob | How that knob sends: Absolute, Binary offset, 2's complement, Signed bit or Signed bit 2 |
| Learn K1 / K2 / K3 CC | Learns absolute controller knobs that follow the current sound/effect's on-page K1–K3 |
| Learn Shift+K1 / K2 / K3 CC | The same for the shifted row (a page without a separate shifted control may use the ordinary card) |
| Learn track level / pan CC | Two independent knobs for the selected track's level and pan on sound and mixer pages |
| Learn parameter CC | Named parameters that follow a selected track with the matching engine/effect/plugin |
| Learn global CC | Lock a named parameter to a particular track, track FX slot, master or bus FX slot, or supported mixer/compressor control, independently of the visible track |
| Learn FX bypass CC | Lock a momentary CC pad to the on/off state of a particular track, bus or master effect slot |
| Forget parameter CC | Remove the fixed or global mapping from the controller CC you move (16 shared named mappings) |
| Clear all MIDI Learn | Push, then CLEAR to remove all learned contextual, named, global knobs and FX pads; Remote CC, clock and channel settings are unchanged. CANCEL preserves mappings. |
| CV/sync out | On or off: clock pulses on the sync output. **CV/sync base** (1–8) and **CV/sync division** (1–24) set how many a quarter note. |
| MIDI panic | Push: ends every note on every channel and port |

The takeover rows are in Settings, **KNOBS**, and **Reset factory
settings** in Settings, **SYSTEM**.

- **MIDI in**: notes, pressure, CC 1 (mod wheel), the pitch wheel, the
  sustain pedal and other CCs, and All Notes Off, on every page and every
  kind of track. A kit plays note 36 as pad A01. Notes record with **SEQ RECORD**.
  - The pitch wheel bends plug-in tracks and kits (2 semitones each way on a
    kit). The mod wheel and the pitch wheel record as Motion lanes on the
    selected track, and so does pressure on a plug-in or MIDI track.
  - The sustain pedal (CC 64) holds a kit's notes. Plug-in tracks get every
    CC as it comes. MIDI tracks send CCs and program changes out on their own
    port and channel. With **Receive program change** on **Scene**, the
    program changes that launch scenes are not sent on.
  - Each track can take its own controller. Select the track (**PAD BANK**
    + pad), set **Track channel**, then **Track MIDI in**. The selected
    track, sync, Thru and program changes for scenes listen on **MIDI
    port**; a track's own channel uses its Track MIDI in. Seq Record records every track that a channel
    plays, at once.
  - Remote CCs are heard from any port and are not passed on to the tracks.
    A value past the last track, clip or scene does nothing.
  - On **Step Edit** and **Roll**, keys write notes as the pads do (on Roll
    with **SEQ RECORD** armed). Step Edit
    writes at the caret and moves on when every key is let go. With a step
    held on Step Edit's pads, the keys played go into that step.
- **MIDI clock in**: Start, Continue, Stop, Song Position and tempo. The
  header shows **EXT CLOCK**. Continue plays on from the Song Position,
  counted at the selected track's speed (see
  [Track speed](tracks.md#track-speed)), as **SHIFT** + **PLAY**
  counts it. While the clock comes in, it sets the tempo: turning the
  tempo or tapping **TAP TEMPO** shows a lock and **MIDI SYNC**. Set
  **MIDI sync in** to **Off** to set the tempo on the MPC.
- **MTC in** (24, 25, 29.97 drop-frame and 30 fps): Rhythmer follows the
  timecode: the song on Song, else the clips. The header shows **EXT
  MTC**. A cue while stopped moves the playhead there, counted the same way.
- **MIDI out**: pads, clips, the arpeggiator, MIDI clock (with Start,
  Continue, Stop and Song Position), MTC and the CV clock. What you play
  (pads, keys, MIDI in, the fader, knobs) goes out at once. Clips, the
  arpeggiator and the clocks go out as their sound is heard, so outside
  gear plays in time with Rhythmer's own tracks.
  - A track with [MIDI FX](instrument-and-midi-tracks.md#midi-fx) sends the
    result of its chain. Notes you play on it go out up to 3 ms later.

## Learning external knobs (absolute CC)

Use an external knob to change the visible control, follow the selected track or keep one part of the mix under your hand while playing another track. A pad can switch one effect on and off.

### Start here · assign a knob to K1

1. Connect the controller. A USB controller plugged directly into the MPC needs USB host mode. Set a knob to **Absolute CC**, channel 1, CC 71, range 0–127. The numbers below are examples. Use unused channel and CC pairs.
2. Select a track. Press **SHIFT + Pad 8**. Turn the encoder to **MIDI** on the bottom row and push it. On **MIDI CONFIG**, set **MIDI port** to **External** for the MIDI jack or **USB** for USB and look for **IN** as you move a control. The Remote channel can stay off.
3. Turn the encoder down past the Remote and CV/sync rows to **Learn K1 CC**. Push once. While **Learning** is visible, move the external knob within **10 seconds**. Look for **Ch 1 CC 71**.
4. Stop moving the knob for a second. Press **B1 BACK** to return to Settings, then **B1 BACK** again to return to the previous page. Turn the external knob slowly. Learning itself leaves the value alone. The next movement can jump to the knob position.
5. On a Filter effect, K1 changes **CUTOFF**. Select another sound control row and the same knob follows its first supported sound control. It cannot choose a file or change a menu selection.

![Choose MIDI on the bottom row of Settings](../images/screens/midilearn-door.png)

![K1 assigned to channel 1, CC 71](../images/screens/midilearn-cards.png)

### Control a row or a track

**Learn K1 CC**, **Learn K2 CC** and **Learn K3 CC** follow the visible sound controls. **Learn Shift+K1 CC**, **Learn Shift+K2 CC** and **Learn Shift+K3 CC** address the second set directly, without holding SHIFT. A card with no supported sound control does nothing. Try CC 72 on K2 to change **RESO** next to cutoff.

**Learn track level CC** and **Learn track pan CC** follow the selected track on supported sound and mixer pages. For example, assign two faders to CC 75 and CC 76. Select track 1 to mix the drums, then track 2 to mix the bass. These are track controls, not individual kit pads.

### Follow the selected track or stay on track 1

1. Select track 1 and press **SHIFT + KNOB FX**. Turn the encoder to **Filter**. If needed, push on **+**, choose the effect family and load Filter. Turn the MPC's own **K1 CUTOFF** slightly. This tells Learn exactly which parameter to use.
2. Open **SHIFT + Pad 8 → MIDI**. Choose one of the two rows below, push the encoder and move an unused knob. Leave the knob still for a second and go back twice.
3. For **Learn parameter CC**, try CC 70. Turn the knob on Patterns. The cutoff still moves. Select track 2. If it has Filter in the same slot, its cutoff now moves. If the slot contains Room instead, Room stays unchanged.
4. For **Learn global CC**, first return to track 1 and turn its cutoff again. Repeat the learning steps with CC 74. Now select track 2 and turn CC 74. Return to track 1 to check its cutoff. The control addressed track 1 while you stayed on track 2.

![Turn K1 on the MPC to identify Filter cutoff](../images/screens/midilearn-filter.png)

![Move the controller while the global row says Learning](../images/screens/midilearn-global.png)

Global also supports track level, pan and sends, bus returns, the master compressor and compatible track, bus or master effects. Try turning a send on the MPC before learning. Track changes can write automation when recording. Bus and master changes do not write to the selected track's Motion lane.

### Switch an effect with a pad

1. Set an external pad to **Momentary CC**, for example channel 10, CC 80. Send **127 on press** and **0 on release**. A note pad plays notes. A toggle pad may need two presses.
2. On the chosen track, bus or master effect, turn one physical effect knob. Tapping that effect's **MUTE** also selects it but changes its bypass state.
3. Open **SHIFT + Pad 8 → MIDI → Learn FX bypass CC**. Push the encoder and press the external pad once. Release it and wait a second. Back out to the effect.
4. Press once to bypass an active effect. Release leaves it bypassed. Press again to hear the effect. You can select another track without redirecting the pad.

![Two assignments share the named mapping list. The number is a count, not a CC number](../images/screens/midilearn-bypass.png)

### Cancel, remove or troubleshoot

- **Cancel** with another push, a turn to a different row or **B1 BACK**. The prompt also expires after 10 seconds.
- **Remove** a K, shifted K, track level or pan assignment with **Minus** on its row. For a parameter, global or bypass assignment, push on **Forget parameter CC** and move the assigned knob or press its pad.
- **Storage** uses device settings across projects and restarts. The eight row assignments are separate from 16 shared parameter, global and bypass slots. On the parameter Learn rows, **2 / PUSH** means two shared slots are in use. A global target uses an address such as track 1, slot 1, Filter. Check that address when loading a different project.
- **No response** can mean that the controller is still moving from learning. Stop for at least 0.6 seconds. Check the channel and CC, even on a different MIDI port. A channel and CC pair can have only one Learn assignment. Reusing it moves the assignment. **CC used by Remote** means you need another pair. Avoid CC 0, 1, 4, 6, 32, 38, 64, 96–101 and 120–127.
- **Turn sound knob first** means you need a supported physical control. **No target / maps full** means check the target or clear a shared slot. Named plug-in mappings check the plug-in and parameter identity. For changing Sound Rack layouts use K1–K3. Pad, input, loop and submix effects and Knob FX A/B performance controls are outside global mapping.
- **Where to test** · Return to a sound, mixer or track FX page. Named controls also work on Patterns, Song and Roll. Global controls add pages such as Steps, Motion and Looper. For a frozen track, unfreeze it before testing. Close GEN, JAMS, export and other dialogs first. Browsers and Settings do not audition mappings. Mapped CCs are consumed even where a control is inactive.

#### Clear all MIDI Learn

1. Press **SHIFT + Pad 8**, open **MIDI** and scroll past **Forget parameter CC** to **Clear all MIDI Learn**.
2. Check the total before you press the encoder. It includes K1–K3, their shifted controls, track level and pan, parameter and global mappings, and FX bypass pads across all projects.
3. Press **B1 CANCEL** to keep everything or **B3 CLEAR** to remove all learned assignments. The count returns to zero. This cannot be undone. Remote CC settings, MIDI channels, sync and project files stay unchanged.

![The total includes all learned controls.](../images/screens/midilearn-clear.png)

![B1 cancels. B3 clears all MIDI Learn assignments.](../images/screens/midilearn-confirm.png)

MIDI Learn contributed by [righteousbanana](https://github.com/righteousbanana94).

## Using a MIDI controller

The examples use an Arturia MiniLab 3: 25 keys, 8 pads in two banks, a pitch
strip, a mod strip, 8 encoders, 4 faders and a sustain pedal input. Any
controller that sends notes and CCs works the same way.

What the MiniLab 3 sends as it comes. Shift and pad numbers in this section
are the MiniLab 3's own buttons, not the MPC's.

| Control | Sends |
| --- | --- |
| Keys | Notes on channel 1. To change the channel, hold the MiniLab 3's Shift and press a key: the first F is channel 1, each key up is one more, to channel 16. |
| Pads, bank A | Notes 36–43 on channel 10 |
| Pads, bank B (MiniLab 3 Shift + pad 2) | Notes 44–51 on channel 10 |
| Pitch strip | Pitch bend |
| Mod strip | CC 1 |
| Pedal input | The pedal's CC (CC 64 for a sustain pedal) |

### Connect it

The MPC's USB-C port is for a computer; a controller cannot plug into it.

- **MIDI In jack**: connect the MiniLab 3's 5-pin MIDI Out to the MPC's MIDI
  In jack with a 5-pin to 3.5 mm MIDI adapter. Power the MiniLab 3 from a USB
  power adapter. Set **MIDI port** to **External**.
- **Through a computer**: plug the MiniLab 3 and the MPC into the computer.
  Route the MiniLab 3 to the MPC's MIDI port in your DAW or MIDI app. Set
  **MIDI port** to **USB**.

### Example 1: play the selected track

1. Set **MIDI in channel** to **All**.
2. Select a track and play the keys. Bend with the pitch strip, use the mod
   strip, hold notes with the sustain pedal.
3. Press **SEQ RECORD** and **PLAY** to record. The pitch strip and the mod
   strip record as Motion lanes.

On **Step Edit**, each key writes a note at the caret. On **Roll**,
stop and press **SEQ RECORD**: a key then writes at the cursor. With
**SEQ RECORD** off, the keys only play.

#### Play the scale on the white keys

1. Hold **SAMPLE** on an instrument track to see **Keys**. Set the root
   with **K1**, the scale with **K2** and the layout to **Scale** or
   **Chords** with **K3**.
2. On **MIDI Config**, set **Scale on white keys** to **On**.
3. Play the white keys. C4 plays the root, D4 the second note of the
   scale, and so on. The black keys play nothing.

In a scale of seven notes, every C plays the root. A scale with fewer or
more notes, such as Minor pent, goes on up the white keys one note a key.
With the Chromatic scale, every key plays as it is. Kits, and tracks on
the Chromatic, Drums or Prog layout, are not changed.

### Example 2: keys on a synth track, pads on a kit

The pads send notes 36–51 on channel 10, and a kit plays note 36 as pad A01.
Bank A plays A01–A08 and bank B plays A09–A16.

1. Select the kit track. Set **Track channel** to **10**.
2. Select the synth or plug-in track. Set **Track channel** to **1**.
3. Play the pads and the keys. Both tracks play, whichever track is selected.
4. Press **SEQ RECORD** and **PLAY**. Rhythmer records both tracks in one pass.

### Example 3: two controllers on one MIDI In jack

The MPC has one MIDI In jack. To play two controllers, join them with a MIDI
merge box and connect its output to the MIDI In jack. Rhythmer tells the
controllers apart by channel, so each one needs its own channel.

This builds on Example 2: the MiniLab 3 plays a synth (keys, channel 1) and a
kit (pads, channel 10). A second keyboard plays a bass track.

1. Set the second keyboard to channel 2.
2. Select the bass track. Set **Track channel** to **2**.
3. Play both controllers. The keys, the pads and the second keyboard each
   play their own track, whichever track is selected, and **SEQ RECORD**
   records all three tracks.

**Track MIDI in** tells the MIDI In jack apart from a computer on USB-C: a
track set to **External** does not hear notes on its channel from the
computer, and a track set to **USB** does not hear the jack. The selected
track, sync, Thru and program changes for scenes listen on **MIDI port**
only.

### Example 4: change tracks, clips and scenes from the MiniLab 3

Make a User program in Arturia's MIDI Control Center and send it to the
MiniLab 3. To select it, hold the MiniLab 3's Shift and press its pad 3: each
press steps through Arturia, DAW and the User programs on the MiniLab 3's
screen. Option names can differ between versions of MIDI Control Center.

| MiniLab 3 control | Set it to send | In Rhythmer |
| --- | --- | --- |
| Fader 1 | CC 102, channel 16, range 0–15 | Selects tracks 1–16 |
| Pads 1–8, bank A | CC 103, channel 16, values 0–7 | Launches clips A1–A8 on the selected track |
| Pads 1–8, bank B | CC 104, channel 16, values 0–7 | Launches scenes 1–8 |

1. In Rhythmer, set **Remote channel** to **16**. **Remote track CC**,
   **Remote clip CC** and **Remote scene CC** are 102, 103 and 104
   already.
2. Move fader 1 to pick a track. Press a bank A pad to launch that track's
   clip, or a bank B pad to launch a scene. Both start as Settings >
   **SEQ** > **Launch** says (at once when stopped).

Use a channel for Remote that no track plays on. Remote CCs do not reach the
tracks. With **Receive program change** on, a pad set to send Program Change
launches that scene.

### Example 5: change plug-in presets from a controller

Set **Receive program change** to **Plug-in**. A program change then loads a
preset into the plug-in of the track it plays, as a note on the same channel
would: the track with that **Track channel**, else the selected track. This
works for VST3, VST2, CLAP, LV2 and MPC plug-ins, also for plug-ins that
ignore MIDI program changes.

| Message | Loads |
| --- | --- |
| Program 1 (sent as 0) | The first preset |
| Program 2–128 | The presets after it, in the order the encoder steps through them on **PRESETS** |
| Bank Select CC 32 = 1, then program 1 | Preset 129 |
| Bank Select CC 0 = 1, CC 32 = 0, then program 1 | Preset 16385 |

1. Select the plug-in track.
2. On the controller, send program 5. The screen shows **Program 5** and the
   name of the fifth preset.
3. Press **SHIFT** + **B2** (**PRESETS**) to see the preset in the list.

The bank stays set on that channel until the next Bank Select. A program past
the last preset shows **No preset** and changes nothing. The plug-in of a
frozen track keeps its preset.

Program changes that come quickly, from a held **PROG +** button or a knob
that sends one a step, do not queue up. The preset loading finishes, then the
last one sent loads. A single program change loads at once.

### Example 6: step presets with a knob

Learn a knob of the controller as **Remote preset CC**. Turning it right
loads the next preset of the selected track, turning it left the previous
one, on any page.

1. Open **MIDI** (**SHIFT** + **Pad 8**). Turn the encoder to **Remote preset CC**.
2. Press **Push**. The row shows **Learning**.
3. Turn the knob slowly to the right, then let go. The screen shows the CC,
   the channel and how the knob sends. **Remote channel** is set to the
   knob's channel. Turns that go on after that do nothing until the knob has
   rested for a moment.
4. Select a plug-in track and turn the knob. The screen shows each preset's
   name. The preset loads when the knob stops.

| Track | The knob steps |
| --- | --- |
| Plug-in | Its presets, as the encoder does on **PRESETS** |
| MIDI | **PROGRAM** 1–128, sent at once |

If the knob steps the wrong way or skips, set **Remote preset knob** to how
the controller sends:

| Remote preset knob | The controller sends | For example |
| --- | --- | --- |
| Absolute | Its position, 0–127 | A knob with ends. It stops stepping at the ends. |
| Binary offset | 65 one step right, 63 one step left | MiniLab 3 encoders in Relative1, SMK-37 knobs in DAW mode REL |
| 2's complement | 1 one step right, 127 one step left | MiniLab 3 encoders in Relative2 |
| Signed bit | 1 one step right, 65 one step left | |
| Signed bit 2 | 65 one step right, 1 one step left | |

Use an endless encoder in a relative mode: it keeps stepping in both
directions. **Push** again on the row stops learning. Learning also stops
after 10 seconds, or when you leave **MIDI**.

### Example 7: start and stop with a foot pedal

Learn a foot pedal (a footswitch on a keyboard or MIDI controller that sends
a CC) as **Remote play CC**. Each press then starts playback, and the next
press stops it, while your hands stay on the keys.

1. Open **MIDI** (**SHIFT** + **Pad 8**). Turn the encoder to **Remote play CC**.
2. Press **Push**. The row shows **Learning**.
3. Press the pedal. The screen shows the CC and the channel. **Remote
   channel** is set to the pedal's channel.
4. Press the pedal to play. Press it again to stop.

Learn a second pedal or button as **Remote record CC** the same way. A press
arms recording, records, or stops recording, as **SEQ RECORD** does.

A press is a value of 64 or more. The pedal's release (a value below 64) does
nothing. A pedal set to latch sends 127 on one press and 0 on the next, so it
acts on every other press: set it to momentary. Remote CCs do not reach the
tracks, so use a pedal other than the sustain pedal, or another channel.

### Example 8: work the Looper with foot pedals

1. Open **MIDI** (**SHIFT** + **Pad 8**). Turn the encoder to **Remote loop record CC**.
2. Press **Push**, then press the pedal. The row shows its CC.
3. Do the same for **Remote loop play CC**, **Remote loop undo CC** and
   **Remote next loop CC**, if you have more pedals. All of them must send on
   the same channel.
4. Press the record pedal. If the Looper is off, this turns it on; press
   again to record. The next presses close the loop, overdub and play.

A loop waits for **PLAY** while playback is stopped, as it does from the pads,
so start playback first, or learn **Remote play CC** too.

The pedals work on every page, on the loop last used (L1 at first). No pedal
clears a loop: hold its bottom pad on **LOOPER** for that. A CC does one job:
a row that learns it takes it from the row that had it.

### Send program changes

Set **Send program change** to **On**. When you pick a preset on a plug-in
track, Rhythmer sends it from **MIDI port** on the track's channel: its
**Track channel**, else **MIDI out channel**. A controller with a screen or a
second instrument on that channel can then follow it.

| Sent | Value |
| --- | --- |
| Bank Select MSB (CC 0) | The bank ÷ 128 |
| Bank Select LSB (CC 32) | The bank's remainder ÷ 128 |
| Program change | The preset's place in the bank, 1–128 |

The numbers are the same as for **Receive program change**: preset 1 is
bank 0, program 1, and preset 129 is bank 1 (CC 32 = 1), program 1. Turning
the encoder on **PRESETS** or the preset knob sends only the preset you stop
on. A program change that came in by MIDI is not sent back.

---

Previous: [Mixer and effects](mixer-and-effects.md) · [Contents](../GUIDE.md) · Next: [Projects and files](projects-and-files.md)
