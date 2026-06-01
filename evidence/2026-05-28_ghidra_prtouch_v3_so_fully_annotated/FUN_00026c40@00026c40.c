/* FUN_00026c40 @ 00026c40 */

undefined4 FUN_00026c40(void)

{
  int iVar1;
  
  iVar1 = _PyList_Extend();
  if (iVar1 != 0) {
    FUN_00026bb0/*=Py_DECREF*/();
    return 0;
  }
  return 0xffffffff;
}

