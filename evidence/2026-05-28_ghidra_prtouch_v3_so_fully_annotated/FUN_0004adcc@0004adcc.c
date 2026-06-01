/* FUN_0004adcc @ 0004adcc */

void FUN_0004adcc(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined4 uVar3;
  
  uVar3 = *(undefined4 *)(param_1 + 4);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar3,&PyFunction_Type,param_3,&PyFunction_Type,param_1,&PyFunction_Type);
  if (iVar1 != 0) {
    FUN_0002e684(param_1,0);
    return;
  }
  puVar2 = &PyCFunction_Type;
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar3,&PyCFunction_Type);
  if ((((iVar1 != 0) || (iVar1 = PyType_IsSubtype(uVar3,puVar2), iVar1 != 0)) ||
      (iVar1 = FUN_00026414(*(undefined4 *)(param_1 + 4),DAT_0015dac0), iVar1 != 0)) &&
     ((*(uint *)(*(int *)(param_1 + 8) + 8) & 4) != 0)) {
    FUN_00026924(param_1,0);
    return;
  }
  FUN_000269c4/*=__Pyx_PyObject_Call*/(param_1,DAT_0015d10c,0);
  return;
}

