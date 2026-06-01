/* FUN_0002a9f0 @ 0002a9f0 */

undefined * FUN_0002a9f0(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x28);
  if (*(char *)(param_1 + 0x40) != '\0') {
    FUN_00029e8c();
    return (undefined *)0x0;
  }
  if (iVar2 != 0) {
    FUN_00027a8c/*=Py_INCREF*/(iVar2);
    iVar1 = FUN_0002a918(param_1 + 0x40,iVar2);
    if (*(int *)(param_1 + 0x28) != 0) {
      *(undefined4 *)(param_1 + 0x28) = 0;
      FUN_00026bb0/*=Py_DECREF*/();
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    if (iVar1 != 0) goto LAB_0002aa3c;
  }
  PyErr_SetNone(PyExc_GeneratorExit);
LAB_0002aa3c:
  iVar2 = FUN_0002a4f4(param_1,0);
  if (iVar2 != 0) {
    FUN_00026bb0/*=Py_DECREF*/();
    PyErr_SetString(PyExc_RuntimeError,"generator ignored GeneratorExit");
    return (undefined *)0x0;
  }
  iVar2 = PyErr_Occurred();
  if (iVar2 != 0) {
    iVar2 = FUN_00029d7c(iVar2,PyExc_GeneratorExit,PyExc_StopIteration);
    if (iVar2 == 0) {
      return (undefined *)0x0;
    }
    PyErr_Clear();
  }
  FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
  return &_Py_NoneStruct;
}

