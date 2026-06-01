/* FUN_00026d80 @ 00026d80 */

void FUN_00026d80(int param_1)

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
  if (*(int *)(param_1 + 0x14) != 0) {
    *(undefined4 *)(param_1 + 0x14) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  bVar2 = DAT_0015d96c == 7;
  if (DAT_0015d96c < 8) {
    bVar2 = *(int *)(*(int *)(param_1 + 4) + 0x10) == 0x18;
  }
  if (bVar2) {
    iVar1 = DAT_0015d96c * 4;
    DAT_0015d96c = DAT_0015d96c + 1;
    *(int *)(&DAT_0015d970 + iVar1) = param_1;
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00026e2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
  return;
}

