# todo

## done

### led_config rewrite [shipped, commit `8c3e666`]

vendor mapping had matrix rows in L/R/L/R alternating order instead of 0-4=left, 5-9=right. rewrote to match actual hardware chain after per-key verification on both halves via `solid_reactive_simple`. final state captured in `source/m57/m57.c` and verified working.

### bootloader_jump for QK_BOOT [shipped, commit `6ab532f`]

vendor set `BOOTLOADER=custom` in info.json but never wrote the implementation - QK_BOOT and vial reset were both no-ops. found PlumBL upstream at https://github.com/HaiMianBBao/PlumBL: magic `0xc220b134` at `0x2000fc00`, then `NVIC_SystemReset()`. now QK_BOOT triggers DFU mode, no tweezers needed.

### build pipeline + flash automation [shipped]

- vial-qmk source tree at `~/projects/vial-qmk` with `source/m57` symlinked into `keyboards/`, ld scripts in `platforms/chibios/boards/common/ld/`
- `nix-shell -p qmk --run "make m57:via"` builds cleanly
- `scripts/flash.sh` watches for `Adafruit PlumBootloader`, mounts the disk, copies uf2, syncs, polls for firmware reboot. one command, ~5 seconds end-to-end

### docs + github [shipped]

- README with hardware spec, patches, build, flash procedure, repo layout
- photo of reset pad location (`docs/reset-pads.png`)
- public repo at https://github.com/sophronesis/borne-m57-firmware

## open / future

### rgb_matrix indicators + per-key animation system [shipped, branch `led-mods`]

`rgb_matrix_indicators_advanced_user` in `keymap.c` now provides: per-key splash wave on press (O(N²) Manhattan distance ring), bottom-row modifier highlighting with per-mod color blending and Vial-dynamic keycode lookup, thumb cluster layer indicator with breathing "pop" animation, and brightness decay model. Full implementation in `rgb_matrix_indicators_advanced_user`, ~350 lines.

### bench-gated: split-role edges from the 2026-07-11 code review

both need the physical board; don't change code past this without running the check.

1. **slave-gated usb self-heal** (shipped as a one-line guard in `housekeeping_task_kb`, m57.c): verify the LUKS cold-boot path still works (cable in left, both halves alive at the prompt) - the guard must not fire on the master half.
2. **60s dark-left on desk replug into the right half** — RESOLVED 2026-07-31 (commit led-mods): hardware VBUS detection via OTG_FS_GOTGCTL bit 19 (BSVLD). Se não há VBUS no conector → sem host físico → bail out em 3s. Se VBUS presente (LUKS cold boot) → espera normal de 60s mantida.

### feature: MO1+MO3 chord to reach a new layer

from layer 0, holding MO1 then MO3 should activate an extra layer (tri-layer style). standard qmk pattern is `update_tri_layer_state(state, 1, 3, N)` inside `layer_state_set_user` in `source/m57/keymaps/via/keymap.c`, where N is the new layer index.

decisions before coding:
- target layer index. 10 dynamic layers are already configured (`DYNAMIC_KEYMAP_LAYER_COUNT = 10`), so pick a free slot or bump the count (and check eeprom budget against the 4kb cap).
- what goes on the new layer. without a defined keymap it's just dead weight.
- whether to add it as a vial-editable dynamic layer or hardcode in source.

### nice-to-have: fix info.json syntax

`source/m57/info.json` has a missing comma + trailing commas around the `[9, 2]` / `[9, 3]` block near the end of layout. qmk parses it anyway but `qmk lint -kb m57` complains. low priority - only matters if someone runs the linter as part of CI.

### nice-to-have: right half asymmetry doc

right half led_config doesn't perfectly mirror left - PCB chain order differs slightly (e.g., LED 48 is at home row inner extra physically but in chain order it's between home and Z rows). worth a short comment in `m57.c` explaining the asymmetry for future readers.

### bug: scroll lock indicator never lights on linux/wayland

