// borne_anim_config.h — hub de configuração manual das animações LED.
//
// Edite este arquivo antes de dar build para ajustar parâmetros de timing,
// brilho, cores e toggles on/off de cada animação. As animações que já
// rodam podem ser controladas via Vial (hue/sat/val/speed/mode globais);
// este arquivo cobre os parâmetros firmware-side que o Vial não expõe.
//
// Convenção para features futuras: toda feature nova de animação deve
// expor seus parâmetros aqui como #define documentados, nunca hardcoded.
//
// Ordem das seções:
//   1. Heatmap (acúmulo de calor + ciclo de cores aleatórias)
//   2. Splash wave (anel de cor expansivo no keypress)
//   3. Modifier indicators (highlight por modifier segurado)
//   4. Thumb cycling (polegares piscam com cor da layer)
//   5. Lock blink (Caps Lock e Num Lock piscam quando ativos)
//   6. Features futuras (SoundDevice, DateTime, Pywal, raw HID, etc.)

#pragma once

#include <stdint.h>

// ============================================================================
// 1. HEATMAP — acúmulo de calor por frequência de uso + ciclo de cores
// ============================================================================
// Cada keypress adiciona "calor" (brightness) à tecla e aos vizinhos
// (raio configurável). O calor decai linearmente ao longo do tempo.
// LEDs com calor > 0 ciclam por cores aleatórias da paleta de hue,
// com fade suave entre uma cor e a próxima.
//
// Compartilha o sistema de brightness[] / boost_add() / decay com o
// splash wave — ambos usam o mesmo acumulador e detecção de keypress.

#define HEATMAP_ENABLE            1       // 1=on, 0=off (desliga calor + ciclo de cores)

// --- acúmulo de calor ---
#define HEATMAP_BOOST_PRESS       600     // calor adicionado à tecla pressionada
#define HEATMAP_BOOST_NEIGHBOR    200     // calor adicionado a cada vizinho
#define HEATMAP_RADIUS            1       // raio de vizinhança (Chebyshev: 1 = 3×3)
#define HEATMAP_DECAY_MS          1       // intervalo entre decrementos (ms). cada LED perde 1 por tick

// --- brilho ---
#define HEATMAP_BRIGHTNESS_MAX    122400  // denominador da normalização (brightness * 255 / MAX → alpha)
#define HEATMAP_BRIGHTNESS_CAP    204     // teto do alpha (204/255 = 80%). 255 = 100%, 128 = 50%

// --- ciclo de cores ---
#define HEATMAP_COLOR_FADE_MS     1000    // duração do fade entre uma cor e a próxima (ms)
#define HEATMAP_COLOR_FIRST_MIN   0       // primeira troca: delay mínimo (ms)
#define HEATMAP_COLOR_FIRST_MAX   5000    // primeira troca: delay máximo (ms)
#define HEATMAP_COLOR_NEXT_MIN    2000    // trocas seguintes: intervalo mínimo (ms) — "velocidade de mudança"
#define HEATMAP_COLOR_NEXT_MAX    5001    // trocas seguintes: intervalo máximo (ms) — "velocidade de mudança"
#define HEATMAP_PALETTE_SZ        112     // entradas da paleta de hue (0-253, passo ~2.25)

// ============================================================================
// 2. SPLASH WAVE — anel de cor expansivo no keypress
// ============================================================================
// Quando uma tecla é pressionada, emite um anel colorido que expande por
// distância Manhattan e desaparece ao longo de SPLASH_MS. Independente do
// heatmap — pode ser ligado/desligado separadamente.

#define SPLASH_ENABLE      1       // 1=on, 0=off
#define SPLASH_MS          10000   // duração total da onda (ms)
#define SPLASH_SPEED       6       // velocidade de expansão (unidades de distância/s)
#define SPLASH_RADIUS      4       // espessura do anel (unidades de distância)

