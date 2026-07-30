// anim_eeprom.c — implementação do load/set/get para parâmetros EEPROM.
//
// Protocolo VIA custom value:
//   data[0] = command_id (0x07 set, 0x08 get, 0x09 save)
//   data[1] = channel_id (0x00 = id_custom_channel)
//   data[2] = value_id  (anim_value_id)
//   data[3+] = value_data (little-endian)

#include "quantum.h"
#include "anim_eeprom.h"

// ============================================================================
// runtime state
// ============================================================================

anim_config_t g_anim;

// ============================================================================
// defaults de fábrica (espelham os #defines do borne_anim_config.h)
// ============================================================================

static const anim_config_t ANIM_DEFAULTS = {
    .magic                  = ANIM_CONFIG_MAGIC,
    .splash_speed           = SPLASH_SPEED,
    .splash_ms              = SPLASH_MS,
    .splash_radius          = SPLASH_RADIUS,
    .thumb_pop              = THUMB_POP,
    .thumb_base             = THUMB_BASE,
    .thumb_half             = THUMB_HALF,
    .heatmap_decay_ms       = HEATMAP_DECAY_MS,
    .heatmap_brightness_cap = HEATMAP_BRIGHTNESS_CAP,
    .mod_blend_ms           = MOD_BLEND_MS,
    .lock_blink_period_ms   = LOCK_BLINK_PERIOD_MS,
    ._reserved              = {0},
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
// helpers: pack/unpack uint16 little-endian
// ============================================================================

static inline uint16_t rd16(const uint8_t *p) {
    return p[0] | ((uint16_t)p[1] << 8);
}
static inline void wr16(uint8_t *p, uint16_t v) {
    p[0] = v & 0xFF;
    p[1] = (v >> 8) & 0xFF;
}

// ============================================================================
// set — chamado por raw_hid_receive_kb() no comando id_custom_set_value
// ============================================================================

void anim_config_set(uint8_t value_id, uint8_t *value_data) {
    switch (value_id) {
        // splash wave
        case ANIM_ID_SPLASH_SPEED:
            g_anim.splash_speed = value_data[0];
            break;
        case ANIM_ID_SPLASH_MS: {
            uint16_t v = rd16(value_data);
            if (v < 100) v = 100;
            g_anim.splash_ms = v;
            break;
        }
        case ANIM_ID_SPLASH_RADIUS:
            if (value_data[0] < 1) break;
            g_anim.splash_radius = value_data[0];
            break;
        // thumb cycling
        case ANIM_ID_THUMB_POP:
            g_anim.thumb_pop = value_data[0];
            break;
        case ANIM_ID_THUMB_BASE:
            g_anim.thumb_base = value_data[0];
            break;
        case ANIM_ID_THUMB_HALF: {
            uint16_t v = rd16(value_data);
            if (v < 50) v = 50;
            g_anim.thumb_half = v;
            break;
        }
        // heatmap
        case ANIM_ID_HEATMAP_DECAY_MS: {
            uint16_t v = rd16(value_data);
            if (v < 1) v = 1;
            g_anim.heatmap_decay_ms = v;
            break;
        }
        case ANIM_ID_HEATMAP_BRIGHTNESS_CAP:
            g_anim.heatmap_brightness_cap = value_data[0];
            break;
        // mod indicators
        case ANIM_ID_MOD_BLEND_MS: {
            uint16_t v = rd16(value_data);
            if (v < 10) v = 10;
            g_anim.mod_blend_ms = v;
            break;
        }
        // lock blink
        case ANIM_ID_LOCK_BLINK_PERIOD_MS: {
            uint16_t v = rd16(value_data);
            if (v < 200) v = 200;
            g_anim.lock_blink_period_ms = v;
            break;
        }
        default:
            return;
    }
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
        case ANIM_ID_SPLASH_MS:
            wr16(value_data, g_anim.splash_ms);
            break;
        case ANIM_ID_SPLASH_RADIUS:
            value_data[0] = g_anim.splash_radius;
            break;
        case ANIM_ID_THUMB_POP:
            value_data[0] = g_anim.thumb_pop;
            break;
        case ANIM_ID_THUMB_BASE:
            value_data[0] = g_anim.thumb_base;
            break;
        case ANIM_ID_THUMB_HALF:
            wr16(value_data, g_anim.thumb_half);
            break;
        case ANIM_ID_HEATMAP_DECAY_MS:
            wr16(value_data, g_anim.heatmap_decay_ms);
            break;
        case ANIM_ID_HEATMAP_BRIGHTNESS_CAP:
            value_data[0] = g_anim.heatmap_brightness_cap;
            break;
        case ANIM_ID_MOD_BLEND_MS:
            wr16(value_data, g_anim.mod_blend_ms);
            break;
        case ANIM_ID_LOCK_BLINK_PERIOD_MS:
            wr16(value_data, g_anim.lock_blink_period_ms);
            break;
        default:
            value_data[0] = 0;
            break;
    }
}
