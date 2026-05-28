/* pres_tri_check @ 00010be0 */

/* WARNING: Unknown calling convention */

uint8_t pres_tri_check(int32_t ch,uint32_t tick,int32_t data)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  float fVar3;
  uint8_t uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int *piVar8;
  uint32_t (*pauVar9) [64];
  int32_t (*paiVar10) [21];
  int iVar11;
  int32_t *piVar12;
  int32_t iVar13;
  int32_t (*paiVar14) [64];
  int32_t (*paiVar15) [64];
  int *piVar16;
  int iVar17;
  undefined8 uVar18;
  int32_t chk_data [5];
  
  pr_pres.tri_chxs = 0;
  pauVar9 = pr_pres.buf_pres.buf_tick + ch;
  do {
    puVar1 = *pauVar9;
    (*pauVar9)[0] = (*pauVar9)[1];
    iVar13 = (*(int32_t (*) [64])(pauVar9 + 8))[1];
    (*(int32_t (*) [64])(pauVar9 + 4))[0] = (*(int32_t (*) [64])(pauVar9 + 4))[1];
    (*(int32_t (*) [64])(pauVar9 + 8))[0] = iVar13;
    uVar2 = pr_pres.ned_hftr;
    pauVar9 = (uint32_t (*) [64])(puVar1 + 1);
  } while ((uint32_t (*) [64])(puVar1 + 1) !=
           (uint32_t (*) [64])(pr_pres.buf_pres.buf_tick[ch] + 0x3f));
  pr_pres.buf_pres.buf_indx[ch] = pr_pres.buf_pres.buf_indx[ch] + 1;
  pr_pres.buf_pres.buf_tick[ch][0x3f] = tick;
  pr_pres.buf_pres.buf_data[ch][0x3f] = data;
  pr_pres.buf_pres.ftr_data[ch][0x3f] = data;
  paiVar15 = pr_pres.buf_pres.ftr_data + ch;
  if (uVar2 != 0) {
    iVar17 = pr_pres.buf_pres.sum_hftr[ch];
    iVar7 = pr_pres.buf_pres.buf_hftr[ch][0];
    paiVar10 = pr_pres.buf_pres.buf_hftr + ch;
    do {
      piVar12 = *paiVar10;
      (*paiVar10)[0] = (*paiVar10)[1];
      paiVar10 = (int32_t (*) [21])(piVar12 + 1);
    } while ((int32_t (*) [21])(piVar12 + 1) !=
             (int32_t (*) [21])(pr_pres.buf_pres.buf_hftr[ch] + 0x14));
    iVar11 = pr_pres.buf_pres.buf_hftr[ch][0xf];
    pr_pres.buf_pres.buf_hftr[ch][0x14] = pr_pres.buf_pres.buf_data[ch][0x14];
    pr_pres.buf_pres.sum_hftr[ch] = iVar11 + (iVar17 - iVar7);
    pres_hftr_cal(pr_pres.buf_pres.buf_hftr[ch] + 0x10,5);
    iVar7 = pr_pres.buf_pres.sum_hftr[ch];
    if (iVar7 < 0) {
      iVar7 = iVar7 + 0xf;
    }
    pr_pres.buf_pres.ftr_data[ch][0x3f] = pr_pres.buf_pres.ftr_data[ch][0x3f] - (iVar7 >> 4);
  }
  if (pr_pres.ned_tftr != 0) {
    pres_hftr_cal(pr_pres.buf_pres.ftr_data[ch] + 0x3b,5);
  }
  fVar3 = pr_pres.ned_lftr;
  uVar18 = __aeabi_f2d(ABS(pr_pres.ned_lftr));
  iVar7 = __aeabi_dcmpgt((int)uVar18,(int)((ulonglong)uVar18 >> 0x20),0xd2f1a9fc,0x3f50624d);
  if ((iVar7 != 0) && (5 < pr_pres.buf_pres.buf_indx[ch])) {
    uVar5 = __aeabi_i2f(pr_pres.buf_pres.ftr_data[ch][0x3a]);
    uVar6 = __aeabi_fsub(0x3f800000,fVar3);
    uVar5 = __aeabi_fmul(uVar5,uVar6);
    uVar6 = __aeabi_i2f(pr_pres.buf_pres.ftr_data[ch][0x3b]);
    uVar6 = __aeabi_fmul(uVar6,fVar3);
    __aeabi_fadd(uVar5,uVar6);
    iVar13 = __aeabi_f2iz();
    pr_pres.buf_pres.ftr_data[ch][0x3b] = iVar13;
  }
  if (pr_pres.lmt_dead <= pr_pres.buf_pres.buf_indx[ch]) {
    if (pr_pres.use_adcx != 0) {
      if (pr_pres.min_hold < 1) {
        iVar7 = 0;
      }
      else {
        iVar7 = 0;
        paiVar14 = pr_pres.buf_pres.ftr_data + ch + 1;
        do {
          paiVar14 = (int32_t (*) [64])(paiVar14[-1] + 0x3f);
          if (pr_pres.max_hold <= (*paiVar14)[0]) {
            iVar7 = iVar7 + 1;
          }
        } while ((int32_t (*) [64])((int)paiVar15 + (0x40 - pr_pres.min_hold) * 4) != paiVar14);
      }
      if (iVar7 == pr_pres.min_hold) {
        pr_pres.tri_chxs = pr_pres.tri_chxs | 1 << (ch & 0xffU);
      }
LAB_00010d3c:
      return (uint8_t)pr_pres.tri_chxs;
    }
    chk_data[0] = pr_pres.use_adcx;
    chk_data[1] = pr_pres.use_adcx;
    chk_data[2] = pr_pres.use_adcx;
    chk_data[3] = pr_pres.use_adcx;
    chk_data[4] = pr_pres.use_adcx;
    piVar12 = pr_pres.buf_pres.ftr_data[ch] + 0x3a;
    piVar8 = chk_data;
    do {
      piVar12 = piVar12 + 1;
      *piVar8 = *piVar12;
      piVar8 = piVar8 + 1;
    } while (pr_pres.buf_pres.ftr_data[ch] + 0x3f != piVar12);
    pres_hftr_cal(chk_data + 1,3);
    pres_hftr_cal(chk_data + 2,3);
    iVar7 = pr_pres.buf_pres.ftr_data[ch][0];
    if (pr_pres.buf_pres.ftr_data[ch][0x3f] < iVar7) {
      piVar8 = chk_data;
      do {
        piVar16 = piVar8 + 1;
        *piVar8 = -*piVar8;
        piVar8 = piVar16;
      } while (piVar16 != (int *)&stack0xffffffe0);
    }
    if ((((chk_data[3] <= chk_data[4]) && (chk_data[2] <= chk_data[3])) &&
        (pr_pres.min_hold + pr_pres.add_hold * 2 <= chk_data[4])) &&
       ((pr_pres.add_hold + pr_pres.min_hold <= chk_data[3] && (pr_pres.min_hold <= chk_data[2]))))
    {
      while (iVar7 <= chk_data[2]) {
        if ((int32_t (*) [64])(pr_pres.buf_pres.ftr_data[ch] + 0x3c) == paiVar15) {
          pr_pres.tri_chxs = 1 << (ch & 0xffU) | pr_pres.tri_chxs;
          goto LAB_00010d3c;
        }
        paiVar15 = (int32_t (*) [64])(*paiVar15 + 1);
        iVar7 = (*paiVar15)[0];
      }
    }
  }
  uVar4 = (uint8_t)pr_pres.tri_chxs;
  return uVar4;
}

