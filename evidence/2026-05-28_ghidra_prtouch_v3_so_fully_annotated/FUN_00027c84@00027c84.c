/* FUN_00027c84 @ 00027c84 */

void FUN_00027c84(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 < param_3; iVar1 = iVar1 + 1) {
    *(undefined4 *)(param_2 + iVar1 * 4) = *(undefined4 *)(param_1 + iVar1 * 4);
    FUN_00027a8c/*=Py_INCREF*/();
  }
  return;
}

