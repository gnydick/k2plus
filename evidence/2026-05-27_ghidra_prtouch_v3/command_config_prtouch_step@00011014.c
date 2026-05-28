/* command_config_prtouch_step @ 00011014 */

/* WARNING: Unknown calling convention */

void command_config_prtouch_step(uint32_t *args)

{
  undefined4 uVar1;
  
  pr_step.oid = *args;
  pr_step.oid_xyzs[0] = args[1];
  pr_step.oid_xyzs[1] = args[2];
  pr_step.oid_xyzs[2] = args[3];
  pr_step.swp_pin.pin = gpio_in_setup((char)args[4],1);
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_step.oid,0,0,0);
  return;
}

