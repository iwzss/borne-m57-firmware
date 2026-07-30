#include QMK_KEYBOARD_H

#include "quantum.h"

#include "hal_pal.h"
#include "borne_anim_config.h"
#include "anim_eeprom.h"
#ifdef VIA_CUSTOM_LIGHTING_ENABLE
#    include "transactions.h"
#endif
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT(
   //,-------------------------------------------------------.     ,-------------------------------------------------------------.
     KC_ESC,   KC_1,    KC_2,    KC_3,   KC_4,   KC_5,                        KC_6,  KC_7,   KC_8,    KC_9,   KC_0,    KC_BSPC,
  //,-------------------------------------------------------.      ,-------------------------------------------------------------.
     KC_TAB,   KC_Q,    KC_W,    KC_E,   KC_R,   KC_T,  KC_UP,      KC_LEFT,  KC_Y,  KC_U,   KC_I,    KC_O,   KC_P,    KC_LBRC,
  //|--------+--------+--------+--------+--------+--------+----|  |--------+--------+--------+--------+-+--------+-----+----------|
  // home row: plain keys. mods: left bottom Z=sft X=ctrl C=alt V=gui / right bottom M=gui ,=alt .=ctrl thumb3=sft
     KC_CAPS,  KC_A,    KC_S,    KC_D,    KC_F,  KC_G,  KC_DOWN,   KC_RIGHT, KC_H,  KC_J,    KC_K,    KC_L,    KC_SCLN,  KC_ENTER,
  //|--------+--------+--------+--------+--------+--------+----'  `--------+--------+--------+-------+-----------+--------+--------|
      KC_LSFT,  LSFT_T(KC_Z), LCTL_T(KC_X), LALT_T(KC_C), LGUI_T(KC_V),  KC_B,  KC_MUTE,       RGB_MOD,  KC_N,  LGUI_T(KC_M), LALT_T(KC_COMM), LCTL_T(KC_DOT), KC_SLSH, KC_DEL,
  //|--------+--------+-------+-------+---------+--------+-----.  ,--------+--------+--------+--------+--------+--------+--------|
                        KC_LALT,MO(1),  KC_SPC,                        KC_ENT,  MO(2),  LSFT_T(KC_RCTL)
                  //`-----------------------------------------------'  `--------------------------'

  ),

  [1] = LAYOUT(
 //--------------------------------Left Hand-----------------------------------| |--------------------------------Right Hand------------------------------------------------
   //,-------------------------------------------------------.     ,-------------------------------------------------------------.
     KC_ESC,   KC_F1,    KC_F2,    KC_F3,   KC_F4,   KC_F5,                        KC_F6,  KC_F7,   KC_F8,    KC_F9,   KC_F10,    KC_BSPC,
  //,-------------------------------------------------------.      ,-------------------------------------------------------------.
     KC_TAB,   KC_Q,    KC_W,    KC_E,   KC_R,   KC_T,  KC_UP,      KC_LEFT,  KC_Y,  KC_U,   KC_I,    KC_O,   KC_P,    KC_LBRC,
  //|--------+--------+--------+--------+--------+--------+----|  |--------+--------+--------+--------+-+--------+-----+----------|
     KC_CAPS,  KC_A,    KC_S,    KC_D,    KC_F,  KC_G,  KC_DOWN,    KC_RIGHT, KC_H,  KC_J,   KC_K,    KC_L,   KC_SCLN, KC_ENTER, 
  //|--------+--------+--------+--------+--------+--------+----'  `--------+--------+--------+-------+-----------+--------+--------|
     KC_LSFT,  LSFT_T(KC_Z), LCTL_T(KC_X), LALT_T(KC_C), LGUI_T(KC_V),  KC_B,  KC_MUTE,       RGB_MOD,  KC_N,  KC_M,   KC_COMM, KC_DOT, KC_SLSH, KC_DEL,
  //|--------+--------+-------+-------+---------+--------+-----.  ,--------+--------+--------+--------+--------+--------+--------|
                        KC_LCTL,MO(1),  KC_SPC,                     KC_ENT,  MO(2), KC_RCTL
  ),

  [2] = LAYOUT(
   //,-------------------------------------------------------.     ,-------------------------------------------------------------.
     KC_ESC,   KC_1,    KC_2,    KC_3,   KC_4,   KC_5,                        KC_6,  KC_7,   KC_8,    KC_9,   KC_0,    KC_BSPC,
  //,-------------------------------------------------------.      ,-------------------------------------------------------------.
     KC_TAB,   KC_Q,    KC_W,    KC_E,   KC_R,   KC_T,  KC_UP,      KC_LEFT,  KC_Y,  KC_U,   KC_I,    KC_O,   KC_P,    KC_LBRC,
  //|--------+--------+--------+--------+--------+--------+----|  |--------+--------+--------+--------+-+--------+-----+----------|
     KC_CAPS,  KC_A,    KC_S,    KC_D,    KC_F,  KC_G,  KC_DOWN,    KC_RIGHT, KC_H,  KC_J,   KC_K,    KC_L,   KC_SCLN, KC_ENTER, 
  //|--------+--------+--------+--------+--------+--------+----'  `--------+--------+--------+-------+-----------+--------+--------|
     KC_LSFT,  LSFT_T(KC_Z), LCTL_T(KC_X), LALT_T(KC_C), LGUI_T(KC_V),  KC_B,  KC_MUTE,       RGB_MOD,  KC_N,  KC_M,   KC_COMM, KC_DOT, KC_SLSH, KC_DEL,
  //|--------+--------+-------+-------+---------+--------+-----.  ,--------+--------+--------+--------+--------+--------+--------|
                          KC_LCTL,MO(1),  KC_SPC,                   KC_ENT,  MO(2), KC_RCTL
  ),

  [3] = LAYOUT(
    //,-------------------------------------------------------.     ,-------------------------------------------------------------.
     KC_ESC,   KC_1,    KC_2,    KC_3,   KC_4,   KC_5,                        KC_6,  KC_7,   KC_8,    KC_9,   KC_0,    KC_BSPC,
  //,-------------------------------------------------------.      ,-------------------------------------------------------------.
     KC_TAB,   KC_Q,    KC_W,    KC_E,   KC_R,   KC_T,  KC_UP,      KC_LEFT,  KC_Y,  KC_U,   KC_I,    KC_O,   KC_P,    KC_LBRC,
  //|--------+--------+--------+--------+--------+--------+----|  |--------+--------+--------+--------+-+--------+-----+----------|
     KC_CAPS,  KC_A,    KC_S,    KC_D,    KC_F,  KC_G,  KC_DOWN,    KC_RIGHT, KC_H,  KC_J,   KC_K,    KC_L,   KC_SCLN, KC_ENTER, 
  //|--------+--------+--------+--------+--------+--------+----'  `--------+--------+--------+-------+-----------+--------+--------|
     KC_LSFT,  LSFT_T(KC_Z), LCTL_T(KC_X), LALT_T(KC_C), LGUI_T(KC_V),  KC_B,  KC_MUTE,       RGB_MOD,  KC_N,  KC_M,   KC_COMM, KC_DOT, KC_SLSH, KC_DEL,
  //|--------+--------+-------+-------+---------+--------+-----.  ,--------+--------+--------+--------+--------+--------+--------|
                      KC_LCTL,MO(1),  KC_SPC,                        KC_ENT,  MO(2),  KC_RCTL
                    //`--------------------------'  `--------------------------'
  )
};

