/* FUN_00027aa8 @ 00027aa8 */

undefined4 FUN_00027aa8(int param_1,undefined4 *param_2,undefined4 *param_3,int *param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c [2];
  
  local_24 = *(undefined4 *)(param_1 + 0x34);
  local_20 = *(undefined4 *)(param_1 + 0x38);
  local_1c[0] = *(int *)(param_1 + 0x3c);
  *(undefined4 *)(param_1 + 0x34) = 0;
  *(undefined4 *)(param_1 + 0x38) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  PyErr_NormalizeException(&local_24,&local_20,local_1c);
  if ((*(int *)(param_1 + 0x34) == 0) &&
     ((local_1c[0] == 0 || (iVar2 = PyException_SetTraceback(local_20), -1 < iVar2)))) {
    FUN_00027a9c(local_1c[0]);
    FUN_00027a9c(local_24);
    FUN_00027a9c(local_20);
    puVar3 = *(undefined4 **)(param_1 + 0x50);
    *param_2 = local_24;
    *param_3 = local_20;
    *param_4 = local_1c[0];
    uVar1 = *puVar3;
    uVar5 = puVar3[1];
    uVar4 = puVar3[2];
    *puVar3 = local_24;
    puVar3[1] = local_20;
    puVar3[2] = local_1c[0];
    FUN_00027104/*=Py_XDECREF*/(uVar1);
    FUN_00027104/*=Py_XDECREF*/(uVar5);
    FUN_00027104/*=Py_XDECREF*/(uVar4);
    uVar1 = 0;
  }
  else {
    *param_2 = 0;
    *param_3 = 0;
    *param_4 = 0;
    FUN_00027104/*=Py_XDECREF*/(local_24);
    FUN_00027104/*=Py_XDECREF*/(local_20);
    FUN_00027104/*=Py_XDECREF*/(local_1c[0]);
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

