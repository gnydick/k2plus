/* FUN_00029a78 @ 00029a78 */

undefined4 FUN_00029a78(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_2 + 8);
  piVar2 = (int *)(param_2 + 0xc);
  for (iVar3 = 0; iVar3 < iVar4; iVar3 = iVar3 + 1) {
    if (*piVar2 == param_1) {
      return 1;
    }
    piVar2 = piVar2 + 1;
  }
  iVar3 = 0;
  piVar2 = (int *)(param_2 + 0xc);
  while( true ) {
    if (iVar4 <= iVar3) {
      return 0;
    }
    iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(param_1,*piVar2);
    if (iVar1 != 0) break;
    iVar3 = iVar3 + 1;
    piVar2 = piVar2 + 1;
  }
  return 1;
}

