/* FUN_00027cb4 @ 00027cb4 (depth 0) */

int FUN_00027cb4(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 local_20;
  int local_1c [2];
  int local_14 [2];
  
  local_14[0] = *(int *)(param_1 + 8);
  local_20 = param_3;
  local_1c[0] = param_2;
  FUN_000262d4(local_1c,&local_20,local_14);
  if (local_14[0] < 1) {
    iVar1 = PyList_New(0);
  }
  else {
    iVar1 = PyList_New();
    if (iVar1 != 0) {
      FUN_00027c84(*(int *)(param_1 + 0xc) + local_1c[0] * 4,*(undefined4 *)(iVar1 + 0xc),
                   local_14[0]);
    }
  }
  return iVar1;
}

