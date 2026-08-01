# borne-m57 — Hardware, Firmware & Performance Reference

## Hardware

| Spec | Value |
|------|-------|
| MCU | STM32F401 (Arm Cortex-M4) |
| SYSCLK | 48 MHz |
| Flash wait states | 1 |
| RTOS | ChibiOS/RT (system tick: 10 kHz → 100 µs) |
| USB | OTG-FS device-only, 3 endpoints (HID keyboard + raw HID + extra) |
| Split transport | USART1 full-duplex, 19200 baud, pins A9 (TX) / A10 (RX) |
| LED driver | WS2812 addressable, 58 LEDs total (29 per half) |
| LED protocol | PWM on TIM3 channel 2 (pin A7), DMA1 stream 2 |
| Matrix | 10 rows × 7 cols (5 rows per half, unified logical matrix) |
| Hand detection | `SPLIT_HAND_PIN C1`, `SPLIT_HAND_PIN_LOW_IS_LEFT` |
| Master role | `MASTER_RIGHT` (+ custom `is_keyboard_master_impl` override) |
| EEPROM emulation | wear-leveling over internal flash, 4096 B logical / 8192 B backing |
| Bootloader | PlumBL (UF2 mass-storage, family `0xabcdf401`) |
| Encoders | 2× EC11 (left: B8/B9, right: B4/B6), resolution 4 |

## Firmware Architecture

### Stack

```
┌─────────────────────────────────────────────┐
│ borne-m57 (keyboard/mcu level)              │
│  m57.c — g_led_config, bootloader_jump,    │
│           is_keyboard_master_impl,          │
│           housekeeping_task_kb              │
├─────────────────────────────────────────────┤
│ vial-qmk (framework)                        │
│  VIA/Vial protocol, dynamic keymaps,        │
│  RGB matrix engine, split common,           │
│  ChibiOS HAL, wear_leveling                 │
└─────────────────────────────────────────────┘
```

### Key subsystems

- **`borne_status` (TOML → codegen):** `borne_status.toml` → `scripts/borne_status_gen.py` → `borne_status.h`. Auto-generated per-layer autocolor + overrides (lock indicators, layer hints). Runs as a custom RGB matrix effect.

- **Custom animations (`keymap.c`):** Hand-written in `rgb_matrix_indicators_advanced_user()`. Per-frame, per-half. Uses `g_rgb_timer` (32-bit ms counter) for all timing. Configured via `#define` in `borne_anim_config.h`:
  - Heatmap (keypress accumulation + color cycling)
  - Splash wave (expanding Manhattan-distance ring)
  - Modifier indicators (mod-tap key highlighting)
  - Thumb cycling (layer-color breathing pulse)
  - Lock blink (caps/num lock on/off blink)

- **Feature toggles:** All `*_ENABLE` macros in `borne_anim_config.h` are compile-time only (`#if` guards). Disabled features add zero runtime cost.

- **EEPROM:** `rgb_matrix_config` (mode, HSV, speed, enable) uses the standard QMK pattern — read from EEPROM once at boot into RAM, accessed in the hot path as a RAM variable, flushed back to EEPROM only when Vial writes a new value. The custom animation parameters are pure `#define` constants (no EEPROM overhead).

## Frame Budget (16.67 ms @ 60 fps)

**STM32F401 at 48 MHz.** CPU is WFI-idle 78–87% of every frame.

| Component | Typical (µs) | Peak (µs) |
|-----------|------------|-----------|
| DMA buffer prep (WS2812) | 50 | 50 |
| `borne_status()` effect (29 LEDs) | 650 | 800 |
| `rgb_matrix_indicators_advanced_user()` — no splashes | 650 | 800 |
| `rgb_matrix_indicators_advanced_user()` — splash overhead | — | +600 |
| USB stack (master only) | 250 | 400 |
| Serial USART1 19200 baud (CPU) | 300 | 500 |
| Matrix scan + debounce | 150 | 200 |
| ChibiOS scheduler | 150 | 200 |
| **Total** | **~2,200** | **~3,550** |
| % of 16.67 ms budget | 13.2% | 21.3% |
| **Headroom** | **~14.5 ms** | **~13.1 ms** |

### DMA transfer

- 29 LEDs × 30 µs (24 bits at 800 kHz) + 50 µs reset pulse = **~920 µs** per half.
- DMA runs on a separate bus master in parallel with CPU execution.
- CPU cost: ~50 µs to prepare the PWM buffer, then zero overhead.

### Splash wave O(N²) — the only real scalability risk

The splash wave iterates over 29×29 = 841 LED pairs per frame per half,
calling `hsv_to_rgb()` per active pair. At 60 fps with active splashes
this is ~50,000 `hsv_to_rgb()` calls/s. Well within budget for 58 LEDs,
but the item to monitor if the LED count grows.

## Hot-Path Parameter Access (per frame, per half)

All animation parameters in `borne_anim_config.h`. Access counts
from `rgb_matrix_indicators_advanced_user()`, by frequency:

**Tier 1 — Every frame (unconditional)**
| Parameter | Reads/half | Operation |
|-----------|-----------|----------|
| `HEATMAP_DECAY_MS` | 1 | division (`elapsed / DECAY_MS` → `steps`) |
| `LOCK_BLINK_PERIOD_MS` | 1 | division (`now / PERIOD_MS % 2`) |

**Tier 2 — Every frame (conditional)**
| Parameter | Reads/half | Condition |
|-----------|-----------|----------|
| `THUMB_BASE` | 4–5 | layer > 0 |
| `THUMB_HALF` | 3–4 | layer > 0 |
| `THUMB_POP` | 0–2 | layer > 0, active LED |
| `MOD_BLEND_MS` | 1–7 | modifiers held |

**Tier 3 — Per active LED (state-dependent)**
| Parameter | Max/half | Condition |
|-----------|---------|----------|
| `HEATMAP_BRIGHTNESS_MAX` | 29 | `brightness[i] > 0` |
| `HEATMAP_BRIGHTNESS_CAP` | 29 | `brightness[i] > 0` |
| `HEATMAP_COLOR_FADE_MS` | 116 | color transition in progress |

**Tier 4 — Event-driven (zero on most frames)**
| Parameter | When accessed |
|-----------|-------------|
| `HEATMAP_BOOST_PRESS`, `HEATMAP_BOOST_NEIGHBOR`, `HEATMAP_RADIUS` | Keypress only |
| `SPLASH_MS`, `SPLASH_SPEED`, `SPLASH_RADIUS` | Active splash (≈10 s post-keypress) |
| `HEATMAP_COLOR_*_MIN/MAX` | Color change event (≈2–5 s per LED) |

**Tier 0 — Compile-time only (zero runtime access)**
| Parameter | Reason |
|-----------|--------|
| All `*_ENABLE` flags | Preprocessor guards (`#if`) |
| `MOD_COLOR_*` (12 macros) | Values baked into `static const mod_colors[4][3]` — hot path reads the array |

## EEPROM (wear_leveling legacy) — Zero Hot-Path Cost

The `wear_leveling` driver maintains a **4096-byte RAM cache** initialized once at boot.
Every `eeprom_read_byte()` call is a **`memcpy` from that cache** (~1–3 CPU cycles,
≈3 ns at 48 MHz). No flash reads occur on the hot path.

Writes (`eeprom_update_*`) cost ≈17–35 µs per halfword (one flash program operation).
They only happen on Vial config changes, never on the animation hot path.

The `rgb_matrix_config` (HSV, speed, mode, enable) already follows the standard
QMK pattern: boot-time EEPROM→RAM load, hot-path RAM access, deferred flush on
Vial write.
