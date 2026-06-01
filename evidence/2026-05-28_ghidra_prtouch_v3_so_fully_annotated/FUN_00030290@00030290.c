/* FUN_00030290 @ 00030290 */

void FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 local_14;
  
  uVar4 = *(undefined4 *)(param_1 + 4);
  local_14 = param_2;
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar4,&PyFunction_Type,param_3,&PyFunction_Type,&PyFunction_Type);
  if (iVar1 != 0) {
    FUN_0002e684(param_1,&local_14,1);
    return;
  }
  puVar2 = &PyCFunction_Type;
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar4,&PyCFunction_Type);
  if ((iVar1 != 0) || (iVar1 = PyType_IsSubtype(uVar4,puVar2), iVar1 != 0)) {
    uVar3 = *(uint *)(*(int *)(param_1 + 8) + 8);
    if ((uVar3 & 8) != 0) {
      FUN_00026924(param_1,local_14);
      return;
    }
    if ((uVar3 & 0x80) != 0) {
      FUN_000260b8(param_1,&local_14,1);
      return;
    }
  }
  FUN_000285dc(param_1,local_14);
  return;
}

