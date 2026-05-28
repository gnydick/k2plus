/* prtouch_ck_delay @ 00010000 */

/* WARNING: Unknown calling convention */

uint8_t prtouch_ck_delay(syst_dly *dly,uint32_t dly_tick)

{
  uint8_t uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = timer_read_time();
  uVar3 = uVar2;
  if (dly->last_tick < uVar2) {
    uVar3 = uVar2 - dly->last_tick;
  }
  if (dly_tick <= uVar3) {
    dly->last_tick = uVar2;
  }
  else {
    uVar2 = 0;
  }
  uVar1 = (uint8_t)uVar2;
  if (dly_tick <= uVar3) {
    uVar1 = '\x01';
  }
  return uVar1;
}

