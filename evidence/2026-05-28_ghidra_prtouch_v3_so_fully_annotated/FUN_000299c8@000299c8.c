/* FUN_000299c8 @ 000299c8 */

undefined4 FUN_000299c8/*=PyErr_GivenExceptionMatches*/(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  
  if (param_1 == param_2) {
    return 1;
  }
  iVar2 = FUN_00029924(*(undefined4 *)(param_1 + 4));
  if ((iVar2 != 0) && (iVar2 = FUN_00029378(*(undefined4 *)(param_1 + 0x54),0x40000000), iVar2 != 0)
     ) {
    iVar5 = *(int *)(param_2 + 4);
    iVar2 = FUN_00029924(iVar5);
    if ((iVar2 != 0) &&
       (iVar2 = FUN_00029378(*(undefined4 *)(param_2 + 0x54),0x40000000), iVar2 != 0)) {
      uVar3 = FUN_00026464(param_1,0,param_2);
      return uVar3;
    }
    iVar2 = FUN_00029378(*(undefined4 *)(iVar5 + 0x54),0x4000000);
    if (iVar2 != 0) {
      iVar5 = *(int *)(param_2 + 8);
      piVar4 = (int *)(param_2 + 0xc);
      for (iVar2 = 0; iVar2 < iVar5; iVar2 = iVar2 + 1) {
        if (*piVar4 == param_1) {
          return 1;
        }
        piVar4 = piVar4 + 1;
      }
      iVar2 = 0;
      piVar4 = (int *)(param_2 + 0xc);
      while( true ) {
        if (iVar5 <= iVar2) {
          return 0;
        }
        iVar6 = *piVar4;
        iVar1 = FUN_00029924(*(undefined4 *)(iVar6 + 4));
        if (((iVar1 != 0) &&
            (iVar1 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x40000000), iVar1 != 0)) &&
           (iVar1 = FUN_00026464(param_1,0,iVar6), iVar1 != 0)) break;
        iVar2 = iVar2 + 1;
        piVar4 = piVar4 + 1;
      }
      return 1;
    }
  }
  uVar3 = PyErr_GivenExceptionMatches(param_1,param_2);
  return uVar3;
}

