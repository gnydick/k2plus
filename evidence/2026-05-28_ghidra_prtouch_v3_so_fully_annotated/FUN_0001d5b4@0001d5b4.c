/* FUN_0001d5b4 @ 0001d5b4 */

uint FUN_0001d5b4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 uint param_5)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = (undefined *)PyObject_GetAttrString(param_1,param_3);
  if (puVar1 == (undefined *)0x0) {
    iVar2 = PyErr_ExceptionMatches(PyExc_AttributeError);
    if (iVar2 == 0) {
      param_5 = 0xffffffff;
    }
    else {
      PyErr_Clear();
      param_5 = 0;
    }
  }
  else {
    param_5 = param_5 & 1;
    if (puVar1 != &_Py_NoneStruct) {
      param_5 = 1;
    }
    if (param_5 != 0) {
      param_5 = PyDict_SetItemString(param_2,param_4,puVar1);
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar1);
  }
  return param_5;
}

