/* FUN_00029d7c @ 00029d7c */

int FUN_00029d7c(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  if (param_1 == param_3 || param_1 == param_2) {
    return 1;
  }
  iVar1 = FUN_00029924(*(undefined4 *)(param_1 + 4));
  if ((iVar1 != 0) && (iVar1 = FUN_00029378(*(undefined4 *)(param_1 + 0x54),0x40000000), iVar1 != 0)
     ) {
    iVar1 = FUN_00026464(param_1,param_2);
    return iVar1;
  }
  iVar1 = PyErr_GivenExceptionMatches(param_1,param_2);
  if (iVar1 == 0) {
    iVar1 = PyErr_GivenExceptionMatches(param_1,param_3);
    if (iVar1 != 0) {
      iVar1 = 1;
    }
    return iVar1;
  }
  return 1;
}

