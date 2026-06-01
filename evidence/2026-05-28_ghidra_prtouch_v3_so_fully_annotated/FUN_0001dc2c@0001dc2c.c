/* FUN_0001dc2c @ 0001dc2c */

int FUN_0001dc2c(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  
  iVar1 = PyImport_AddModule("_cython_0_29_21");
  if (iVar1 == 0) {
    return 0;
  }
  FUN_00027a8c/*=Py_INCREF*/();
  iVar2 = PyObject_GetAttrString(iVar1,*(undefined4 *)(param_1 + 0xc));
  if (iVar2 == 0) {
    iVar3 = PyErr_ExceptionMatches(PyExc_AttributeError);
    if (iVar3 != 0) {
      PyErr_Clear();
      iVar3 = PyType_Ready(param_1);
      if ((-1 < iVar3) &&
         (iVar3 = PyObject_SetAttrString(iVar1,*(undefined4 *)(param_1 + 0xc),param_1), -1 < iVar3))
      {
        FUN_00027a8c/*=Py_INCREF*/(param_1);
        iVar2 = param_1;
        goto LAB_0001dd1c;
      }
    }
  }
  else {
    iVar3 = FUN_00029924(*(undefined4 *)(iVar2 + 4));
    if (iVar3 == 0) {
      uVar5 = *(undefined4 *)(param_1 + 0xc);
      pcVar4 = "Shared Cython type %.200s is not a type object";
    }
    else {
      if (*(int *)(iVar2 + 0x10) == *(int *)(param_1 + 0x10)) goto LAB_0001dd1c;
      uVar5 = *(undefined4 *)(param_1 + 0xc);
      pcVar4 = "Shared Cython type %.200s has the wrong size, try recompiling";
    }
    PyErr_Format(PyExc_TypeError,pcVar4,uVar5);
  }
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  iVar2 = 0;
LAB_0001dd1c:
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  return iVar2;
}

