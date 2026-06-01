/* FUN_00026ce4 @ 00026ce4 */

void FUN_00026ce4(int param_1)

{
  int iVar1;
  bool bVar2;
  
  PyObject_GC_UnTrack();
  if (*(int *)(param_1 + 8) != 0) {
    *(undefined4 *)(param_1 + 8) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    *(undefined4 *)(param_1 + 0xc) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    *(undefined4 *)(param_1 + 0x10) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  bVar2 = DAT_0015d948 == 7;
  if (DAT_0015d948 < 8) {
    bVar2 = *(int *)(*(int *)(param_1 + 4) + 0x10) == 0x14;
  }
  if (bVar2) {
    iVar1 = DAT_0015d948 * 4;
    DAT_0015d948 = DAT_0015d948 + 1;
    *(int *)(&DAT_0015d94c + iVar1) = param_1;
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00026d78. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
  return;
}

