/* FUN_0002e468 @ 0002e468 */

undefined4 FUN_0002e468(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  code *UNRECOVERED_JUMPTABLE;
  
  iVar5 = *(int *)(*(int *)(param_1 + 4) + 0x38);
  if ((iVar5 != 0) &&
     (UNRECOVERED_JUMPTABLE = *(code **)(iVar5 + 4), UNRECOVERED_JUMPTABLE != (code *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x0002e48c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar2 = (*UNRECOVERED_JUMPTABLE)();
    return uVar2;
  }
  iVar5 = *(int *)(*(int *)(param_1 + 4) + 0x34);
  if ((iVar5 == 0) || (*(int *)(iVar5 + 0xc) == 0)) {
    pcVar3 = "\'%.200s\' object is not subscriptable";
    uVar4 = *(undefined4 *)(*(int *)(param_1 + 4) + 0xc);
    uVar2 = PyExc_TypeError;
  }
  else {
    iVar5 = FUN_00027788(param_2);
    if ((iVar5 != -1) || (iVar1 = PyErr_Occurred(), iVar1 == 0)) {
      uVar2 = FUN_0002d990/*=__Pyx_GetItemInt*/(param_1,iVar5,1);
      return uVar2;
    }
    iVar5 = PyErr_GivenExceptionMatches(iVar1,PyExc_OverflowError);
    if (iVar5 == 0) {
      return 0;
    }
    PyErr_Clear();
    uVar4 = *(undefined4 *)(*(int *)(param_2 + 4) + 0xc);
    pcVar3 = "cannot fit \'%.200s\' into an index-sized integer";
    uVar2 = PyExc_IndexError;
  }
  PyErr_Format(uVar2,pcVar3,uVar4);
  return 0;
}

