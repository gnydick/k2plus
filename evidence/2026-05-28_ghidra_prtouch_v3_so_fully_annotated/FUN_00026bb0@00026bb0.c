/* FUN_00026bb0 @ 00026bb0 */

void FUN_00026bb0/*=Py_DECREF*/(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  *param_1 = iVar1 + -1;
  if (iVar1 + -1 != 0) {
    return;
  }
  _Py_Dealloc();
  return;
}

