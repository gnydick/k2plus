/* FUN_00029fdc @ 00029fdc */

undefined4 FUN_00029fdc(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == param_1) {
    return 1;
  }
  if (param_1 == 0) {
    return 0;
  }
  iVar1 = FUN_00029378(*(undefined4 *)(*(int *)(param_2 + 4) + 0x54),0x4000000);
  if (iVar1 != 0) {
    uVar2 = FUN_00029a78();
    return uVar2;
  }
  uVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(param_1,param_2);
  return uVar2;
}