#if defined(CHORDAL_HOLD)
// handedness map for CHORDAL_HOLD - same shape as LAYOUT macro in m57.h.
// 'L' = left half, 'R' = right half. used to instantly resolve mod-tap holds
// when the next key is on the opposite hand.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
    'L','L','L','L','L','L',                  'R','R','R','R','R','R',
    'L','L','L','L','L','L','L',      'R','R','R','R','R','R','R',
    'L','L','L','L','L','L','L',      'R','R','R','R','R','R','R',
    'L','L','L','L','L','L','L',      'R','R','R','R','R','R','R',
                'L','L','L',                'R','R','R'
);
#endif

#if defined(ENCODER_MAP_ENABLE)
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [0] =   { ENCODER_CCW_CW(KC_RIGHT, KC_LEFT),          ENCODER_CCW_CW(KC_VOLD, KC_VOLU)  },
    [1] =   { ENCODER_CCW_CW(RGB_HUD, RGB_HUI),           ENCODER_CCW_CW(RGB_SAD, RGB_SAI)  },
    [2] =   { ENCODER_CCW_CW(RGB_VAD, RGB_VAI),           ENCODER_CCW_CW(RGB_SPD, RGB_SPI)  },
    [3] =   { ENCODER_CCW_CW(RGB_RMOD, RGB_MOD),          ENCODER_CCW_CW(KC_RIGHT, KC_LEFT) },
    //                  Encoder 1                                     Encoder 2
};
#endif

