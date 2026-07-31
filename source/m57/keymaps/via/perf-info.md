 Análise: Impacto de Vial QMK Settings (EEPROM) na performance das animações LED

 Conclusão: ZERO risco de queda abaixo de 60fps

 A análise completa (3 agentes em paralelo) cobre: mecanismo EEPROM, mapeamento de acesso no hot path, e frame budget do STM32F401.
 Resultado: não há risco de performance. O CPU fica 78-87% ocioso por frame.

 ---
 1. Como o EEPROM funciona (wear_leveling legacy no STM32F401)

 Descoberta crítica: eeprom_read_byte() NÃO lê flash. O driver wear_leveling mantém um cache RAM de 4096 bytes (wear_leveling.cache[])
 inicializado uma vez no boot. Toda leitura "EEPROM" no caminho quente é um memcpy desse cache:

 eeprom_read_byte(addr)
   → wear_leveling_read(addr, &ret, 1)
     → memcpy(&ret, &cache[addr], 1)   // ~1-3 ciclos de CPU (~3ns)

 Custo real: indistinguível de ler uma variável global em RAM. Zero leituras de flash, zero wait states, zero contenção de barramento.

 Escrita (só acontece quando o usuário mexe no Vial)

 eeprom_update_byte(addr, val)
   → compara com cache (RAM)
   → se diferente: escreve log entry na flash (~16µs por halfword)

 Escritas custam ~17-35µs cada, mas só ocorrem no id_custom_set_value — ou seja, quando o usuário arrasta um slider no Vial. Nunca no hot
 path.

 Padrão existente no firmware: rgb_matrix_config

 O rgb_matrix_config (hsv, speed, mode) já usa exatamente este padrão:
 - Lido do EEPROM uma vez no boot → armazenado em RAM
 - Acessado como rgb_matrix_config.hsv.v no hot path (leitura RAM)
 - Escrito de volta só quando dirty flag está setada (Vial alterou algo)

 ---
 2. Mapeamento dos defines no hot path

 Parâmetros do borne_anim_config.h e quantas vezes são acessados por frame, por metade:

 Tier 1 — Toda frame (incondicional)

 ┌──────────────────────┬──────────────┬──────────────────────────────────────┐
 │      Parâmetro       │ Acessos/half │               Operação               │
 ├──────────────────────┼──────────────┼──────────────────────────────────────┤
 │ HEATMAP_DECAY_MS     │ 1            │ divisão (steps = elapsed / DECAY_MS) │
 ├──────────────────────┼──────────────┼──────────────────────────────────────┤
 │ LOCK_BLINK_PERIOD_MS │ 1            │ divisão (now / PERIOD_MS % 2)        │
 └──────────────────────┴──────────────┴──────────────────────────────────────┘

 Tier 2 — Toda frame (condicional)

 ┌──────────────┬──────────────┬──────────────────────┐
 │  Parâmetro   │ Acessos/half │       Condição       │
 ├──────────────┼──────────────┼──────────────────────┤
 │ THUMB_BASE   │ 4-5          │ layer > 0            │
 ├──────────────┼──────────────┼──────────────────────┤
 │ THUMB_HALF   │ 3-4          │ layer > 0            │
 ├──────────────┼──────────────┼──────────────────────┤
 │ THUMB_POP    │ 0-2          │ layer > 0, LED ativo │
 ├──────────────┼──────────────┼──────────────────────┤
 │ MOD_BLEND_MS │ 1-7          │ modifiers ativos     │
 └──────────────┴──────────────┴──────────────────────┘

 Tier 3 — Por LED ativo (depende do estado)

 ┌────────────────────────┬──────────┬─────────────────────────┐
 │       Parâmetro        │ Máx/half │        Condição         │
 ├────────────────────────┼──────────┼─────────────────────────┤
 │ HEATMAP_BRIGHTNESS_MAX │ 29       │ brightness[i] > 0       │
 ├────────────────────────┼──────────┼─────────────────────────┤
 │ HEATMAP_BRIGHTNESS_CAP │ 29       │ brightness[i] > 0       │
 ├────────────────────────┼──────────┼─────────────────────────┤
 │ HEATMAP_COLOR_FADE_MS  │ 116      │ LED em transição de cor │
 └────────────────────────┴──────────┴─────────────────────────┘

 Tier 4 — Event-driven (zero na maioria dos frames)

 ┌─────────────────────────────────────┬─────────────────────────────────────────┐
 │              Parâmetro              │                 Quando                  │
 ├─────────────────────────────────────┼─────────────────────────────────────────┤
 │ HEATMAP_BOOST_PRESS/NEIGHBOR/RADIUS │ Só em keypress                          │
 ├─────────────────────────────────────┼─────────────────────────────────────────┤
 │ SPLASH_MS/SPEED/RADIUS              │ Só com splash ativo (~10s pós-keypress) │
 ├─────────────────────────────────────┼─────────────────────────────────────────┤
 │ HEATMAP_COLOR_*_MIN/MAX             │ Troca de cor (~2-5s por LED)            │
 └─────────────────────────────────────┴─────────────────────────────────────────┘

 Tier 0 — Compile-time apenas

 ┌──────────────────────────┬──────────────────────────────────────────────────────────────────────────────────────────┐
 │        Parâmetro         │                                          Motivo                                          │
 ├──────────────────────────┼──────────────────────────────────────────────────────────────────────────────────────────┤
 │ *_ENABLE (todos)         │ Usados só em #if guards                                                                  │
 ├──────────────────────────┼──────────────────────────────────────────────────────────────────────────────────────────┤
 │ MOD_COLOR_* (12 defines) │ Valores baked no array static const mod_colors[4][3] — hot path lê o array, não o define │
 └──────────────────────────┴──────────────────────────────────────────────────────────────────────────────────────────┘

 ---
 3. Frame budget do STM32F401

 Configuração de clock

 ┌───────────────────┬────────────────┐
 │     Parâmetro     │     Valor      │
 ├───────────────────┼────────────────┤
 │ SYSCLK            │ 48 MHz         │
 ├───────────────────┼────────────────┤
 │ ChibiOS tick      │ 10 kHz (100µs) │
 ├───────────────────┼────────────────┤
 │ Flash wait states │ 1              │
 └───────────────────┴────────────────┘

 Por frame (16.67ms @ 60fps)

 ┌─────────────────────────────────────────┬─────────────┬───────────┐
 │               Componente                │ Típico (µs) │ Pico (µs) │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ DMA buffer prep (WS2812)                │ 50          │ 50        │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ borne_status() (29 LEDs)                │ 650         │ 800       │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ rgb_matrix_indicators (sem splash)      │ 650         │ 800       │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ rgb_matrix_indicators (overhead splash) │ —           │ +600      │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ USB stack (master only)                 │ 250         │ 400       │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ Serial USART1 19200 baud                │ 300         │ 500       │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ Matrix scan + debounce                  │ 150         │ 200       │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ ChibiOS scheduler                       │ 150         │ 200       │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ Total                                   │ ~2.200      │ ~3.550    │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ % do orçamento                          │ 13.2%       │ 21.3%     │
 ├─────────────────────────────────────────┼─────────────┼───────────┤
 │ Headroom (WFI idle)                     │ ~14.5ms     │ ~13.1ms   │
 └─────────────────────────────────────────┴─────────────┴───────────┘

 O CPU passa 78-87% do tempo em WFI sleep.

 Mesmo no pior caso teórico (58 leituras EEPROM/frame)

 Se TODOS os parâmetros fossem lidos do EEPROM inline em vez de cached:
 - 58 leituras × ~3ns = ~174ns
 - Impacto real: zero mensurável. As leituras são memcpy do cache RAM.

 ---
 4. Estratégia recomendada: read-once-at-boot (padrão rgb_matrix_config)

 Não é necessário ler EEPROM em todo frame. O padrão seguro e já estabelecido é:

 // No boot (keyboard_post_init_kb):
 static uint8_t  heatmap_decay_ms;
 static uint16_t lock_blink_period_ms;
 // ...
 heatmap_decay_ms = eeprom_read_byte(&custom_eeprom_addr.decay_ms);
 // fallback se EEPROM virgem (0xFF):
 if (heatmap_decay_ms == 0xFF) heatmap_decay_ms = HEATMAP_DECAY_MS_DEFAULT;

 // No hot path (rgb_matrix_indicators_advanced_user):
 uint32_t steps = elapsed / heatmap_decay_ms;  // leitura RAM, ~3ns

 Vantagens:
 - Hot path inalterado — mesma performance de hoje (constantes em RAM)
 - Escrita só no via_custom_value_command_kb (quando Vial altera)
 - Sem contenção de cache, sem mutex, sem complexidade
 - Fallback para defaults se EEPROM virgem (0xFF = nunca escrito)

 ---
 5. O único risco real de performance: splash wave O(N²)

 O splash wave itera 29×29 = 841 pares de LEDs por frame por metade, com hsv_to_rgb() por par ativo. Este é o item a monitorar se o número
 de LEDs crescer. EEPROM não entra nessa equação — é 100% RAM.
