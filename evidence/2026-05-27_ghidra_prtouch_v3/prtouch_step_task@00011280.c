/* prtouch_step_task @ 00011280 */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void prtouch_step_task(void)

{
  uint32_t *puVar1;
  syst_dly sVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  step_buf *psVar6;
  
  uVar4 = pr_step.acq_tick;
  if (pr_step.acq_tick != 0) {
    sVar2.last_tick = timer_read_time();
    uVar5 = sVar2.last_tick;
    if (pr_step.dly_step.last_tick < sVar2.last_tick) {
      uVar5 = sVar2.last_tick - pr_step.dly_step.last_tick;
    }
    if ((uVar4 <= uVar5) ||
       (iVar3 = gpio_in_read(pr_step.swp_pin.pin), sVar2 = pr_step.dly_step, iVar3 == 0)) {
      pr_step.dly_step.last_tick = sVar2.last_tick;
      psVar6 = &pr_step.buf_step;
      do {
        puVar1 = psVar6->buf_tick;
        psVar6->buf_tick[0] = psVar6->buf_tick[1];
        psVar6->buf_zpos[0] = psVar6->buf_zpos[1];
        psVar6 = (step_buf *)(puVar1 + 1);
      } while ((step_buf *)(puVar1 + 1) != (step_buf *)(pr_step.buf_step.buf_tick + 0x3f));
      pr_step.buf_step.buf_tick[0x3f] = timer_read_time();
      pr_step.buf_step.buf_zpos[0x3f] = step_prtouch_get_pos_v65(pr_step.oid_xyzs[2]);
      uVar4 = gpio_in_read(pr_step.swp_pin.pin);
      if (uVar4 != 0) {
        uVar4 = pr_step.acq_tick;
      }
      pr_step.acq_tick = uVar4;
      return;
    }
  }
  return;
}

