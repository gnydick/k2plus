/* command_stop_prtouch_pres @ 0001098c */

/* WARNING: Unknown calling convention */

void command_stop_prtouch_pres(uint32_t *args)

{
  undefined4 uVar1;
  
  pr_pres.acq_tick = 0;
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_pres.oid,0,0,0x47);
  gpio_out_write(pr_pres.swp_out_pin.pin,(char)args[1]);
  return;
}