// LED index -> (row, col). inverse of g_led_config.matrix_co in m57.c.
// MUST be kept in sync: if the LED chain order changes in m57.c, update this too
// or led_effective_keycode() and the splash wave distance math will silently break.
static const uint8_t led_matrix[58][2] = {
    {0,0}, {0,1}, {0,2}, {0,3}, {0,4}, {0,5},
    {1,0}, {1,1}, {1,2}, {1,3}, {1,4}, {1,5}, {1,6},
    {2,0}, {2,1}, {2,2}, {2,3}, {2,4}, {2,5}, {2,6},
    {3,0}, {3,1}, {3,2}, {3,3}, {3,4}, {3,5},
    {4,3}, {4,4}, {4,5},
    {5,1}, {5,2}, {5,3}, {5,4}, {5,5}, {5,6},
    {6,0}, {6,1}, {6,2}, {6,3}, {6,4}, {6,5}, {6,6},
    {7,0}, {7,1}, {7,2}, {7,3}, {7,4}, {7,5}, {7,6},
    {8,1}, {8,2}, {8,3}, {8,4}, {8,5}, {8,6},
    {9,1}, {9,2}, {9,3},
};

static const uint8_t thumb_leds[6] = {26, 27, 28, 55, 56, 57};

static const uint8_t mod_colors[4][3] = {
    {MOD_COLOR_CTRL_R,  MOD_COLOR_CTRL_G,  MOD_COLOR_CTRL_B },
    {MOD_COLOR_SHIFT_R, MOD_COLOR_SHIFT_G, MOD_COLOR_SHIFT_B},
    {MOD_COLOR_ALT_R,   MOD_COLOR_ALT_G,   MOD_COLOR_ALT_B  },
    {MOD_COLOR_GUI_R,   MOD_COLOR_GUI_G,   MOD_COLOR_GUI_B  },
};

static const uint8_t layer_colors[11][3] = {
    {0,   0,   0  },
    {0,   204, 255},
    {0,   204, 153},
    {51,  204, 51 },
    {136, 204, 0  },
    {204, 204, 0  },
    {204, 153, 0  },
    {204, 102, 0  },
    {204, 68,  0  },
    {204, 17,  0  },
    {221, 0,   68 },
};

#if HEATMAP_ENABLE
static const uint8_t palette_h[HEATMAP_PALETTE_SZ] = {
      0,  2,  4,  7,  9, 11, 14, 16, 18, 20, 23, 25, 27, 29, 32, 34,
     36, 39, 41, 43, 45, 48, 50, 52, 55, 57, 59, 61, 64, 66, 68, 70,
     73, 75, 77, 80, 82, 84, 86, 89, 91, 93, 96, 98,100,102,105,107,
    109,111,114,116,118,121,123,125,127,130,132,134,136,139,141,143,
    146,148,150,152,155,157,159,162,164,166,168,171,173,175,177,180,
    182,184,187,189,191,193,196,198,200,203,205,207,209,212,214,216,
    218,221,223,225,228,230,232,234,237,239,241,243,246,248,250,253,
};
#endif // HEATMAP_ENABLE

#if SPLASH_ENABLE
static uint32_t splash_time[58];
static uint8_t  splash_hue[58];
#endif

#if HEATMAP_ENABLE
static uint8_t  color_cur[58][3];
static uint8_t  color_prev[58][3];
static uint8_t  color_targ[58][3];
static uint32_t color_start[58];
static uint32_t color_next[58];
static uint32_t anim_rng = 12345;
#endif

#if HEATMAP_ENABLE || SPLASH_ENABLE
static uint16_t brightness[58];
static uint32_t decay_timer;
static matrix_row_t prev_matrix[MATRIX_ROWS];
#endif

#if MOD_INDICATORS_ENABLE
static uint8_t  blend_fr, blend_fg, blend_fb;
static uint8_t  blend_tr, blend_tg, blend_tb;
static uint32_t blend_start;
static uint8_t  prev_mod_count;
#endif

