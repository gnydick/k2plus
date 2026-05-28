/* command_config_prtouch_pres @ 000107dc */

/* WARNING: Unknown calling convention */

void command_config_prtouch_pres(uint32_t *args)

{
  uint8_t uVar1;
  uint uVar2;
  uint32_t uVar3;
  undefined4 uVar4;
  uint32_t uVar5;
  
  pr_pres.oid = *args;
  pr_pres.sen_cont = args[1] + 1;
  pr_pres.swp_in_pin.pin = gpio_in_setup((char)args[2],0);
  pr_pres.swp_out_pin.pin = gpio_out_setup((char)args[2],1);
  uVar2 = args[3];
  pr_pres.use_adcx = (uint32_t)(uVar2 == args[4]);
  if (uVar2 != args[4]) {
    uVar5 = args[1];
    uVar3 = gpio_out_setup(uVar2 & 0xff,1);
    pr_pres.clk_pin[uVar5].pin = uVar3;
    uVar2 = args[4];
    pr_pres.sdx_pin_val[args[1]] = uVar2;
    uVar3 = args[1];
    uVar1 = gpio_in_setup(uVar2 & 0xff,1);
    pr_pres.sdi_pin[uVar3].pin = uVar1;
  }
  else {
    uVar5 = args[1];
    uVar3 = gpio_adc_setup(uVar2 & 0xff);
    pr_pres.adc_pin[uVar5].chan = uVar3;
  }
  uVar4 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar4,pr_pres.oid,0,0,0);
  return;
}

