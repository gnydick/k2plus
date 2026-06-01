/* FUN_0002862c @ 0002862c */

undefined4 FUN_0002862c(int param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(param_1 + 0x54))();
  if (iVar1 != 0) {
    *(undefined4 *)(param_1 + 0x4c) = *(undefined4 *)(iVar1 + 0xc);
    FUN_00027a8c/*=Py_INCREF*/();
    *(undefined4 *)(param_1 + 0x50) = *(undefined4 *)(iVar1 + 0x10);
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    return 0;
  }
  return 0xffffffff;
}

