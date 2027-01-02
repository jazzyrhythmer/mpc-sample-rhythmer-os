# Projects and files

Previous: [MIDI and sync](midi-and-sync.md) · [Contents](../GUIDE.md) · Next: [Settings](settings.md)

## The Project page

Press **SHIFT** + **Pad 16**.

![Project](../images/rhythmer/020-project.png)

- **B1** (**SAVE AS**): save the project under a new name. The old file
  stays as it was.
- **B2** (**OPEN**): the list of projects.
- **B3** (**NEW**): start a new project (asks first). The question says
  whether the open project is saved first or its changes are lost.
  **B3** (**NEW**) starts it with no tracks and opens the track types on
  track 1. **B2** (**KIT**) starts it with one of the MPC's factory kits on
  track 1, so the pads play at once. **B1** cancels.

### Saving and recovery

First SAVE: choose a writable SD folder with the encoder, push to enter it, and press **B3 USE FOLDER**. Enter a name and press **B3 SAVE**. An existing name asks before REPLACE. **B2 NEW FOLDER** creates a folder in the displayed writable location. SHIFT + encoder push goes up a folder; B1 CANCEL exits saving. INTERNAL and stock/system folders are read only.

Rhythmer saves the project in the background, as the stock app does. Three
seconds after you last used a control it writes the project to its file, as
long as nothing plays, records or prints. A new project gets a file of its
own the first time: **Project 1**, **Project 2** and so on.

- The Project page shows **SAVED**, or **UNSAVED** until the next save.
- While the sequencer plays, nothing is saved. Stop, and the save follows.
- An MPC project you open is not saved in the background. Press **B1**
  (**SAVE AS**) to give it a file of its own.
- The Exit screen saves before it powers off or leaves.
- Undo and redo are not saved with the project.
- To keep an earlier state, press **B1** (**SAVE AS**) before you go on.

To save only when you choose, turn **Autosave** off in
[Settings](settings.md) (**SEQ**). Then:

- **B1** reads **SAVE** and writes the project to its file. A project
  with no file yet still gets **SAVE AS**.
- To go back to what was last saved, open the list, push the open project
  and pick **REVERT** (**TO SAVED**). Push it again to confirm.
- **NEW**, **LOAD** of another project and the Exit screen don't save.
  While the project has changes they say **DISCARDS** (**LOAD**: **CHANGES
  LOST**), and **LOAD** asks once more.

The header shows **UNSAVED** in amber while the project has changes.

A sample's chop is saved in the sample's WAV file, as the MPC saves slices:
the slices, the chop type and the cuts made by hand. The chop comes back
with the sample in any project.

![The project list](../images/screens/projectlist.png)

In the list:

- Turn the encoder to move. **K1** jumps, **K2** sorts.
- Push the encoder or press **B3** to open a folder. **B1** goes back.
  At the top of `Rhythmer/Projects`, **B1** goes up to the card's own folders,
  so a project or kit anywhere on the card can be loaded. At the card's top,
  **B1** closes the list.
- **B2** switches between the card and the MPC's internal drive
  (**INTERNAL**). The internal drive holds the stock app's projects, its
  **Autosave**, and the factory **Demos** and **Kits**. It is read only:
  its projects have Load and Load kit.
- The list opens on the open project the first time, then where you left
  it. A project not yet saved on the card opens it at the card's top. Each
  drive keeps its own folder and row.
- Push the encoder or press **B3** on a project to open its sheet. Its jobs
  are cards. The open project has Save, Save as new, Rename, Duplicate,
  Move to folder, New folder here, Open at start and Delete. Another
  project has Load and **Load kit** (no patterns) first, which loads its
  first kit onto the selected track.
- Save (or Load) is picked when the sheet opens. Turn the encoder to pick
  another card and push it. **B1** closes the sheet. Delete says **PRESS
  AGAIN**: push once more to delete.
- **ERASE** on a project opens its sheet on Delete. Press **ERASE** again
  to delete it. **SHIFT** + **ERASE** duplicates it.