// ============================================================================
// 3. MODIFIER INDICATORS — highlight por modifier segurado
// ============================================================================
// Quando um modifier (shift/ctrl/alt/gui) está segurado, os LEDs das teclas
// com mod-tap correspondente acendem na cor do modifier. A cor é blendada
// quando múltiplos modifiers estão ativos simultaneamente.

#define MOD_INDICATORS_ENABLE  1      // 1=on, 0=off
#define MOD_BLEND_MS           150    // transição de blend entre combinações de mod (ms)

// cores por modifier (R, G, B). ordem dos bits QMK: 0=Ctrl, 1=Shift, 2=Alt, 3=Gui
#define MOD_COLOR_CTRL_R       255
#define MOD_COLOR_CTRL_G       0
#define MOD_COLOR_CTRL_B       0
#define MOD_COLOR_SHIFT_R      0
#define MOD_COLOR_SHIFT_G      255
#define MOD_COLOR_SHIFT_B      0
#define MOD_COLOR_ALT_R        0
#define MOD_COLOR_ALT_G        0
#define MOD_COLOR_ALT_B        255
#define MOD_COLOR_GUI_R        255
#define MOD_COLOR_GUI_G        255
#define MOD_COLOR_GUI_B        255

// ============================================================================
// 4. THUMB CYCLING — polegares piscam com cor da layer
// ============================================================================
// Em layers > 0, os 6 LEDs do thumb cluster piscam em sequência pseudo-
// aleatória com a cor da layer atual. Cada LED "popa" até THUMB_POP e
// depois desce até THUMB_BASE, um de cada vez.

#define THUMB_CYCLING_ENABLE  1      // 1=on, 0=off
#define THUMB_BASE            25     // brilho base (0-255) em layers > 0
#define THUMB_POP             160    // brilho de pico do pulso (0-255)
#define THUMB_HALF            500    // meio-ciclo do pulso (ms): sobe em HALF, desce em HALF

// ============================================================================
// 5. LOCK BLINK — Caps Lock e Num Lock piscam quando ativos
// ============================================================================
// Quando Caps Lock ou Num Lock está ativo, o LED configurado pisca on/off
// com período e cor configuráveis. O blink roda DEPOIS dos overrides TOML
// (borne_status.h), então a fase OFF seta (0,0,0) preto explicitamente.
//
// Scroll Lock excluído intencionalmente (deprecated no Linux/Wayland).
//
// LOCK_BLINK_ENABLE=0 restaura o comportamento antigo (verde pulsante
// estático gerenciado pelo TOML em borne_status.h).

#define LOCK_BLINK_ENABLE          1    // 1=on, 0=off

// --- blink timing ---
#define LOCK_BLINK_PERIOD_MS       1000  // meia-fase: 500ms on, 500ms off (ciclo 1s)

// --- Caps Lock indicator ---
#define CAPS_LOCK_BLINK_LED        42   // LED direito, matrix (7,0)
#define CAPS_LOCK_BLINK_R          0
#define CAPS_LOCK_BLINK_G          255  // verde
#define CAPS_LOCK_BLINK_B          0

// --- Num Lock indicator ---
#define NUM_LOCK_BLINK_LED         35   // LED direito, matrix (6,0)
#define NUM_LOCK_BLINK_R           0
#define NUM_LOCK_BLINK_G           0
#define NUM_LOCK_BLINK_B           0

// ============================================================================
// 6. FEATURES FUTURAS (placeholders — TODO: implementar)
// ============================================================================

// --- 6a. SoundDevice: HUE dinâmico baseado no áudio do sistema ---
// Comunicação host→keyboard via raw HID. Daemon host-side captura áudio
// (PipeWire/PulseAudio), extrai frequência dominante (FFT) + amplitude,
// firmware mapeia freq→HUE, amplitude→brightness/saturation.
// TODO: implementar daemon host + raw HID + efeito firmware
#define SOUNDDEVICE_ENABLE            0   // 0=desligado (não implementado)
#define SOUNDDEVICE_HUE_MIN           0   // hue mínimo (0-255)
#define SOUNDDEVICE_HUE_MAX           255 // hue máximo (0-255)
#define SOUNDDEVICE_SENSITIVITY       128 // sensibilidade de amplitude (0-255)
#define SOUNDDEVICE_SMOOTHING         8   // frames de média móvel para suavizar

