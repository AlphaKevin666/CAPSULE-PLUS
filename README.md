<!-- SPDX-License-Identifier: MIT -->
<!-- Copyright (c) 2026 Capsule+ (W5ADH) -->

# Capsule+

Firmware for the Baofeng DM-32UV with a dashboard (HUD) interface: raised cut-corner panels, a round signal meter
and the Michroma typeface. Readability comes first: large text, few items per screen.

**Status: in development.** Test builds only. Flash at your own risk, keep a backup of your radio, and transmit only
where you are licensed.

## What's here

| Path | What it is |
|---|---|
| `src/` | Capsule+'s own source: the interface (`core/ui/hud_ui.inc`), the Michroma faces, the version header |
| `patches/` | Capsule+'s small changes to the base firmware's files (where its screens hook in, its name on the About page) |
| `base.lock` | The base firmware commit Capsule+ builds on |
| `tools/build.py` | Fetches the base at that commit, adds `src/` and `patches/`, builds and packages the image |
| `tools/michromaconv.py` | Turns `fonts/Michroma-Regular.ttf` into `src/core/ui/fonts/michroma.inc` |
| `emulator/` | The Capsule+ web emulator: the interface's designs, previewed before they are written as firmware |
| `fonts/` | Michroma and its license (SIL OFL 1.1) |

## Screens

- **Home, listening:** the talkgroup large in the top window, the last station heard bottom left, the signal meter bottom right.
- **Home, receiving:** the caller's call sign (or DMR ID when it isn't in the database), name and location in the top
  window; the talkgroup and the call's time bottom left.
- **Dual watch:** one window per channel, each with its own meter.
- **Menus and Quick settings:** raised panels, five menu rows to a screen.

Screens Capsule+ doesn't draw yet use the base firmware's layouts in Capsule+'s colors.

## Building

The build needs `csky-elf-gcc`. GitHub Actions builds every push (`.github/workflows/build.yml`) in a public image
that has it; the run's **capsule-plus-dm32** artifact holds the image. To build locally with the compiler on your
PATH:

```
python3 tools/build.py --board dm32 --version 0.1
```

The image goes to `dist/capsule-plus-dm32-<version>.bin` with its manifest. It holds no AMBE codec: flashing it
keeps the codec already on the radio.

## Licenses

Capsule+'s own code is MIT licensed (`LICENSE`). It is built on [RadioFoundry](https://github.com/RadioFoundry/RadioFoundry),
also MIT licensed: the base's files keep their copyright notices, and every image ships with the base's license text
(`LICENSE-base-firmware.txt`). Michroma is Copyright 2011 Vernon Adams, SIL Open Font License 1.1 (`fonts/OFL.txt`).