![A project's sheet](../images/screens/filesheetscroll.png)

While a project loads, a Loading sheet shows its progress. The audio fades
out and back in.

## Naming

The Name sheet opens when you save or rename a project, sample, sound, bank,
marker, sequence or track.

![The Name sheet](../images/rhythmer/020-nameproject.png)

- The pads type like phone keys. Each pad shows the letter it types next.
  Pad 14 types a space, pad 15 switches to digits, pad 16 deletes.
- Turn the encoder to move the cursor. **K1** chooses a suggested name.
- **K2**, or **SHIFT** + encoder, changes the character under the cursor.
- **ERASE** deletes. **SHIFT** + **ERASE** clears the name.
- **B2** switches between capitals and lower case.
- **B3** (**SAVE**) or encoder push saves. **B1** cancels.

## MPC Sample projects

Rhythmer opens stock MPC Sample projects (`.xpj`), wherever they are on the
card. When the card has the stock app's `MPC-Sample/Projects` folder, the
project list shows it as the **MPC Sample** folder. Press **B2**
(**INTERNAL**) for the projects on the MPC's internal drive, with the
factory demos and kits.

Their sheet has Load and Load kit. Load opens a copy. The stock project is
not changed. **SAVE AS** on the Project page makes a Rhythmer project
(`.mldp`) with its own copies of the samples (see [A project's
samples](#a-projects-samples)).

- Each Drum track becomes a kit track. Each sequence becomes that numbered
  pattern, with its tempo. A sequence's name becomes its name on
  **Sequences** (a default name, such as *Sequence 01*, stays blank).
- The song becomes **Song** (see [Song](song.md)):
  - Each step becomes a clip on each track that has notes in its sequence.
    A track with no notes in that sequence gets no clip there.
  - A clip is as long as the sequence times its repeats. The steps follow
    one another from bar 1.
  - Each step has a marker with its sequence's name, or **SEQ** and its
    number.
  - When the sequences have their own tempos, the tempo lane changes the
    tempo where a step's tempo differs from the step before. With one
    global tempo, or **Ignore Tempo** on, the song has no tempo lane.
  - Rhythmer has one song. When the project has more than one song with
    steps, the first opens. The message after loading says when something
    was left out.
- MPC 3 projects open the same way. Their Keygroup tracks become keygroup
  tracks, and their Audio tracks become audio tracks (see
  [Audio tracks](audio-tracks.md)).
- Carried over: pad regions, tune, volume, pan, play type, mono, mute
  group, envelope, loop, Warp, filter, and pads with several layers.
- Not carried over: Pad FX, insert effects and sends.

## A project's samples

Each save copies the samples the project plays into a folder beside it,
`<name> Samples`, as the stock app does. The project then plays those
copies. Moving, renaming or deleting the sample packs on the card does not
change the project.

- A sample with the name of another one already in the folder is copied as
  `<name> 2`.
- A file already copied is copied again only when the file it came from has
  changed since.
- A sample no pad uses any more is taken out of the folder at the next save.
- Instruments (`.sfz`, `.xpm`, `.sf2` and the rest) are not copied. They
  name other files of their own, so the project plays them from where they
  are.
- A sample still being written (a recording or a resample) is copied at the
  next save.
- When a sample cannot be copied (the card is full), the message says how
  many. The project is then saved naming the samples where they are.

The folder goes with the project: **Rename**, **Move** and **Duplicate**
take it along, and deleting the project deletes it. A folder of that name
made on a computer is never emptied or deleted.

### Samples moved before

A project saved before it kept copies names its samples where they were.
When such a project opens and a sample is not there, Rhythmer looks for a
file of the same name on the card:

- The search runs while you work. The message says how many samples were
  found and how many were not.
- Of several files with that name, the one in a folder of the same name
  as before wins (`Packs/Drums/Kick.wav` moved to `User/Drums/Kick.wav`).
- Each found file plays on its pad at once. The next save copies it into
  the project's folder.
- A sample not found stays silent. Put it back on its pad by hand.

## A new card

To move to a new card, copy the folders from the old card to the new one
with the same names, for example `Rhythmer/Projects`, `Rhythmer/Samples` and
`Rhythmer/Plugins`. Projects and bank files then find their samples and
plug-ins at the same place on the new card.

## SD card access

Connect the MPC to a computer to copy files to and from the card, without
taking it out.

1. Connect the MPC to the computer with a USB-C cable.
2. Open the project list (**SHIFT** + **Pad 16**, **B2**) and push the
   encoder on **SD card access** at the top.
3. The card appears on the computer as a drive. Copy your files.
4. Eject the drive on the computer.
5. Press **B1** (**EJECT**). Rhythmer reads the card again.

![SD card access](../images/screens/cardaccess.png)

While the card is mounted on the computer, the pads still play the selected
track, and **PLAY**, **STOP** and **MAIN VOLUME** still work. The other
controls wait. USB audio and USB MIDI keep working. If you press **B1**
before you eject the drive, the page shows **STILL MOUNTED**. Press **B1**
again and Rhythmer asks whether to eject anyway.

## File sharing

While Rhythmer runs, a computer connected with USB-C can also open the card
as a network drive. Rhythmer keeps working and keeps the card.

1. Connect the MPC to the computer with a USB-C cable.
2. On a Mac, choose **Rhythmer** under **Network** in the Finder sidebar,
   or choose **Go** > **Connect to Server** and enter
   **smb://rhythmer.local**. On Windows, open `\\192.168.155.1` in File
   Explorer.
3. Connect as **Guest**, or enter any name with an empty password.
4. Open **SD Card**. Copy your files.
5. Eject **SD Card** on the computer when you are done.

File sharing is on until you turn it off in **SETTINGS** > **AUDIO** >
**File sharing**. While the computer has **SD Card** open, SD card access
does not start; eject it on the computer first. File sharing needs MPC
firmware 1.3.0.12; on firmware 1.4 it does not start.

## Files on the card

| Folder | Contents |
| --- | --- |
| `autorun/` | Rhythmer itself. Do not change it. |
| `Rhythmer/Samples/` | Your samples. Rhythmer writes `Recorded/`, `Edits/`, `Banks/`, `Looper/`, `Expansions/`, `Keygroups/` (auto sampled programs) and `Stems/` (a sample's stems) here. |
| `Rhythmer/Projects/` | Projects (`.mldp`), and each project's `Loops`, `Prints` and `Audio` folders |
| `Rhythmer/Mixdowns/` | Song mixdowns |
| `Rhythmer/Stems/` | A song's stems |
| `Rhythmer/MIDI/` | Exported MIDI files |
| `Rhythmer/MPC 3/` | MPC 3 projects exported from Song |
| `Rhythmer/Ableton/` | Ableton Live Sets exported from Song, a folder each |
| `Rhythmer/Progressions/` | Chord progressions you make |
| `Rhythmer/Sounds/` | Sounds you save |
| `Rhythmer/Cache/` | Decoded instrument samples, and long MP3, FLAC, Ogg and AIFF samples as WAV. Safe to delete: Rhythmer makes them again. |
| `Rhythmer/Plugins/` | VST3, LV2, CLAP and VST2 plug-ins |
| `Rhythmer/Plugin Data/` | Plug-in settings and presets |
| `Rhythmer/iPhone/` | What pairs the MPC with an iPhone for its internet. Delete it to forget every phone. |
| `Rhythmer/Schwung/` | Schwung modules, their presets and what they save (see [Where modules keep their files](plug-ins.md#where-modules-keep-their-files)) |
| `Rhythmer/Crashes/` | Crash reports, one file a crash (see [Troubleshooting](exit-and-troubleshooting.md#troubleshooting)) |
| `Rhythmer/SysEx/` | `.syx` files for MIDI tracks |
| `Rhythmer/settings` | Rhythmer's settings |

Rhythmer makes no other folders at the top of the card. `Samples/` and
`SysEx/` there, where older versions kept them, are still read. Move what
is in `Samples/` into `Rhythmer/Samples`, and projects find their samples in
the new place.

## The web page

While Rhythmer runs, connect the MPC to a computer with USB-C and open
**http://rhythmer.local** (or **http://192.168.155.1**) in a browser. It has
four tabs:

- **Device**: the version running, the card's free space and the plug-ins
  in `Rhythmer/Plugins`. Drop a Rhythmer release zip on **Update** and press
  **Send** (see [Update Rhythmer](#update-rhythmer)), or a plug-in's
  `-mpc-sample.zip` on **Plug-ins** and press **Install** (see
  [What runs](plug-ins.md#what-runs)).
- **Files**: the folders on the card. Play audio files in the browser,
  download files, upload files (with **Upload** or by dropping them on the
  list), make folders and delete files or folders. The browser asks before
  it deletes. An upload never replaces a file of the same name. The
  `autorun` folder is not shown.
- **Quickstart** and **Manual**: the quickstart and this guide. They work
  without an internet connection.

Uploads wait while the card is on a computer with SD card access. When
Rhythmer stops, the MPC's own web page comes back.

### A USB Ethernet adapter

A USB Ethernet adapter puts the MPC on your network and online: **Get
more**, on the MPC and on the web page, downloads without a computer, and any
computer, phone or tablet on the network can open the web page.

1. Put the adapter in a powered USB hub and the hub in the MPC's USB-C
   port. The port gives no power.
2. Connect the adapter to your router with a network cable.
3. In **Settings** > **SYSTEM**, set **USB HOST** to **On**.
4. Wait until **NETWORK** shows an address. Push the encoder on it: the
   page shows the address and a **PIN**.
5. Open **http://rhythmer.local** or **http://** and that address on a
   device on the same network, and type the PIN.

![NETWORK: the address and the PIN](../images/screens/network.png)

The browser stays signed in until the MPC restarts or you press **B3
NEW PIN**. The PIN is another one at each start. After five wrong PINs no
one can sign in for a minute.

The page is plain HTTP: someone who can read your network's traffic can
read the PIN too. Use the adapter on a network you trust.

While USB HOST is On, USB audio, MIDI and file sharing to a computer are
off. Tried with a Realtek adapter (the `r8152` driver) on
firmware 1.3.

### An iPhone's internet

An iPhone that shares its internet over USB (**Personal Hotspot**) puts the
MPC online without a router or a computer. Downloads use the phone's mobile
data.

1. Put a powered USB hub in the MPC's USB-C port and the iPhone in the hub,
   with its own cable. An iPhone straight in the MPC does not work: the port
   gives no power.
2. In **Settings** > **SYSTEM**, set **USB HOST** to **On**.
3. On the iPhone, open **Settings** > **Personal Hotspot** and turn on
   **Allow Others to Join**.
4. When **NETWORK** shows **Tap Trust on the iPhone**, unlock the phone, tap
   **Trust** and type its passcode. The MPC remembers it: the next time the
   phone connects on its own.
5. Wait until **NETWORK** shows an address.

**Turn on Personal Hotspot** means that step 3 is missing. If you tapped
**Don't Trust**, unplug the phone and plug it in again.

The web page asks for the **PIN** here too, as with a USB Ethernet adapter.
With both in the hub, Rhythmer shows the adapter's address.

The card remembers the phone, in `Rhythmer/iPhone`, so you tap **Trust** once.
The files there are keys to the phone: delete the folder before you give the
card to someone else.

## Update Rhythmer

1. Download the new release zip (`RHYTHMER-OS-<version>-SD.zip`).
   Do not unzip it.
2. Copy the zip to the top level of the card, with **SD card access** or
   a card reader. Or send it from a browser: with the MPC connected to the
   computer by USB-C, open **http://rhythmer.local** (or **http://192.168.155.1**), choose the zip
   under **Update** and press **Send**.
3. When playback is stopped, Rhythmer asks **Update to <version>?**. Press
   **B3** (**INSTALL**). To keep this version for now, press **B1**
   (**LATER**). Rhythmer asks again after SD card access or the next time
   it starts.
4. Rhythmer saves the project, checks the zip, writes it to the card and
   restarts. The header then shows **Updated to <version>**. Rhythmer
   deletes the zip from the card.

![Update question](../images/screens/updateask.png)

Rhythmer only offers official releases. A zip that was changed, or that
did not come from Rhythmer's releases page, is ignored. If the update fails
(for example, the card is full), the screen shows the reason and nothing is
changed. Press **B1** to close it. The previous version stays on the card
in `autorun/rhythmer.prev`.

Rhythmer 0.1.0 cannot update this way. To move from 0.1.0, install the new
version by hand, as in [Install](../../README.md#install).

---

Previous: [MIDI and sync](midi-and-sync.md) · [Contents](../GUIDE.md) · Next: [Settings](settings.md)