`scroll_lock` rule in `source/m57/keymaps/via/borne_status.toml` never fires because linux (gnome/wayland in this case) sees the KC_SCROLLLOCK keypress in `wev` but doesn't toggle the host scroll-lock state - so no LED set output report comes back to the keyboard, so `host_keyboard_led_state().scroll_lock` stays 0 forever. caps + num lock both work via the same path, so the firmware side is fine; this is purely an OS quirk.

workaround paths, in order of robustness:
1. **firmware-side toggle.** define a user keycode in `keymap.c` that flips a global `bool borne_user_indicator = !borne_user_indicator;` on press, bind it to LED 54 on layer 3 in vial. add a new gate (e.g., `gate = "user_flag_0"`) to the toml's scroll_lock rule and extend `GATE_C_EXPR` in `scripts/borne_status_gen.py` to recognize it. independent of OS behavior. ~10 lines plumbing total.
2. **repurpose the slot.** scroll lock is dead weight on modern linux anyway - bind LED 54 to a layer-toggle / mute / macro and drop the rule.
3. **switch the gate to compose / kana.** other HID lock bits that some compositors actually flip; `host_keyboard_led_state()` exposes them too.

option 1 is the right call since it survives any future OS shenanigans; do it next time the toml is touched.

### perf: shave cold-boot enumeration delay (~10s observed)

**RESOLVED 2026-07-06** (commit 033a2ab): the real culprit was none of the
below - `SPLIT_USB_DETECT`'s 2s window expired during FW16 POST silence and
the cabled half declared itself slave (enumerated but mute). Fixed with an
asymmetric `is_keyboard_master_impl` override + usb self-heal in m57.c.
PlumBL was measured innocent (cold path jumps immediately). Keyboard is
HID-ready 1.9s after kernel start at the LUKS prompt now. Estimates below
kept for history:

bcorne takes ~10s to enumerate after host USB hub powers on - causes LUKS keyboard not to register at unlock prompt on FW16, requires unplug/replug (see nixos repo `feedback_hyprland_tearing_edp.md` and FW16 hardware-configuration.nix `wait-for-bcorne` workaround).

breakdown of the 10s (estimated, would need scope/printf to confirm exact):
- PlumBL boot-mode-detect window: ~2-3s (UF2 bootloader waits for double-tap reset before jumping to user firmware)
- `SPLIT_USB_DETECT` poll loop: up to 2s (`SPLIT_USB_TIMEOUT 2000` in `config.h`)
- `SPLIT_WATCHDOG_TIMEOUT 3000` first-cycle wait
- USART init + split sync handshake: ~1s
- RGB matrix DMA init (WS2812 PWM driver): ~0.5s
- USB device descriptor enumeration: ~1s

two firmware-side fixes that are low risk and quick to test:

1. **drop `SPLIT_USB_DETECT`** in `source/m57/config.h:102`. you already have `MASTER_RIGHT` (role hardcoded) + `SPLIT_HAND_PIN C1` (hand detected by pin). USB-detect is redundant when role is fixed by define. saves ~2s. try first - cleanest change, just one line removed. **(DON'T - superseded by the 2026-07-06 saga: static role + no usb-detect is exactly what mutes the cabled half during POST. see the dated note in config.h before believing this paragraph.)**

2. **reduce `SPLIT_USB_TIMEOUT` from 2000 to 500** in `config.h:103`. trades robustness for speed - if the split sync handshake fails fast it just retries on next cycle. saves another ~1.5s. do this only if #1 isn't enough.

won't get to <2s but should land in the 5-6s range, which combined with the nixos-side `wait-for-bcorne` initrd service (max 15s wait) gives plenty of margin for LUKS prompt.

**not** worth attempting:
- patching out PlumBL boot-mode-detect delay - bricks the kbd if the double-tap reset detection breaks. not worth the recovery hassle for ~2s.

### bug: left half keypresses register as right-half matrix coordinates

with `MASTER_RIGHT` + `SPLIT_HAND_PIN C1` + `SPLIT_HAND_PIN_LOW_IS_LEFT` in `source/m57/config.h`, each half decides which side it is at boot by reading pin C1: low = left (slave), high/floating = right (master). symptom "left keys appear as right-side input on the host, but right keys work fine" is the left half booting with C1 floating high - left half thinks it's right, fills the right-side rows with its own matrix state, and the actual left rows (0-4) never get populated. right side works because right's C1 is supposed to read high anyway.

fix paths in order of effort:

1. **switch to EE_HANDS.** uncomment `#define EE_HANDS` in `config.h:50` and remove (or guard) `SPLIT_HAND_PIN` / `SPLIT_HAND_PIN_LOW_IS_LEFT`. then reflash each half with matching handedness via the qmk cli (`-bl uf2-split-left` / `-bl uf2-split-right`) or two per-side build targets. hand state lives in eeprom, no pin reading involved - survives any C1 trace damage.
2. **fix the hardware.** put a multimeter on MCU pin C1 of the LEFT pcb when powered - should read 0V to GND. if it reads ~3.3V, the trace from C1 to GND (or the L / "left" jumper pad on the back of the pcb) is broken. resolder the bridge.

option 1 is the right call - one config change, two flashes, no soldering.

### feature: centralized animation config pattern [shipped, commit `946ab8f`]

`source/m57/keymaps/via/borne_anim_config.h` é o ponto único de configuração manual para TODOS os parâmetros firmware-side de animação — heatmap, splash wave, modifier indicators, thumb cycling, e placeholders para features futuras. cada seção tem toggle `*_ENABLE` on/off e parâmetros documentados com valores padrão. o `keymap.c` inclui o header e usa `#if` guards por feature.

decisões tomadas:
- **header separado** (`borne_anim_config.h`). adiciona um arquivo mas mantém o `keymap.c` focado na lógica, não em constantes.
- **nomes independentes** entre TOML (`[anim]`) e C (`#define`). unificar exigiria mudança no generator sem ganho claro — os namespaces já sinalizam o escopo (TOML = codegen, C = runtime).

### feature: caps/num/scroll lock LED indicators

caps lock (LED 42) e num lock (LED 35) já funcionam via overrides TOML com gates `caps_lock_on` / `num_lock_on`. scroll lock (LED 54) está quebrado — linux/wayland nunca reporta o estado do host (ver bug abaixo).

próximo passo: implementar o firmware-side toggle pro scroll lock (user keycode que flips um flag global, gate `user_flag_0` no TOML, ~10 linhas de plumbing). isso resolve o bug do scroll lock sem depender do OS e serve como padrão para futuros indicadores binários.

aplicar o padrão do item 1: o user flag e o LED alvo devem ser variáveis configuráveis, não hardcoded.

### feature: expor parâmetros de animação como live-editable no Vial (QMK settings + EEPROM)

objetivo: trocar os `#define` do `borne_anim_config.h` que fazem sentido editar em runtime por variáveis EEPROM-backed registradas como QMK settings IDs — assim o Vial GUI renderiza sliders, toggles e color pickers nativos **sem precisar rebuildar o app desktop**.

mecanismo: o Vial expõe `vial_get_keycode_value`/`vial_set_keycode_value` e reconhece QMK settings IDs padrão (`id_rgb_matrix_saturation`, `id_rgb_matrix_speed`, etc.) como controles nativos. Settings customizados (uint8, uint16, boolean) também são reconhecidos como controles genéricos.

o que é viável expor sem rebuildar o Vial:

| parâmetro | tipo Vial | bytes EEPROM |
|-----------|-----------|-------------|
| `*_ENABLE` toggles (heatmap, splash, mod, thumb) | boolean (1 bit) | 1 cada |
| `HEATMAP_BRIGHTNESS_CAP` | uint8 slider 0-255 | 1 |
| `HEATMAP_COLOR_NEXT_MIN/MAX` | uint16 slider 0-30000ms | 2 cada |
| `SPLASH_SPEED`, `SPLASH_RADIUS` | uint8 slider | 1 cada |
| `MOD_COLOR_*` (ctrl, gui, alt, shift) | color picker (rgb) | 3 cada |
| `THUMB_BASE`, `THUMB_POP` | uint8 slider 0-255 | 1 cada |

o que NÃO é trivial:
- valores maiores que 16-bit (precisa de 2 slots por parâmetro)
- os ~50 parâmetros atuais consumiriam boa parte da cota de EEPROM (4kb total, já dividida com 10 layers dinâmicas + macros + wear leveling overhead)
- cada slot de QMK setting consome um ID do namespace + bytes de EEPROM

custo de implementação por parâmetro:
1. declarar variável extern no header em vez de `#define`
2. inicializar com valor padrão no `keyboard_post_init_kb` (ou lazy init na primeira leitura)
3. ler da EEPROM no ponto de uso em vez de constante
4. registrar `VIAL_*` hooks (`vial_get_keycode_value` / `vial_set_keycode_value`) para cada parâmetro

trade-off: ~50 parâmetros × 1-3 bytes = 50-150 bytes. viável se escolhermos só os 10-15 mais importantes (toggles, cores, velocidades). o resto fica como `#define` compile-time.

fases sugeridas:
- (a) implementar 1 parâmetro piloto (ex: `SPLASH_SPEED`) como prova de conceito — EEPROM, hook Vial, slider na GUI
- (b) expandir para os toggles `*_ENABLE` (4 parâmetros, 1 byte cada)
- (c) expandir para cores e sliders restantes (~10 parâmetros)
- (d) documentar o padrão para que novos parâmetros sigam o mesmo molde

depende de: raw HID não é necessário — o Vial usa o protocolo VIA padrão (RAW_USAGE_ID) que já está habilitado. a infra de EEPROM (`wear_leveling`) também já está ativa.

### feature: VIA Custom Values + script host-side (linha de comando)

alternativa mais prática e imediata ao Vial GUI: expor os parâmetros de animação via `via_custom_value_command_kb()` no firmware (slots EEPROM com `eeconfig_update_*`), sem GUI — um script Python no host que fala raw HID direto com o teclado:

```
./scripts/anim-config.py set splash_speed 8
./scripts/anim-config.py get splash_speed
# → 8
```

vantagens sobre o Vial GUI:
- **zero dependência do Vial desktop.** o script usa raw HID (mesmo protocolo do VIA) — qualquer OS com Python + hidapi funciona
- **sem limitação de QMK settings IDs.** o namespace de custom values é uint8, cabe até 256 parâmetros
- **payload binário simples.** 3 bytes de envelope VIA (command, channel, value_id) + 1-4 bytes de valor. sem parsing de JSON
- **scriptável.** dá pra salvar/restaurar presets, integrar com dotfiles, hook pós-pywal, etc.
- **EEPROM é o mesmo.** o firmware usa os mesmos slots EEPROM em ambos os casos — trocar de script pra Vial depois é só registrar os QMK settings IDs

desvantagem: sem GUI visual. mas o script pode listar todos os parâmetros com `anim-config.py list`.

o que implementar no firmware:
1. alocar bloco EEPROM custom (ex: 32 bytes no fim do espaço lógico, endereço `ANIM_CONFIG_EEPROM_BASE`)
2. `via_custom_value_command_kb()` — handler que recebe `command_id` + `channel_id` + `value_id` + data e lê/escreve no bloco
3. `keyboard_post_init_kb()` — carrega bloco EEPROM → variáveis `static` em RAM (read-once-at-boot, fallback pros defaults do `borne_anim_config.h` se EEPROM virgem)
4. hot path inalterado — animações leem as variáveis RAM, não o EEPROM

o que implementar no script host:
1. enumeração de dispositivos VIA raw HID (`usage_page=0xFF60, usage=0x61`)
2. `get_param(value_id)` → envia command `id_custom_get_value`, lê resposta
3. `set_param(value_id, val)` → envia command `id_custom_set_value`
4. `list` → mapeia value_id → nome humano (mesma tabela do firmware)
5. `save` / `load` → dump/restore de todos os parâmetros pra arquivo JSON

protocolo raw HID (32-byte packets):
```
byte 0:   command_id  (0x02 = id_custom_set_value, 0x03 = id_custom_get_value)
byte 1:   channel_id  (0x00 = id_custom_channel)  
byte 2:   value_id    (qual parâmetro: 0x00 = splash_speed, 0x01 = splash_radius, etc.)
byte 3-4: value       (uint16 little-endian, só no set)
bytes 5-31: padding (0x00)
```

### feature: reactive lighting for macros, combos, and system events

iluminação que reage a eventos específicos além do keypress normal:

- **macros**: hook em `process_record_user` — quando uma macro Vial (M0-M31) dispara, flash curto (ex: 200ms) no LED da tecla ou em LEDs designados. cor: magenta (já associada a macros no autocolor).
- **combos**: hook no sistema de combos do QMK (`process_combo_event`) — efeito visual de confirmação quando um combo é ativado.
- **eventos de sistema**: layer ativada/desativada (flash breve nos thumbs), boot completo (arco-íris rápido), USB suspenso/retomado (fade out/in).

reutilizar o sistema de splash wave existente como base, adicionando parâmetros de cor/duração customizáveis (padrão do item 1).

decisões pendentes:
- quais combos disparam efeito? todos ou só os definidos pelo usuário?
- flash nos thumbs na troca de layer pode conflitar com o thumb cycling atual.

### feature: SoundDevice — dynamic HUE from system audio

mudança de HUE dinâmica baseada no áudio do sistema. arquitetura em 3 partes:

1. **daemon host-side** (Python): captura áudio do sistema (PipeWire/PulseAudio), extrai frequência dominante (FFT) e amplitude RMS, envia tuple `(freq_hue, amplitude)` para o keyboard.
2. **protocolo raw HID**: comunicação host→keyboard. QMK já suporta `RAW_ENABLE` — habilitar no `rules.mk` e implementar `raw_hid_receive` no `keymap.c`.
3. **efeito firmware**: modo de animação que mapeia frequência→HUE (roda de cores), amplitude→brightness/saturation. ativável/desativável por keycode ou camada.

parâmetros customizáveis (padrão item 1): sensibilidade de amplitude, faixa de HUE (min/max), smoothing temporal, modo de mistura com o autocolor existente.

complexidade: alta. fases sugeridas:
- (a) habilitar raw HID e validar comunicação host→keyboard com payload dummy
- (b) daemon host mínimo que envia amplitude estática
- (c) FFT + mapeamento HUE completo

### feature: DateTime — dynamic brightness from system time

brilho do LED ajustado dinamicamente baseado na hora do sistema:

- host envia timestamp (epoch) periodicamente via raw HID
- firmware ajusta `rgb_matrix_config.hsv.v` com interpolação suave:
  - 06h-18h: 100% do brilho configurado pelo usuário
  - 18h-22h: rampa descendente (100% → brilho noturno)
  - 22h-06h: brilho noturno reduzido (ex: 30%)
- transições graduais (minutos, não saltos) para não piscar
- **override manual**: se o usuário ajustar brilho via Vial/keycode, respeitar o valor manual por N minutos (ex: 15) antes de voltar ao automático

parâmetros customizáveis (padrão item 1): horários de transição, brilho mínimo noturno, curva de interpolação, timeout do override manual.

complexidade: média. raw HID é o mesmo do item 4 (compartilham infra). o efeito é simples — ajuste de V global, sem mexer em LEDs individuais.

### feature: Pywal integration — system theme colors on the keyboard

cores dinâmicas do esquema do sistema (pywal/wal) refletidas no firmware:

- host (hook pós-pywal ou script standalone) envia paleta de 16 cores para o keyboard via raw HID
- firmware armazena em EEPROM (persiste entre reboots) ou RAM (volátil)
- as cores nomeadas do `[colors]` do TOML (white, yellow, green, blue, red, pink, cyan, grey) são substituídas pelas cores correspondentes do pywal
- alternativa mais simples (fase 1): enviar apenas uma cor de destaque (accent) e derivar as demais por hue shift

parâmetros customizáveis (padrão item 1): quais slots de cor o pywal controla (bitmask), fallback para cores padrão, atualização automática vs manual.

complexidade: média-alta. depende de raw HID (compartilha com itens 4 e 5), EEPROM para persistência, e integração com o sistema de cores do pipeline TOML.

fases sugeridas:
- (a) raw HID + paleta em RAM (volátil, some no reboot) — valida o conceito
- (b) EEPROM + persistência
- (c) integração com o codegen (substituir `[colors]` do TOML dinamicamente)
