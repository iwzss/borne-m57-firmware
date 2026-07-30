// anim_eeprom.h — runtime EEPROM-backed animation parameters.
//
// g_anim é carregado do EEPROM uma vez no boot (keyboard_post_init_kb)
// e acessado no hot path como leitura RAM (~3ns). Escritas só ocorrem
// quando o script host-side envia um comando VIA custom value set.
//
// Os defaults de fábrica vêm dos #defines em borne_anim_config.h e são
// usados quando o EEPROM está virgem (primeiro boot ou reset).

#pragma once

#include "borne_anim_config.h"

// runtime state — inicializado no boot, acessado no hot path
extern anim_config_t g_anim;

// carrega g_anim do EEPROM. se EEPROM virgem (0xFF), inicializa com defaults.
void anim_config_load(void);

// escreve um parâmetro em g_anim + persiste no EEPROM.
// value_data: buffer com o valor binário (uint8 ou uint16 little-endian).
void anim_config_set(uint8_t value_id, uint8_t *value_data);

// lê um parâmetro de g_anim e escreve em value_data.
void anim_config_get(uint8_t value_id, uint8_t *value_data);
