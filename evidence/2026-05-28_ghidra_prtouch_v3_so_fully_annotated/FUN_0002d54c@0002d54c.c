/* FUN_0002d54c @ 0002d54c */

int FUN_0002d54c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = _PyObject_GC_New(DAT_0015dac0);
  iVar2 = FUN_0002d4a8(uVar1,param_1,param_2,param_3,param_4,param_5,param_6);
  if (iVar2 != 0) {
    PyObject_GC_Track();
  }
  return iVar2;
}