// Returns the effective keycode at a given LED's matrix position, walking
// active layers from highest to lowest and resolving transparency. Uses
// keymap_key_to_keycode (static flash keymap) which is identical on both
// halves, not dynamic_keymap_get_keycode (per-half EEPROM) which is only
// correct on the master half after a Vial write — the slave's EEPROM is
// not synced (see config.h note at RGB_MATRIX_SPLIT).
static uint16_t led_effective_keycode(uint8_t led) {
    uint8_t row = led_matrix[led][0], col = led_matrix[led][1];
    keypos_t key = {.col = col, .row = row};
    layer_state_t active = layer_state | default_layer_state;
    for (int8_t l = MAX_LAYER - 1; l >= 0; l--) {
        if (active & ((layer_state_t)1 << l)) {
            uint16_t kc = keymap_key_to_keycode(l, key);
            if (kc != KC_TRANSPARENT && kc != KC_NO) return kc;
        }
    }
    return keymap_key_to_keycode(0, key);
}

static uint8_t kc_mod_bits(uint16_t kc) {
    if (IS_QK_MOD_TAP(kc)) return (kc >> 8) & 0x0F;
    return 0;
}


#if THUMB_CYCLING_ENABLE
static int8_t   thumb_cur = -1;
static uint32_t thumb_start;
static uint32_t thumb_rng = 12345;

static void thumb_pick_next(uint8_t led_min, uint8_t led_max) {
    int8_t prev = thumb_cur;
    uint8_t tries = 0;
    for (;;) {
        thumb_rng = thumb_rng * 1103515245 + 12345;
        uint8_t idx = ((thumb_rng >> 16) & 0xFF) % 6;
        int8_t next = thumb_leds[idx];
        if (next != prev && next >= 0 && (uint8_t)next >= led_min && (uint8_t)next < led_max) {
            thumb_cur = next;
            break;
        }
        if (++tries >= 20) {
            for (uint8_t j = 0; j < 6; j++) {
                uint8_t led = thumb_leds[j];
                if (led >= led_min && led < led_max && (int8_t)led != prev) {
                    thumb_cur = (int8_t)led;
                    break;
                }
            }
            if (thumb_cur == prev) thumb_cur = led_min;
            break;
        }
    }
    thumb_start = g_rgb_timer - (g_anim.thumb_half / 8);
}

static uint8_t thumb_brightness(uint8_t led, uint8_t layer) {
    if (layer == 0 || thumb_cur < 0) return 0;
    if (led == thumb_cur) {
        uint32_t t = g_rgb_timer - thumb_start;
        if (t < g_anim.thumb_half)
            return g_anim.thumb_base + (uint32_t)(g_anim.thumb_pop - g_anim.thumb_base) * t / g_anim.thumb_half;
        if (t < g_anim.thumb_half * 2)
            return g_anim.thumb_pop - (uint32_t)(g_anim.thumb_pop - g_anim.thumb_base) * (t - g_anim.thumb_half) / g_anim.thumb_half;
        return g_anim.thumb_base;
    }
    return g_anim.thumb_base;
}
#endif // THUMB_CYCLING_ENABLE

#if HEATMAP_ENABLE || SPLASH_ENABLE
static void boost_add(uint8_t led, uint16_t a) {
    if (led < 58) {
        uint32_t n = (uint32_t)brightness[led] + a;
        brightness[led] = n > UINT16_MAX ? UINT16_MAX : (uint16_t)n;
    }
}
#endif // HEATMAP_ENABLE || SPLASH_ENABLE

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    // envia g_anim para o slave uma vez no boot (o transporte serial já
    // está ativo quando o primeiro frame RGB renderiza)
    static bool anim_synced = false;
    if (!anim_synced && is_keyboard_master()) {
#ifdef VIA_CUSTOM_LIGHTING_ENABLE
        transaction_rpc_send(RPC_ID_ANIM_SYNC, sizeof(g_anim), &g_anim);
#endif
        anim_synced = true;
    }

    uint8_t held  = get_mods() | get_oneshot_mods();
    uint8_t layer = get_highest_layer(layer_state);
    uint32_t now = g_rgb_timer;

#if HEATMAP_ENABLE || SPLASH_ENABLE
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        matrix_row_t cur = matrix_get_row(row);
        matrix_row_t chg = cur ^ prev_matrix[row];
        prev_matrix[row] = cur;
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            if (!(chg & (1u << col)) || !(cur & (1u << col))) continue;
            uint8_t led = g_led_config.matrix_co[row][col];
            if (led >= 58) continue;
#if SPLASH_ENABLE
            splash_time[led] = now;
            splash_hue[led] = now >> 8;
