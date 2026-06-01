/* FUN_000283f4 @ 000283f4 */

int FUN_000283f4(int param_1,undefined4 *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = _PyDict_GetItem_KnownHash(DAT_0015da8c,param_1,*(undefined4 *)(param_1 + 0xc));
  uVar3 = *(undefined4 *)(DAT_0015da8c + 0x14);
  *param_2 = *(undefined4 *)(DAT_0015da8c + 0x10);
  param_2[1] = uVar3;
  *param_3 = iVar1;
  if (iVar1 == 0) {
    iVar2 = PyErr_Occurred();
    if (iVar2 == 0) {
      iVar1 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(param_1);
      return iVar1;
    }
  }
  else {
    FUN_00027a8c/*=Py_INCREF*/();
  }
  return iVar1;
}

