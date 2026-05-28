/* command_start_prtouch_apax @ 00011304 */

/* WARNING: Unknown calling convention */

void command_start_prtouch_apax(uint32_t *args)

{
  void *__s;
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = 0x115cc;
  do {
    *(undefined4 *)(iVar2 + -0x18) = 0;
    *(undefined4 *)(iVar2 + -0x20) = 0;
    *(undefined4 *)(iVar2 + -0x1c) = 0;
    *(int *)(iVar2 + -0x14) = iVar2;
    memset((void *)(iVar2 + -0x10),0,0x50);
    *(int *)(iVar2 + 0x26c) = iVar2 + 0x280;
    *(undefined4 *)(iVar2 + 0x268) = 0;
    *(undefined4 *)(iVar2 + 0x260) = 0;
    *(undefined4 *)(iVar2 + 0x264) = 0;
    memset((void *)(iVar2 + 0x270),0,0x50);
    *(undefined4 *)(iVar2 + 0x4e8) = 0;
    *(undefined4 *)(iVar2 + 0x4e0) = 0;
    *(undefined4 *)(iVar2 + 0x4e4) = 0;
    *(int *)(iVar2 + 0x4ec) = iVar2 + 0x500;
    __s = (void *)(iVar2 + 0x4f0);
    iVar2 = iVar2 + 0xa0;
    memset(__s,0,0x50);
  } while (iVar2 != 0x1184c);
  memset(&pr_pres.buf_pres,0,0xda0);
  pr_apax.dly_apax.last_tick = timer_read_time();
  pr_apax.cfg_regs = args[1];
  pr_apax.acq_tick = args[2];
  uVar1 = ctr_lookup_encoder("ack_prtouch oid=%c err=%c expar0=%u expar1=%u");
  command_sendf(uVar1,pr_apax.oid,0,0,pr_apax.acq_tick);
  return;
}

