/* prtouch_pres_task @ 00010e50 */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void prtouch_pres_task(void)

{
  uint32_t uVar1;
  byte bVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  syst_dly sVar5;
  undefined4 uVar6;
  uint8_t *puVar7;
  uint8_t *puVar8;
  byte bVar9;
  uint32_t uVar10;
  uint uVar11;
  uint32_t uVar12;
  syst_zip *zip;
  pres_cfg *ppVar13;
  
  uVar12 = pr_pres.acq_tick;
  if (pr_pres.acq_tick != 0) {
    sVar5.last_tick = pr_pres.dly_pres.last_tick;
    if (pr_pres.use_adcx != 0) {
      sVar5.last_tick = timer_read_time();
      uVar11 = sVar5.last_tick;
      if (pr_pres.dly_pres.last_tick < sVar5.last_tick) {
        uVar11 = sVar5.last_tick - pr_pres.dly_pres.last_tick;
      }
      if (uVar11 < uVar12) {
        return;
      }
    }
    pr_pres.dly_pres.last_tick = sVar5.last_tick;
    timer_read_time();
    if (pr_pres.sen_cont != 0) {
      zip = pr_pres.zip_tick;
      bVar9 = 0;
      ppVar13 = &pr_pres;
      uVar12 = 0;
      do {
        if (pr_pres.acq_tick == 0) break;
        uVar3 = timer_read_time();
        if ((pr_pres.use_adcx == 0) && ((ppVar13->buf_pres).reg_vals[0] != pr_pres.cfg_regs)) {
          if ((int)((ppVar13->buf_pres).sta_regs[0] << 0x1f) < 0) {
            uVar4 = pres_csx_r_cfg(uVar12,(ppVar13->buf_pres).reg_vals);
            uVar10 = (ppVar13->buf_pres).sta_regs[0];
            if (uVar4 != 0) {
              uVar10 = uVar10 + 1;
            }
            (ppVar13->buf_pres).sta_regs[0] = uVar10;
          }
          else {
            uVar4 = pres_csx_w_cfg(uVar12,pr_pres.cfg_regs);
            uVar10 = (ppVar13->buf_pres).sta_regs[0];
            if (uVar4 != 0) {
              uVar10 = uVar10 + 1;
            }
            (ppVar13->buf_pres).sta_regs[0] = uVar10;
          }
        }
        else {
          uVar4 = pres_get_datas(uVar12);
        }
        if (uVar4 != 0x80000000) {
          if (pr_pres.min_hold == pr_pres.max_hold) {
            uVar3 = prtouch_write_zip(zip,uVar3);
            uVar4 = prtouch_write_zip(zip + 4,uVar4);
            if (0x29 < (int)(uVar3 + uVar4)) {
              uVar6 = ctr_lookup_encoder(
                                        "resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s"
                                        );
              uVar1 = pr_pres.tri_chxs;
              uVar10 = pr_pres.oid;
              puVar7 = prtouch_read_zip(zip);
              puVar8 = prtouch_read_zip(zip + 4);
              command_sendf(uVar6,uVar10,uVar1,0x3f,uVar12,0,0,uVar3,puVar7,uVar4,puVar8);
              zip->lst_data = 0;
              zip->idx_tile = 0;
              zip->idx_data = 0;
              zip->buf_data = zip->out_data + 0x10;
              memset(zip->out_data,0,0x50);
              zip[4].lst_data = 0;
              zip[4].idx_tile = 0;
              zip[4].idx_data = 0;
              zip[4].buf_data = zip[4].out_data + 0x10;
              memset(zip[4].out_data,0,0x50);
            }
          }
          else {
            bVar2 = pres_tri_check(uVar12,uVar3,uVar4);
            bVar9 = bVar9 | bVar2;
          }
        }
        uVar12 = uVar12 + 1;
        zip = zip + 1;
        ppVar13 = (pres_cfg *)&ppVar13->use_adcx;
      } while (uVar12 < pr_pres.sen_cont);
      if ((pr_pres.min_hold != pr_pres.max_hold) && (bVar9 != 0)) {
        pr_pres.acq_tick = 0;
        gpio_out_write(pr_pres.swp_out_pin.pin);
        return;
      }
    }
  }
  return;
}

