/* FUN_00030164 @ 00030164 */

int FUN_00030164/*=__Pyx_PyObject_Call2Args*/(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 uVar4;
  undefined4 local_20;
  undefined4 local_1c;
  
  uVar4 = *(undefined4 *)(param_1 + 4);
  local_20 = param_3;
  local_1c = param_4;
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar4,&PyFunction_Type,param_3,&PyFunction_Type,param_1,&PyFunction_Type);
  if (iVar1 == 0) {
    puVar3 = &PyCFunction_Type;
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar4,&PyCFunction_Type);
    if (((iVar1 == 0) && (iVar1 = PyType_IsSubtype(uVar4,puVar3), iVar1 == 0)) ||
       ((*(uint *)(*(int *)(param_1 + 8) + 8) & 0xffffff8d) != 0x80)) {
      iVar2 = PyTuple_New(2);
      iVar1 = iVar2;
      if (iVar2 != 0) {
        FUN_00027a8c/*=Py_INCREF*/(param_2);
        *(undefined4 *)(iVar2 + 0xc) = param_2;
        FUN_00027a8c/*=Py_INCREF*/(param_3);
        *(undefined4 *)(iVar2 + 0x10) = param_3;
        uVar4 = FUN_00027a8c/*=Py_INCREF*/(param_1);
        iVar1 = FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar4,iVar2,0);
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        FUN_00026bb0/*=Py_DECREF*/(param_1);
      }
    }
    else {
      local_20 = param_2;
      local_1c = param_3;
      iVar1 = FUN_000260b8(param_1,&local_20,2);
    }
  }
  else {
    local_20 = param_2;
    iVar1 = FUN_0002e684(param_1,&local_20,2);
  }
  return iVar1;
}