#endif
#if HEATMAP_ENABLE
            boost_add(led, HEATMAP_BOOST_PRESS);
            for (int8_t dr = -HEATMAP_RADIUS; dr <= HEATMAP_RADIUS; dr++) {
                for (int8_t dc = -HEATMAP_RADIUS; dc <= HEATMAP_RADIUS; dc++) {
                    if (!dr && !dc) continue;
                    int8_t nr = (int8_t)row + dr, nc = (int8_t)col + dc;
                    if (nr < 0 || nr >= MATRIX_ROWS || nc < 0 || nc >= MATRIX_COLS) continue;
                    uint8_t nl = g_led_config.matrix_co[nr][nc];
                    if (nl < 58) boost_add(nl, HEATMAP_BOOST_NEIGHBOR);
                }
            }
#endif
        }
    }

    {
        uint32_t elapsed = now - decay_timer;
        uint32_t steps  = elapsed / g_anim.heatmap_decay_ms;
        if (steps) {
            for (uint8_t i = 0; i < 58; i++) {
                if (brightness[i] > steps)
                    brightness[i] -= steps;
                else
                    brightness[i] = 0;
            }
            decay_timer = now;
        }
    }
#endif // HEATMAP_ENABLE || SPLASH_ENABLE

#if HEATMAP_ENABLE
    for (uint8_t i = 0; i < 58; i++) {
        if (color_next[i] && (int32_t)(now - color_next[i]) < 0) continue;
        color_prev[i][0] = color_cur[i][0];
        color_prev[i][1] = color_cur[i][1];
        color_prev[i][2] = color_cur[i][2];
        anim_rng = anim_rng * 1103515245 + 12345;
        uint8_t idx = ((anim_rng >> 16) & 0xFF) % HEATMAP_PALETTE_SZ;
        HSV hsv = {palette_h[idx], 255, 255};
        RGB rgb = hsv_to_rgb(hsv);
        color_targ[i][0] = rgb.r;
        color_targ[i][1] = rgb.g;
        color_targ[i][2] = rgb.b;
        anim_rng = anim_rng * 1103515245 + 12345;
        if (!color_next[i])
            color_next[i] = now + HEATMAP_COLOR_FIRST_MIN
                          + ((anim_rng >> 8) & 0xFFFF) % (HEATMAP_COLOR_FIRST_MAX - HEATMAP_COLOR_FIRST_MIN);
        else {
            uint16_t p = HEATMAP_COLOR_NEXT_MIN
                       + ((anim_rng >> 8) & 0xFFFF) % (HEATMAP_COLOR_NEXT_MAX - HEATMAP_COLOR_NEXT_MIN);
            color_next[i] = now + p;
        }
        color_start[i] = now;
    }

    for (uint8_t i = led_min; i < led_max; i++) {
        if (!brightness[i]) continue;
        uint32_t e = now - color_start[i];
        uint8_t r, g, b;
        if (e >= HEATMAP_COLOR_FADE_MS) {
            r = color_targ[i][0]; g = color_targ[i][1]; b = color_targ[i][2];
        } else {
            int16_t dr = (int16_t)color_targ[i][0] - (int16_t)color_prev[i][0];
            int16_t dg = (int16_t)color_targ[i][1] - (int16_t)color_prev[i][1];
            int16_t db = (int16_t)color_targ[i][2] - (int16_t)color_prev[i][2];
            r = (uint8_t)((int16_t)color_prev[i][0] + (int16_t)((int32_t)dr * (int32_t)e / HEATMAP_COLOR_FADE_MS));
            g = (uint8_t)((int16_t)color_prev[i][1] + (int16_t)((int32_t)dg * (int32_t)e / HEATMAP_COLOR_FADE_MS));
            b = (uint8_t)((int16_t)color_prev[i][2] + (int16_t)((int32_t)db * (int32_t)e / HEATMAP_COLOR_FADE_MS));
        }
        color_cur[i][0] = r; color_cur[i][1] = g; color_cur[i][2] = b;
        uint16_t a = (uint32_t)brightness[i] * 255 / HEATMAP_BRIGHTNESS_MAX;
        if (a > g_anim.heatmap_brightness_cap) a = g_anim.heatmap_brightness_cap;
        rgb_matrix_set_color(i, (uint16_t)r * a / 255,
                                (uint16_t)g * a / 255,
                                (uint16_t)b * a / 255);
    }