// --- 6b. DateTime: brilho dinâmico baseado na hora do sistema ---
// Host envia timestamp via raw HID. Firmware ajusta o V global com
// transições suaves. Override manual por N minutos se o usuário mexer
// no brilho via Vial/keycode.
// TODO: implementar raw HID timestamp + ajuste de rgb_matrix_config.hsv.v
#define DATETIME_ENABLE               0   // 0=desligado (não implementado)
#define DATETIME_DAY_START            6   // hora de início do brilho diurno (0-23)
#define DATETIME_NIGHT_START          22  // hora de início do brilho noturno (0-23)
#define DATETIME_NIGHT_BRIGHTNESS     30  // brilho noturno em % (0-100)
#define DATETIME_OVERRIDE_MINUTES     15  // minutos de override após ajuste manual

// --- 6c. Pywal: cores do esquema do sistema no keyboard ---
// Host envia paleta de cores (pywal/wal) via raw HID. Firmware armazena
// em EEPROM e substitui as cores nomeadas do TOML [colors].
// TODO: implementar raw HID + EEPROM + integração com borne_status_gen.py
#define PYWAL_ENABLE                  0   // 0=desligado (não implementado)
#define PYWAL_SLOT_MASK               0xFF // bitmask dos slots de cor controlados (8 bits = 8 cores)
#define PYWAL_FALLBACK_DEFAULT        1   // 1=usar cores padrão do TOML se pywal não enviou

// --- 6d. Raw HID: parâmetros compartilhados do protocolo host→keyboard ---
// Usado por SoundDevice, DateTime, Pywal e futuras integrações host-side.
// VIA_ENABLE já ativa raw HID internamente no QMK — estes defines são
// para o payload customizado acima do protocolo VIA.
// TODO: implementar raw_hid_receive() + protocolo de multiplexação
#define RAWHID_MAGIC                  0xBE // byte mágico para identificar payload próprio
#define RAWHID_PACKET_SIZE            32   // tamanho do pacote raw HID (VIA usa 32)
#define RAWHID_TIMEOUT_MS             2000 // timeout para esperar resposta do host

// --- 6e. Reactive macros/combos: flash visual em eventos especiais ---
// Flash curto nos LEDs quando uma macro Vial dispara, um combo é ativado,
// ou eventos de sistema ocorrem (troca de layer, boot, USB suspend/resume).
// TODO: implementar hooks em process_record_user + process_combo_event
#define REACTIVE_MACROS_ENABLE        0   // 0=desligado (não implementado)
#define REACTIVE_MACRO_FLASH_MS       200 // duração do flash (ms)
#define REACTIVE_MACRO_COLOR_R        255 // cor do flash de macro (magenta)
#define REACTIVE_MACRO_COLOR_G        0
#define REACTIVE_MACRO_COLOR_B        255
#define REACTIVE_COMBO_FLASH_MS       150 // duração do flash de combo (ms)
#define REACTIVE_COMBO_COLOR_R        0   // cor do flash de combo (cyan)
#define REACTIVE_COMBO_COLOR_G        255
#define REACTIVE_COMBO_COLOR_B        255
#define REACTIVE_LAYER_FLASH_MS       100 // duração do flash na troca de layer (ms)

// --- 6f. Scroll lock toggle: firmware-side indicator ---
// Linux/Wayland não reporta scroll lock state → toggle firmware-side
// com user keycode dedicado. Gate user_flag_0 no TOML.
// TODO: implementar keycode + flag global + gate no borne_status_gen.py
#define SCROLL_LOCK_TOGGLE_LED        54  // LED alvo do indicador
#define SCROLL_LOCK_COLOR_R           0   // cor quando ativo (verde)
#define SCROLL_LOCK_COLOR_G           255
#define SCROLL_LOCK_COLOR_B           0

