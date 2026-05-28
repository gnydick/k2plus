/* command_start_prtouch_step @ 00011054 */

/* WARNING: Unknown calling convention */

void command_start_prtouch_step(uint32_t *args)

{
  undefined4 uVar1;
  
  pr_step.acq_tick = args[1];
  memset(&pr_step.buf_step,0,0x200);
  pr_step.dly_step.last_tick = timer_read_time();
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_step.oid,0,0,0);
  return;
}