#endif // HEATMAP_ENABLE

#if THUMB_CYCLING_ENABLE
    if (layer > 0 && layer <= 10) {
        if (thumb_cur < 0) thumb_pick_next(led_min, led_max);
        else {
            uint32_t t = now - thumb_start;
            if (t >= g_anim.thumb_half * 2)
                thumb_pick_next(led_min, led_max);
        }
        const uint8_t *lc = layer_colors[layer];
        for (uint8_t j = 0; j < 6; j++) {
            uint8_t led = thumb_leds[j];
            if (led < led_min || led >= led_max) continue;
            uint8_t br = thumb_brightness(led, layer);
            if (br)
                rgb_matrix_set_color(led, (uint16_t)lc[0] * br / 255,
                                          (uint16_t)lc[1] * br / 255,
                                          (uint16_t)lc[2] * br / 255);
        }
    }
#endif // THUMB_CYCLING_ENABLE

#if MOD_INDICATORS_ENABLE
    uint16_t sr = 0, sg = 0, sb = 0;
    uint8_t  mc = 0;
    for (uint8_t b = 0; b < 4; b++) {
        if (held & (1 << b)) {
            sr += mod_colors[b][0]; sg += mod_colors[b][1]; sb += mod_colors[b][2];
            mc++;
        }
    }

    uint8_t tr, tg, tb;
    if (mc == 0) {
        tr = tg = tb = 0;
    } else if (mc == 4) {
        tr = tg = tb = 255;
    } else {
        tr = sr / mc; tg = sg / mc; tb = sb / mc;
    }

    if (mc == 0) {
        blend_fr = blend_fg = blend_fb = 0;
        blend_tr = blend_tg = blend_tb = 0;
    } else if (prev_mod_count == 0) {
        blend_fr = blend_tr = tr;
        blend_fg = blend_tg = tg;
        blend_fb = blend_tb = tb;
        blend_start = now;
    } else if (tr != blend_tr || tg != blend_tg || tb != blend_tb) {
        uint32_t elapsed = now - blend_start;
        if (elapsed < g_anim.mod_blend_ms) {
            blend_fr = blend_fr + (uint16_t)(blend_tr - blend_fr) * elapsed / g_anim.mod_blend_ms;
            blend_fg = blend_fg + (uint16_t)(blend_tg - blend_fg) * elapsed / g_anim.mod_blend_ms;
            blend_fb = blend_fb + (uint16_t)(blend_tb - blend_fb) * elapsed / g_anim.mod_blend_ms;
        } else {
            blend_fr = blend_tr; blend_fg = blend_tg; blend_fb = blend_tb;
        }
        blend_tr = tr; blend_tg = tg; blend_tb = tb;
        blend_start = now;
    }
    prev_mod_count = mc;

    if (mc > 0) {
        uint32_t elapsed = now - blend_start;
        uint8_t cr, cg, cb;
        if (elapsed >= g_anim.mod_blend_ms) {
            cr = blend_tr; cg = blend_tg; cb = blend_tb;
        } else {
            cr = blend_fr + (uint16_t)(blend_tr - blend_fr) * elapsed / g_anim.mod_blend_ms;
            cg = blend_fg + (uint16_t)(blend_tg - blend_fg) * elapsed / g_anim.mod_blend_ms;
            cb = blend_fb + (uint16_t)(blend_tb - blend_fb) * elapsed / g_anim.mod_blend_ms;
        }
        for (uint8_t i = led_min; i < led_max; i++) {
            uint8_t bits = kc_mod_bits(led_effective_keycode(i));
            if (bits & held)
                rgb_matrix_set_color(i, cr, cg, cb);
            else if (bits) {
                for (uint8_t b = 0; b < 4; b++) {
                    if (bits & (1 << b)) {
                        rgb_matrix_set_color(i, mod_colors[b][0] / 33,
                                                mod_colors[b][1] / 33,
                                                mod_colors[b][2] / 33);
                        break;
                    }
                }
            }
        }
    }
#endif // MOD_INDICATORS_ENABLE

