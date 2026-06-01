/* FUN_00026a6c @ 00026a6c */

uint FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(undefined *param_1)

{
  uint uVar1;
  
  uVar1 = (uint)(param_1 == &_Py_TrueStruct);
  if (param_1 == &_Py_FalseStruct) {
    uVar1 = 1;
  }
  if (param_1 == &_Py_NoneStruct) {
    uVar1 = 1;
  }
  if (uVar1 == 0) {
    uVar1 = PyObject_IsTrue();
    return uVar1;
  }
  return (uint)(param_1 == &_Py_TrueStruct);
}

