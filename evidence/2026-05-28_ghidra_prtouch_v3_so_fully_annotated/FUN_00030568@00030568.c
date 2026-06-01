/* FUN_00030568 @ 00030568 */

int FUN_00030568(int param_1,undefined *param_2,undefined4 param_3)

{
  int iVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = *(int *)(param_1 + 0x28);
  if (*(char *)(param_1 + 0x40) != '\0') {
    FUN_00029e8c();
    return 0;
  }
  if (iVar3 == 0) {
    FUN_0002a4f4();
    goto LAB_000305e0;
  }
  *(undefined1 *)(param_1 + 0x40) = 1;
  iVar4 = *(int *)(iVar3 + 4);
  if (iVar4 == DAT_0015dac4) {
    iVar3 = FUN_00030568(iVar3);
  }
  else {
    iVar5 = param_1;
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar4,&PyGen_Type,param_3,&PyGen_Type,param_1,&PyGen_Type,param_3);
    if (iVar1 == 0) {
      puVar2 = &PyCoro_Type;
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar4,&PyCoro_Type);
      if (iVar1 == 0) {
        if (param_2 == &_Py_NoneStruct) {
          iVar3 = (**(code **)(iVar4 + 0x70))(iVar3);
        }
        else {
          iVar3 = FUN_0003038c(iVar3,DAT_0015e014/*=send*/,param_2,&DAT_0015ebf0/*=\nGAS_CAL=\n%s\n\nSRC_MATX=\n%s\n\nEXT_MATX=\n%s\n\nGAS_M...*/,iVar5,puVar2);
        }
        goto LAB_000305c8;
      }
    }
    if (param_2 == &_Py_NoneStruct) {
      param_2 = (undefined *)0x0;
    }
    iVar3 = _PyGen_Send(iVar3,param_2);
  }
LAB_000305c8:
  *(undefined1 *)(param_1 + 0x40) = 0;
  if (iVar3 != 0) {
    return iVar3;
  }
  FUN_0002a5e4(param_1);
LAB_000305e0:
  iVar3 = FUN_0002a724();
  return iVar3;
}

