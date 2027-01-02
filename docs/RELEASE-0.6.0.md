# RHYTHMER OS 0.6.0 for MPC Sample

## MIDI Learn

Keep a bass filter under one hand while you play drums on another track. Turn the cutoff knob on the MPC, then open **SHIFT + Pad 8 → MIDI → Learn global CC**. Push the encoder and move an external knob within ten seconds.

- **Knobs and faders** — Map K1–K3, their shifted controls, track level and pan.
- **Learn parameter CC** — Follow a matching sound or effect on the selected track.
- **Learn global CC** — Keep controlling the original track, bus or master as you move around the project.
- **Learn FX bypass CC** — Switch an effect with a momentary CC pad. Each press toggles the effect. Releasing the pad leaves it unchanged.
- **Clear all MIDI Learn** — Remove all learned assignments in one confirmation without changing Remote CC, channels or sync.

The eight control rows and 16 shared parameter, global and bypass assignments are saved in device settings. [Follow the illustrated MIDI Learn guide](https://jazzyrhythmer.github.io/mpc-sample/manual/#midi-learn).

**Contributor credit** — Special thanks to [righteousbanana](https://github.com/righteousbanana94) for contributing the MIDI Learn implementation and tests, including global CC control, FX bypass and Clear all MIDI Learn. The contributor used ChatGPT to assist with implementation and testing.

## Recording and effects

- Record a Free clip independently while other tracks play.
- Route a track or bus into the sidechain of a compatible CLAP or VST2 effect.
- Let longer effect tails ring out. Press STOP while already stopped to silence them.
- Improvements to Roll pad lighting, scene follow and tap tempo.

## Fixes

- Improved Schwung module loading and handling of empty plug-in controls.
- Leaving MIDI Config cancels learning. Protected dialogs block mapped parameter changes. Opening a project clears the last touched target and preserves saved mappings.

## Installation

Back up your entire card, then use the **full 0.6.0 SD ZIP**. [Installation and firmware compatibility](https://jazzyrhythmer.github.io/mpc-sample/installer/) · [Manual](https://jazzyrhythmer.github.io/mpc-sample/manual/)

Supported stock firmware includes **1.3.0.12, 1.4.0.7 and 1.4.0.8**. If you use iPhone tethering, remove the card’s `Rhythmer/iPhone` pairing data before sharing the card.

Built on [Melodee 1.1.0](https://github.com/keremimo/melodee-sample/releases/tag/v1.1.0) by Kerem Kiliç (Ellic Studio). Thanks to the original engine authors and open-source contributors.
