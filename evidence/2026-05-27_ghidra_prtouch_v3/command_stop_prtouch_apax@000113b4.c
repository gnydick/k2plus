/* command_stop_prtouch_apax @ 000113b4 */

/* WARNING: Unknown calling convention */

void command_stop_prtouch_apax(uint32_t *args)

{
  undefined4 uVar1;
  
  pr_apax.acq_tick = 0;
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_apax.oid,0,0,0);
  return;
}