#if SPLASH_ENABLE
    for (uint8_t i = led_min; i < led_max; i++) {
        uint16_t r = 0, g = 0, b = 0;
        for (uint8_t k = led_min; k < led_max; k++) {
            if (!splash_time[k]) continue;
            uint32_t et = now - splash_time[k];
            if (et >= g_anim.splash_ms) { splash_time[k] = 0; continue; }
            int16_t dr = (int16_t)led_matrix[i][0] - (int16_t)led_matrix[k][0];
            int16_t dc = (int16_t)led_matrix[i][1] - (int16_t)led_matrix[k][1];
            if (dr < 0) dr = -dr;
            if (dc < 0) dc = -dc;
            int16_t dist = (dr > dc) ? dr + dc / 2 : dc + dr / 2;
            int16_t wave = (int32_t)et * g_anim.splash_speed / 1000;
            int16_t d = dist - wave;
            if (d >= 0 && d < g_anim.splash_radius) {
                int16_t a = 64 - (int16_t)d * 16;
                if (a <= 0) continue;
                a = (int32_t)a * (int32_t)(g_anim.splash_ms - et) / g_anim.splash_ms;
                if (!a) continue;
                HSV hsv = {splash_hue[k], 255, (uint8_t)a};
                RGB rgb = hsv_to_rgb(hsv);
                r += rgb.r; g += rgb.g; b += rgb.b;
            }
        }
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (b > 255) b = 255;
        if (r || g || b) rgb_matrix_set_color(i, r, g, b);
    }
#endif // SPLASH_ENABLE

#if LOCK_BLINK_ENABLE
    {
        led_t led_state = host_keyboard_led_state();
        bool blink_on = ((now / g_anim.lock_blink_period_ms) % 2) == 0;

        if (led_state.caps_lock) {
            uint8_t led = CAPS_LOCK_BLINK_LED;
            if (led >= led_min && led < led_max) {
                if (blink_on) {
                    rgb_matrix_set_color(led, CAPS_LOCK_BLINK_R, CAPS_LOCK_BLINK_G, CAPS_LOCK_BLINK_B);
                } else {
                    rgb_matrix_set_color(led, 0, 0, 0);
                }
            }
        }

        if (led_state.num_lock) {
            uint8_t led = NUM_LOCK_BLINK_LED;
            if (led >= led_min && led < led_max) {
                if (blink_on) {
                    rgb_matrix_set_color(led, NUM_LOCK_BLINK_R, NUM_LOCK_BLINK_G, NUM_LOCK_BLINK_B);
                } else {
                    rgb_matrix_set_color(led, 0, 0, 0);
                }
            }
        }
    }
#endif // LOCK_BLINK_ENABLE

    return false;
}

// ============================================================================
// VIA custom value handler — expõe g_anim para o script host-side
// ============================================================================
// Protocolo (32-byte raw HID packet):
//   data[0] = command_id (0x07 set, 0x08 get, 0x09 save)
//   data[1] = channel_id (0x00 = id_custom_channel)
//   data[2] = value_id  (anim_value_id)
//   data[3+] = value_data (little-endian, 1-2 bytes)
//
// raw_hid_send é chamado automaticamente por via.c após o retorno.

#ifdef VIA_CUSTOM_LIGHTING_ENABLE

// slave-side RPC handler: recebe g_anim do master e aplica localmente
static void anim_sync_slave_handler(uint8_t m2s_size, const void *m2s_buf,
                                     uint8_t t2i_size, void *t2i_buf) {
    if (m2s_size == sizeof(g_anim)) {
        memcpy(&g_anim, m2s_buf, sizeof(g_anim));
        eeconfig_update_kb_datablock(&g_anim, 0, sizeof(g_anim));
    }
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(RPC_ID_ANIM_SYNC, anim_sync_slave_handler);
}

void raw_hid_receive_kb(uint8_t *data, uint8_t length) {
    uint8_t command_id  = data[0];
    uint8_t channel_id  = data[1];
    uint8_t value_id    = data[2];
    uint8_t *value_data = &data[3];

    if (channel_id == id_custom_channel) {
        switch (command_id) {
            case id_custom_set_value:  // 0x07
                anim_config_set(value_id, value_data);
                // forward para o slave (master-only; slave ignora)
                if (is_keyboard_master()) {
                    transaction_rpc_send(RPC_ID_ANIM_SYNC, sizeof(g_anim), &g_anim);
                }
                break;
            case id_custom_get_value:  // 0x08
                anim_config_get(value_id, value_data);
                break;
            case id_custom_save:       // 0x09
                // salvamento é per-field em anim_config_set
                break;
            default:
                data[0] = id_unhandled; // 0xFF
                break;
        }
    }
}

#endif // VIA_CUSTOM_LIGHTING_ENABLE
