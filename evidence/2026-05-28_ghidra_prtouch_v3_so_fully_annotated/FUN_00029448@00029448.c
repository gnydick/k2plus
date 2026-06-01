/* FUN_00029448 @ 00029448 */

int FUN_00029448(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = PyDict_GetItemWithError();
  if (iVar1 != 0) {
    FUN_00027a8c/*=Py_INCREF*/();
    return iVar1;
  }
  iVar1 = PyErr_Occurred();
  if (iVar1 == 0) {
    iVar1 = FUN_00029378(*(undefined4 *)(*(int *)(param_2 + 4) + 0x54),0x4000000);
    if (iVar1 == 0) {
      PyErr_SetObject(PyExc_KeyError,param_2);
      return 0;
    }
    iVar1 = PyTuple_Pack(1,param_2);
    if (iVar1 != 0) {
      PyErr_SetObject(PyExc_KeyError,iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      return 0;
    }
  }
  return 0;
}

