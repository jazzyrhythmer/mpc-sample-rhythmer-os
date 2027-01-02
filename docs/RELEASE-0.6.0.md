# RHYTHMER OS 0.6.0 · Test build

## MIDI Learn

Thanks to [righteousbanana](https://github.com/righteousbanana94) for contributing and testing MIDI Learn, global parameter control and momentary FX bypass.

- Map absolute MIDI knobs to K1–K3, their shifted controls, or the selected track’s volume and pan.
- Follow the selected track with a compatible parameter or lock a CC to a specific target. Switch tracks without losing control of the original effect.
- Toggle a track, bus or master effect from a momentary CC pad. The release message leaves the effect alone.

[Setup and limits](../runtime/docs/guide/midi-and-sync.md#learning-external-knobs-absolute-cc)

## Integration and reliability

Based on [Melodee 1.1.0](https://github.com/keremimo/melodee-sample/releases/tag/v1.1.0) by Kerem Kiliç (Ellic Studio). Includes sidechain inputs for compatible CLAP and VST2 effects, longer effect tails, independent Free clip recording, Roll pad lighting, scene follow and tap tempo improvements. iPhone pairing data now lives in the card’s Rhythmer/iPhone folder. Remove it before sharing the card.

Leaving MIDI Config cancels learning. Loading another project clears the last touched target while preserving saved assignments.

The plug-in loader now keeps the instance created by the device module host. This restores the intended loading path for Schwung modules.
The quick-control page skips empty knob positions in partially filled plug-in rows.
