// board.h — borne m57 board overrides.
//
// O GENERIC_STM32_F401XC define BOARD_OTG_NOVBUSSENS, que instrui o OTG
// a ignorar VBUS físico e sempre reportar VBUS=presente. Removemos isso
// para que GOTGCTL.BSVLD reflita a tensão real no conector USB — essencial
// para o vbus_present() em m57.c detectar que o half TRRS-only (slave)
// não tem host conectado e fazer early bailout em 3s em vez de 60s.
//
// Padrão: keyboards/tzarc/ghoul/rev1/stm32/board.h

#pragma once

#include_next <board.h>

#ifdef BOARD_OTG_NOVBUSSENS
#    undef BOARD_OTG_NOVBUSSENS
#endif
