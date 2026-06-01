/* FUN_0002a638 @ 0002a638 */

int FUN_0002a638(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0x28);
  if (*(char *)(param_1 + 0x40) == '\0') {
    if (iVar2 == 0) {
      iVar2 = FUN_0002a4f4(param_1,&_Py_NoneStruct);
      return iVar2;
    }
    *(undefined1 *)(param_1 + 0x40) = 1;
    iVar3 = *(int *)(iVar2 + 4);
    if (iVar3 == DAT_0015dac4) {
      iVar2 = FUN_0002a638(iVar2);
    }
    else {
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar3,&PyGen_Type,0x278,&PyGen_Type,param_1,&PyGen_Type,param_3);
      if (iVar1 == 0) {
        iVar2 = (**(code **)(iVar3 + 0x70))(iVar2);
      }
      else {
        iVar2 = _PyGen_Send(iVar2,0);
      }
    }
    *(undefined1 *)(param_1 + 0x40) = 0;
    if (iVar2 == 0) {
      iVar2 = FUN_0002a5e4(param_1);
      return iVar2;
    }
  }
  else {
    FUN_00029e8c();
    iVar2 = 0;
  }
  return iVar2;
}

