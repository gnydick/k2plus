/* FUN_00027e38 @ 00027e38 */

int FUN_00027e38(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x58);
  if (iVar1 == 0) {
    iVar1 = PyDict_New();
    if (iVar1 == 0) {
      return 0;
    }
    *(int *)(param_1 + 0x58) = iVar1;
  }
  FUN_00027a8c/*=Py_INCREF*/(iVar1);
  return iVar1;
}

