/* FUN_0002702c @ 0002702c */

void FUN_0002702c(int param_1)

{
  int iVar1;
  bool bVar2;
  
  PyObject_GC_UnTrack();
  if (*(int *)(param_1 + 8) != 0) {
    *(undefined4 *)(param_1 + 8) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  bVar2 = DAT_0015da20 == 7;
  if (DAT_0015da20 < 8) {
    bVar2 = *(int *)(*(int *)(param_1 + 4) + 0x10) == 0xc;
  }
  if (bVar2) {
    iVar1 = DAT_0015da20 * 4;
    DAT_0015da20 = DAT_0015da20 + 1;
    *(int *)(&DAT_0015da24 + iVar1) = param_1;
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00027090. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
  return;
}

