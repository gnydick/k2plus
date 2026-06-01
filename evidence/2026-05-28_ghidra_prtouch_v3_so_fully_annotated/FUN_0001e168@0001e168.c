/* FUN_0001e168 @ 0001e168 */

int FUN_0001e168(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = PyObject_GetItem(param_4,DAT_0015daf8/*=__metaclass__*/);
  iVar2 = iVar1;
  if (iVar1 == 0) {
    iVar2 = PyErr_ExceptionMatches(PyExc_KeyError);
    if (iVar2 == 0) {
      return 0;
    }
    PyErr_Clear();
    iVar2 = param_1;
  }
  iVar3 = PyTuple_Pack(3,param_2,param_3,param_4);
  iVar4 = iVar3;
  if (iVar3 != 0) {
    iVar4 = PyObject_Call(iVar2,iVar3,0);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
  }
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  return iVar4;
}

