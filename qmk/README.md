# QMK keymap (Corne / crkbd rev1)

My Corne keymap as a [QMK External Userspace](https://docs.qmk.fm/newbs_external_userspace):
only the keymap lives here, laid out like QMK Firmware
(`keyboards/crkbd/keymaps/santi_km/`), and QMK builds it in place.
`qmk.json` marks this folder as the userspace and lists the build target.
chezmoi deploys nothing from here.

## Tooling

On the profiles listed in `home/.chezmoidata/qmk.yaml` (work for now),
`chezmoi apply` sets everything up:

| What | Where | From |
|---|---|---|
| `qmk` CLI | uv tool | Brewfile `uv "qmk"`, plus `make`, `hidapi`, `libusb`, `dos2unix` |
| GCC 15 for AVR/ARM, flashers (dfu-programmer, avrdude, …) | `~/.local/share/qmk` (`QMK_DISTRIB_DIR`) | `run_onchange_before_10-brew-bundle`, pinned in `qmk.yaml` |
| QMK Firmware, shallow, pulled weekly | `~/.local/share/qmk_firmware` (`QMK_HOME`) | `.chezmoiexternal.toml` |
| `QMK_USERSPACE` → this folder | `~/.config/zsh/.zshenv` | `dot_config/zsh/dot_zshenv.tmpl` |

So no `qmk setup` and no `qmk config`. `qmk doctor` checks the lot (its
warning about a missing `upstream` remote is harmless). To add a profile, add
it to `qmk.yaml` and move the Brewfile lines to that profile's section.

[CI](../.github/workflows/qmk.yml) builds the firmware on every change here and
weekly against QMK's master; the `.hex` is the run's `firmware` artifact.

## Build and flash

```bash
qmk compile -kb crkbd/rev1 -km santi_km   # or `qmk userspace-compile`
qmk flash   -kb crkbd/rev1 -km santi_km   # builds, then waits for the bootloader
```

The firmware lands in this folder (git ignores it). **Flash both halves with
the same firmware**, one at a time, USB in the half being flashed:

1. Unplug the keyboard. Never plug or unplug the TRRS cable while it has power.
2. Left half: hold **Q** while plugging in USB. Right half: hold **P**.
   Bootmagic clears that half's settings and opens the bootloader; `qmk flash`
   picks it up. (Already running? Lower + Raise, then the top-left key, is
   `QK_BOOT`. The PCB's reset button works too.)
3. Plug USB back into the left half.

## Keymap

`keymap.c`, `config.h` (settings), `rules.mk` (features), `glcdfont.c` (OLED
font and icons).

- **Layers:** Base (QWERTY), Lower (numbers, F-keys, arrows), Raise (symbols),
  Adjust (Lower + Raise: firmware, lighting, media, Caps Lock).
- **Caps Word:** double-tap Left Shift; it ends at the first non-word key.
- **Layer Lock:** `QK_LLCK` on Lower and Raise keeps that layer on.
- **Shift + Backspace** is Delete.
- **Right thumb:** tap for right Option (composes ´, ñ), double-tap and hold
  for left Option (Alt in the terminal).
- **Lighting:** MULTISPLASH on keypress; each layer tints the board, and Caps
  Lock or Caps Word tints it green, at the current brightness.
- **OLEDs:** the left shows the layer, modifiers and WPM; the right a logo.
  Both sleep after 30 s.
- **Macro keys** (Raise, left half) type strings from `secrets.h`, which git
  ignores; copy `secrets.h.example`. Without it they type nothing.

### Memory

The ATmega32u4 has 28 KB for firmware and 2.5 KB of RAM, shared by the OLED
buffer (512 B), LEDs and the split link. `qmk compile` prints the flash use;
for RAM, add `.data`, `.bss` and `.noinit`:

```bash
"$QMK_DISTRIB_DIR/bin/avr-size" -A "$QMK_HOME/.build/crkbd_rev1_santi_km.elf"
```

Keep at least ~500 B of RAM free for the stack. `rules.mk` and `config.h`
list what's turned off to make room; [squeezing_avr](https://docs.qmk.fm/squeezing_avr)
has more. Converting to an RP2040 controller (`-e CONVERT_TO=rp2040_ce`)
removes both limits.
