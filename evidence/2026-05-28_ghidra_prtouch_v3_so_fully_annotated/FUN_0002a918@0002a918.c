/* FUN_0002a918 @ 0002a918 */

int FUN_0002a918(undefined1 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (*(int *)(param_2 + 4) == DAT_0015dac4) {
    iVar1 = FUN_0002a9f0(param_2);
    if (iVar1 == 0) {
      return -1;
    }
    iVar2 = 0;
  }
  else {
    *param_1 = 1;
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015dac8/*=close*/);
    if (iVar2 == 0) {
      iVar2 = PyErr_ExceptionMatches(PyExc_AttributeError);
      if (iVar2 == 0) {
        PyErr_WriteUnraisable(param_2);
      }
      iVar2 = 0;
      PyErr_Clear();
      iVar1 = 0;
    }
    else {
      iVar1 = _PyObject_CallFunction_SizeT(iVar2,0);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = -(uint)(iVar1 == 0);
    }
    *param_1 = 0;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  return iVar2;
}

