/* FUN_00027f4c @ 00027f4c */

int FUN_00027f4c(int param_1,undefined4 param_2)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(param_1 + 4);
  iVar1 = _PyType_Lookup(uVar2);
  if (iVar1 == 0) {
    PyErr_SetObject(PyExc_AttributeError,param_2);
  }
  else {
    UNRECOVERED_JUMPTABLE = *(code **)(*(int *)(iVar1 + 4) + 0x88);
    if (UNRECOVERED_JUMPTABLE != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00027f9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      iVar1 = (*UNRECOVERED_JUMPTABLE)(iVar1,param_1,uVar2);
      return iVar1;
    }
    FUN_00027a8c/*=Py_INCREF*/();
  }
  return iVar1;
}

