/* command_start_prtouch_pres @ 0001087c */

/* WARNING: Unknown calling convention */

void command_start_prtouch_pres(uint32_t *args)

{
  undefined4 uVar1;
  void *pvVar2;
  uint32_t uVar3;
  int iVar4;
  uint uVar5;
  pres_buf *ppVar6;
  
  pr_pres.cfg_regs = args[1];
  pr_pres.acq_tick = args[2];
  pr_pres.ned_tftr = args[3];
  pr_pres.ned_hftr = args[4];
  uVar1 = __aeabi_ui2f(args[5]);
  pr_pres.ned_lftr = (float)__aeabi_fdiv(uVar1,0x447a0000);
  pr_pres.min_hold = args[6];
  pr_pres.max_hold = args[7];
  pr_pres.add_hold = args[8];
  pr_pres.lmt_dead = args[9];
  if (pr_pres.lmt_dead < 0x40) {
    pr_pres.lmt_dead = 0x40;
  }
  pr_pres.tri_chxs = 0;
  pr_pres.dly_pres.last_tick = timer_read_time();
  iVar4 = 0x12b0c;
  do {
    *(undefined4 *)(iVar4 + -0x18) = 0;
    *(undefined4 *)(iVar4 + -0x20) = 0;
    *(undefined4 *)(iVar4 + -0x1c) = 0;
    *(int *)(iVar4 + -0x14) = iVar4;
    pvVar2 = (void *)(iVar4 + -0x10);
    iVar4 = iVar4 + 0xa0;
    memset(pvVar2,0,0x50);
  } while (iVar4 != 0x12d8c);
  iVar4 = 0x12d8c;
  do {
    *(undefined4 *)(iVar4 + -0x18) = 0;
    *(undefined4 *)(iVar4 + -0x20) = 0;
    *(undefined4 *)(iVar4 + -0x1c) = 0;
    *(int *)(iVar4 + -0x14) = iVar4;
    pvVar2 = (void *)(iVar4 + -0x10);
    iVar4 = iVar4 + 0xa0;
    memset(pvVar2,0,0x50);
  } while (iVar4 != 0x1300c);
  memset(&pr_pres.buf_pres,0,0xda0);
  if (pr_pres.sen_cont != 0) {
    uVar5 = 0;
    ppVar6 = &pr_pres.buf_pres;
    do {
      uVar3 = timer_read_time();
      ppVar6->dly_tick[0] = uVar3;
      uVar5 = uVar5 + 1;
      ppVar6 = (pres_buf *)(ppVar6->dly_tick + 1);
    } while (uVar5 < pr_pres.sen_cont);
  }
  gpio_out_write(pr_pres.swp_out_pin.pin,1);
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_pres.oid,0,0x40,0);
  return;
}

