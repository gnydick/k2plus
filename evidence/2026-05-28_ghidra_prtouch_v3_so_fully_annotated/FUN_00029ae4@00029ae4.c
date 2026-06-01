/* FUN_00029ae4 @ 00029ae4 */

undefined4 FUN_00029ae4(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  iVar1 = _PyThreadState_UncheckedGet();
  iVar3 = *(int *)(iVar1 + 0x34);
  if (iVar3 == 0) {
    return 0;
  }
  iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,PyExc_StopIteration);
  if (iVar2 != 0) {
    uVar5 = *(undefined4 *)(iVar1 + 0x38);
    uVar4 = *(undefined4 *)(iVar1 + 0x3c);
    *(undefined4 *)(iVar1 + 0x34) = 0;
    *(undefined4 *)(iVar1 + 0x38) = 0;
    *(undefined4 *)(iVar1 + 0x3c) = 0;
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
    FUN_00027104/*=Py_XDECREF*/(uVar5);
    FUN_00027104/*=Py_XDECREF*/(uVar4);
    return 0;
  }
  return 0xffffffff;
}

