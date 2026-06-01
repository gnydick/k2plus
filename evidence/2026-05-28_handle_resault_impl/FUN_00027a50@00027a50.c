/* FUN_00027a50 @ 00027a50 (depth 1) */

int FUN_00027a50(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 8) == -1) {
    iVar1 = PyLong_FromLong(*(undefined2 *)(param_1 + 0xc));
    return iVar1;
  }
  iVar1 = _PyLong_Copy();
  if (iVar1 != 0) {
    FUN_00027a48((int *)(iVar1 + 8),-*(int *)(iVar1 + 8));
  }
  return iVar1;
}

