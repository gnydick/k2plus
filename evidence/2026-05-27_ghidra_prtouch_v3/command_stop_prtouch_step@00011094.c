/* command_stop_prtouch_step @ 00011094 */

/* WARNING: Unknown calling convention */

void command_stop_prtouch_step(uint32_t *args)

{
  uint32_t uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  pr_step.acq_tick = 0;
  uVar2 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  uVar1 = pr_step.oid;
  uVar3 = gpio_in_read(pr_step.swp_pin.pin);
  command_sendf(uVar2,uVar1,0,uVar3,0x47);
  return;
}

