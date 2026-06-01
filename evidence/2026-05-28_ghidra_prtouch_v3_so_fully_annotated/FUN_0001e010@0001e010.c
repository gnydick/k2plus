/* FUN_0001e010 @ 0001e010 */

int FUN_0001e010(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 != 0) {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015daec/*=__prepare__*/);
    if (iVar1 != 0) {
      iVar2 = PyTuple_Pack(2,param_3,param_2);
      if (iVar2 == 0) {
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        return 0;
      }
      iVar3 = PyObject_Call(iVar1,iVar2,0);
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      goto LAB_0001e098;
    }
    iVar1 = PyErr_ExceptionMatches(PyExc_AttributeError);
    if (iVar1 == 0) {
      return 0;
    }
    PyErr_Clear();
  }
  iVar3 = PyDict_New();
LAB_0001e098:
  if (iVar3 != 0) {
    iVar1 = PyObject_SetItem(iVar3,DAT_0015daf0/*=__module__*/,param_5);
    if ((-1 < iVar1) && (iVar1 = PyObject_SetItem(iVar3,DAT_0015daf4/*=__qualname__*/,param_4), -1 < iVar1)) {
      return iVar3;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
  }
  return 0;
}