// ============================================================================
// 7. EEPROM-BACKED PARAMETERS — editáveis em runtime via VIA custom values
// ============================================================================
// Estes parâmetros podem ser lidos/escritos em runtime via script host-side
// (scripts/anim-config.py) usando o protocolo VIA raw HID.
//
// Os #defines EXISTENTES (SPLASH_SPEED, THUMB_POP, HEATMAP_DECAY_MS, etc.)
// agora funcionam como DEFAULTS DE FÁBRICA — usados no primeiro boot ou
// após reset de EEPROM. Em operação normal, os valores vêm do struct g_anim
// carregado do EEPROM no boot (anim_eeprom.c).
//
// Extensão: para adicionar um novo parâmetro:
//   1. Adicione o campo no anim_config_t (respeite o alinhamento)
//   2. Adicione um ID no enum anim_value_id
//   3. Adicione o caso no switch do anim_config_set/get
//   4. Troque o #define por g_anim.novo_campo no keymap.c
//   5. Atualize o VALUE_MAP no scripts/anim-config.py
//   6. Aumente VIA_EEPROM_CUSTOM_CONFIG_SIZE em config.h se necessário

#define ANIM_CONFIG_MAGIC 0xA57D  // sentinela: detecta EEPROM virgem/corrompido (bump: +7 campos)

typedef struct PACKED {
    uint16_t magic;                 // offset  0-1: ANIM_CONFIG_MAGIC
    // --- splash wave ---
    uint8_t  splash_speed;          // offset  2:   velocidade de expansão (SPLASH_SPEED)
    uint16_t splash_ms;             // offset  3-4: duração total da onda (SPLASH_MS)
    uint8_t  splash_radius;         // offset  5:   espessura do anel (SPLASH_RADIUS)
    // --- thumb cycling ---
    uint8_t  thumb_pop;             // offset  6:   brilho de pico (THUMB_POP)
    uint8_t  thumb_base;            // offset  7:   brilho base (THUMB_BASE)
    uint16_t thumb_half;            // offset  8-9: meio-ciclo do pulso (THUMB_HALF)
    // --- heatmap ---
    uint16_t heatmap_decay_ms;      // offset 10-11: intervalo entre decrementos (HEATMAP_DECAY_MS)
    uint8_t  heatmap_brightness_cap;// offset 12:   teto do alpha (HEATMAP_BRIGHTNESS_CAP)
    // --- mod indicators ---
    uint16_t mod_blend_ms;          // offset 13-14: transição de blend (MOD_BLEND_MS)
    // --- lock blink ---
    uint16_t lock_blink_period_ms;  // offset 15-16: meia-fase on/off (LOCK_BLINK_PERIOD_MS)
    // --- espaço reservado ---
    uint8_t  _reserved[15];         // offsets 17-31
} anim_config_t;

_Static_assert(sizeof(anim_config_t) == 32, "anim_config_t must be 32 bytes");

// value_id enum — referenciado pelo script host-side e pelo firmware
enum anim_value_id {
    ANIM_ID_SPLASH_SPEED          = 0x01,  // uint8
    ANIM_ID_SPLASH_MS             = 0x02,  // uint16
    ANIM_ID_SPLASH_RADIUS         = 0x03,  // uint8
    ANIM_ID_THUMB_POP             = 0x04,  // uint8
    ANIM_ID_THUMB_BASE            = 0x05,  // uint8
    ANIM_ID_THUMB_HALF            = 0x06,  // uint16
    ANIM_ID_HEATMAP_DECAY_MS      = 0x07,  // uint16
    ANIM_ID_HEATMAP_BRIGHTNESS_CAP = 0x08, // uint8
    ANIM_ID_MOD_BLEND_MS          = 0x09,  // uint16
    ANIM_ID_LOCK_BLINK_PERIOD_MS  = 0x0A,  // uint16
};
