/* FUN_000190e8 @ 000190e8 */

int FUN_000190e8(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/();
  if ((iVar1 == 0) && (iVar2 = PyErr_ExceptionMatches(PyExc_AttributeError), iVar2 != 0)) {
    PyErr_Format(PyExc_ImportError,"cannot import name %S",param_2);
  }
  return iVar1;
}

