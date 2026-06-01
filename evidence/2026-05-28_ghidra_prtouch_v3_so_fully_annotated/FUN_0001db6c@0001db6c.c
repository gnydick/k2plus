/* FUN_0001db6c @ 0001db6c */

undefined4 FUN_0001db6c(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  
  iVar1 = PyDict_New();
  if (((iVar1 == 0) || (iVar6 = FUN_0001d908(iVar1,param_1), iVar6 < 0)) ||
     (iVar6 = PyDict_Items(iVar1), iVar6 == 0)) {
    iVar3 = 0;
    iVar6 = 0;
LAB_0001db88:
    uVar4 = 0xffffffff;
  }
  else {
    for (iVar5 = 0; iVar5 < *(int *)(iVar6 + 8); iVar5 = iVar5 + 1) {
      iVar3 = *(int *)(*(int *)(iVar6 + 0xc) + iVar5 * 4);
      uVar4 = *(undefined4 *)(iVar3 + 0xc);
      uVar7 = *(undefined4 *)(iVar3 + 0x10);
      iVar3 = PyUnicode_AsUTF8String(uVar4);
      if ((iVar3 == 0) || (iVar2 = FUN_00019058(uVar7,uVar4,iVar3 + 0x10), iVar2 < 0))
      goto LAB_0001db88;
      FUN_00026bb0/*=Py_DECREF*/(iVar3);
    }
    iVar3 = 0;
    uVar4 = 0;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  return uVar4;
}

