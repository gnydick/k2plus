/* prtouch_tick_intv_ms @ 00010020 */

/* WARNING: Unknown calling convention */

uint32_t prtouch_tick_intv_ms(uint32_t last_tick,uint32_t now_tick)

{
  if (last_tick < now_tick) {
    now_tick = now_tick - last_tick;
  }
  return now_tick;
}

