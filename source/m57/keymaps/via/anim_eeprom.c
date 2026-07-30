// anim_eeprom.c — implementação do load/set/get para parâmetros EEPROM.
//
// Protocolo VIA custom value:
//   data[0] = command_id (0x07 set, 0x08 get, 0x09 save)
//   data[1] = channel_id (0x00 = id_custom_channel)
//   data[2] = value_id  (anim_value_id)
//   data[3+] = value_data (little-endian)

#include "anim_eeprom.h"
#include "quantum.h"

// ============================================================================
// runtime state
// ============================================================================

anim_config_t g_anim;

// ============================================================================
// defaults de fábrica (espelham os #defines do borne_anim_config.h)
// ============================================================================

static const anim_config_t ANIM_DEFAULTS = {
    .magic            = ANIM_CONFIG_MAGIC,
    .splash_speed     = SPLASH_SPEED,
    .thumb_pop        = THUMB_POP,
    .heatmap_decay_ms = HEATMAP_DECAY_MS,
    ._reserved        = {0},
};

// ============================================================================
// load — chamado uma vez no boot por keyboard_post_init_kb()
// ============================================================================

void anim_config_load(void) {
    eeconfig_read_kb_datablock(&g_anim, 0, sizeof(g_anim));

    // magic sentinel: detecta EEPROM virgem (0x0000 no wear_leveling legacy,
    // que complementa flash apagada), dados corrompidos, ou layout antigo.
    if (g_anim.magic != ANIM_CONFIG_MAGIC) {
        g_anim = ANIM_DEFAULTS;
        eeconfig_update_kb_datablock(&g_anim, 0, sizeof(g_anim));
    }
}

// ============================================================================
// set — chamado por raw_hid_receive_kb() no comando id_custom_set_value
// ============================================================================

void anim_config_set(uint8_t value_id, uint8_t *value_data) {
    switch (value_id) {
        case ANIM_ID_SPLASH_SPEED:
            g_anim.splash_speed = value_data[0];
            break;

        case ANIM_ID_THUMB_POP:
            g_anim.thumb_pop = value_data[0];
            break;

        case ANIM_ID_HEATMAP_DECAY_MS: {
            uint16_t val = value_data[0] | ((uint16_t)value_data[1] << 8);
            if (val < 1) val = 1; // clamp: divisão por zero não permitida
            g_anim.heatmap_decay_ms = val;
            break;
        }

        default:
            return; // value_id desconhecido — não persiste
    }

    // persiste o struct inteiro no EEPROM
    eeconfig_update_kb_datablock(&g_anim, 0, sizeof(g_anim));
}

// ============================================================================
// get — chamado por raw_hid_receive_kb() no comando id_custom_get_value
// ============================================================================

void anim_config_get(uint8_t value_id, uint8_t *value_data) {
    switch (value_id) {
        case ANIM_ID_SPLASH_SPEED:
            value_data[0] = g_anim.splash_speed;
            break;

        case ANIM_ID_THUMB_POP:
            value_data[0] = g_anim.thumb_pop;
            break;

        case ANIM_ID_HEATMAP_DECAY_MS:
            value_data[0] = g_anim.heatmap_decay_ms & 0xFF;
            value_data[1] = (g_anim.heatmap_decay_ms >> 8) & 0xFF;
            break;

        default:
            value_data[0] = 0;
            break;
    }
}
