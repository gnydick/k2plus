/* pres_hftr_cal @ 00010b78 */

/* WARNING: Unknown calling convention */

void pres_hftr_cal(int32_t *ftr_data,int32_t ftr_len)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int32_t *piVar4;
  int iVar6;
  int iVar7;
  int32_t abs_data [5];
  int32_t *piVar5;
  
  abs_data[0] = 0;
  abs_data[1] = 0;
  abs_data[2] = 0;
  abs_data[3] = 0;
  abs_data[4] = 0;
  piVar4 = ftr_data;
  if (0 < ftr_len) {
    iVar7 = ftr_data[-1];
    piVar1 = abs_data;
    do {
      piVar5 = piVar4 + 1;
      iVar2 = *piVar4 - iVar7;
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      *piVar1 = iVar2;
      piVar4 = piVar5;
      piVar1 = piVar1 + 1;
    } while (ftr_data + ftr_len != piVar5);
    iVar3 = 0;
    iVar2 = 0;
    iVar7 = 0xffffff;
    piVar1 = abs_data;
    do {
      iVar6 = *piVar1;
      if (iVar6 < iVar7) {
        iVar2 = iVar3;
      }
      iVar3 = iVar3 + 1;
      if (iVar6 <= iVar7) {
        iVar7 = iVar6;
      }
      piVar1 = piVar1 + 1;
    } while (ftr_len != iVar3);
    piVar4 = ftr_data + iVar2;
  }
  *ftr_data = *piVar4;
  return;
}

