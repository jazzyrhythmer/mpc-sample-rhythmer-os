<!-- SPDX-License-Identifier: MIT -->
# Rhythmer screens, first version

The first version of Rhythmer's plug-in screen and companion screen formats,
kept so plug-ins and screens built against it still build. MIT licensed
(LICENSE).

The formats now live in the Sample Plugin SDK, under names without Rhythmer's:
[sdk/sample-plugin-sdk](https://github.com/keremimo/sample-plugin-sdk)
(`sample_screen.h`, `sample_companion.h`). Use those for anything new. The
tables and structs are the same; only the IDs differ, and Rhythmer answers both:

| Here | The SDK |
|------|---------|
| `melodee.screen/1` | `sample.screen/1` |
| `melodee.screen-host/1`, `/2` | `sample.screen-host/1` (redraw and keys) |
| `melodeeScreen`, `'MLSC'` | `sampleScreen`, `'SPSC'` |
| `melodeeScreenKeys`, `'MLSK'` | `sampleScreenKeys`, `'SPSK'` |
| `melodee_companion_entry` | `sample_companion_entry` |

Rhythmer's tests build their fixtures against these headers, so the old IDs
stay checked.
