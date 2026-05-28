/* prtouch_apax_task @ 00011428 */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void prtouch_apax_task(void)

{
  uint32_t uVar1;
  int32_t iVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  undefined4 uVar5;
  uint8_t *puVar6;
  uint8_t *puVar7;
  uint8_t *puVar8;
  syst_dly sVar9;
  uint32_t uVar10;
  uint32_t uVar11;
  uint uVar12;
  syst_zip *zip;
  uint32_t uVar13;
  uint32_t *r_reg;
  
  uVar13 = pr_apax.acq_tick;
  if (pr_apax.acq_tick != 0) {
    sVar9.last_tick = pr_apax.dly_apax.last_tick;
    if (pr_pres.use_adcx != 0) {
      sVar9.last_tick = timer_read_time();
      uVar12 = sVar9.last_tick;
      if (pr_apax.dly_apax.last_tick < sVar9.last_tick) {
        uVar12 = sVar9.last_tick - pr_apax.dly_apax.last_tick;
      }
      if (uVar12 < uVar13) {
        return;
      }
    }
    pr_apax.dly_apax.last_tick = sVar9.last_tick;
    if (pr_pres.sen_cont != 0) {
      zip = pr_apax.zip_tick;
      r_reg = pr_pres.buf_pres.reg_vals;
      uVar13 = 0;
      do {
        iVar2 = timer_read_time();
        if ((pr_pres.use_adcx == 0) && (*r_reg != pr_apax.cfg_regs)) {
          if ((int)(r_reg[-4] << 0x1f) < 0) {
            uVar3 = pres_csx_r_cfg(uVar13,r_reg);
            uVar10 = r_reg[-4];
            if (uVar3 != 0) {
              uVar10 = uVar10 + 1;
            }
            r_reg[-4] = uVar10;
          }
          else {
            uVar3 = pres_csx_w_cfg(uVar13,pr_apax.cfg_regs);
            uVar10 = r_reg[-4];
            if (uVar3 != 0) {
              uVar10 = uVar10 + 1;
            }
            r_reg[-4] = uVar10;
          }
        }
        else {
          uVar3 = pres_get_datas(uVar13);
        }
        r_reg = r_reg + 1;
        if (uVar3 != 0x80000000) {
          uVar10 = prtouch_write_zip(zip,iVar2);
          uVar3 = prtouch_write_zip(zip + 4,uVar3);
          iVar2 = step_prtouch_get_ivt(pr_apax.oid_estp);
          uVar4 = prtouch_write_zip(zip + 8,iVar2);
          if (0x29 < (int)(uVar10 + uVar3 + uVar4)) {
            uVar5 = ctr_lookup_encoder(
                                      "resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s"
                                      );
            uVar1 = pr_pres.oid;
            uVar11 = zip->idx_tile;
            puVar6 = prtouch_read_zip(zip);
            puVar7 = prtouch_read_zip(zip + 4);
            puVar8 = prtouch_read_zip(zip + 8);
            command_sendf(uVar5,uVar1,uVar13,uVar11,uVar10,puVar6,uVar3,puVar7,uVar4,puVar8);
          }
        }
        uVar13 = uVar13 + 1;
        zip = zip + 1;
      } while (uVar13 < pr_pres.sen_cont);
    }
  }
  return;
}

