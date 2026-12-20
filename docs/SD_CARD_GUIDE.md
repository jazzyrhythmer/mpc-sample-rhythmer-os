# Install RHYTHMER OS for MPC Sample

Download the [full 0.5.0 SD ZIP](https://github.com/jazzyrhythmer/mpc-sample-rhythmer-os/releases/download/v0.5.0/RHYTHMER-OS-0.5.0-SD.zip) and its [SHA-256](https://github.com/jazzyrhythmer/mpc-sample-rhythmer-os/releases/download/v0.5.0/RHYTHMER-OS-0.5.0-SD.zip.sha256). Stop playback, finish saving, and back up the entire card. Verify the archive before extracting it. Merge the supplied Rhythmer folder with the existing one and keep your project and sample files. If you use a boot manager, read the boot manager section before copying anything.

Open `Documentation/quickstart.html` on your computer for First Groove and the update video. The complete offline manual is in `Documentation/index.html`.

## Supported stock firmware

This build uses Melodee's installation support for **1.3.0.12, 1.4.0.7 and 1.4.0.8**. The launcher checks the stock application's identity before starting Rhythmer; an unknown firmware leaves the stock application running. Back up the card before replacing installation files.

## Firmware 1.4.0.7 or 1.4.0.8

1. In the stock firmware, open **SHIFT + PAD 8 (MIDI CONFIG)** and find **Dev Enhancements (Beta)**. Enable **Developer Mode**.
2. Power off. On a computer, extract the provided installation ZIP.
3. Copy **autorun.sh** and the **autorun** folder to the card's top level. Keep their names and folder structure. Merge **Rhythmer** at the same level to install the supplied plug-ins and catalogue.
4. Safely eject the card, insert it into the MPC Sample and power on.
5. Accept the stock firmware's autorun confirmation. Wait for Rhythmer to finish starting before removing the card or changing its files.

On firmware 1.4, audio runs at **44.1 kHz**. **USB-camera Screen Mirror is unavailable** because that firmware does not allow the custom kernel module it needs. The stock firmware's Remote Screen feature is not a Rhythmer screen mirror. USB audio and the USB web interface are separate functions; see [Settings](settings.md).

## Firmware 1.3.0.12

Copy both **autorun** and **Rhythmer** to the card's top level without changing the launcher or checksum files. Safely eject, insert the card and power on. This firmware uses the checked launcher inside autorun rather than the newer root-script startup flow.

## A card that already uses a boot manager

Keep the boot manager's existing launcher. Do not replace its autorun.sh with the standalone launcher above. Use an app package intended for that boot manager when one is supplied; a standalone SD package and a boot-manager app package are different layouts. The normal installer refuses to replace another top-level launcher.

## After startup

Press **SAMPLE** for the selected track's sound. Hold **PAD BANK** and press a pad to select another track. Press **PAD FX + KNOB FX** together for the Mixer. Hold the encoder for **MENU → HERE → TRACK SETUP** to change an instrument or track type.

Project files and recovery checkpoints have separate locations. A manual **SAVE / SAVE AS** uses the destination you choose; recovery updates one matching file per project under **Rhythmer/Autosave**. See [Projects and files](projects-and-files.md).

## Return to the stock application

Power off and boot without the Rhythmer card. Removing a Rhythmer installation should not remove your samples or saved projects. Keep the card backup until you have confirmed the files you need are present.

RHYTHMER OS is developed by Jazzy Rhythmer and based on Melodee by Kerem Kiliç (Ellic Studio), with the credited open-source engine authors.
