/* FUN_0002c78c @ 0002c78c */

int FUN_0002c78c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_001558a4,*DAT_001558a8,param_3,DAT_001558a8,param_1,param_2);
  if (iVar1 == 0) {
    iVar2 = -1;
  }
  else {
    DAT_001558b0 = iVar1;
    iVar2 = FUN_00026414(*(undefined4 *)(iVar1 + 4),&PyMethodDescr_Type);
    if (iVar2 != 0) {
      iVar2 = 0;
      DAT_001558ac = *(undefined4 *)(*(int *)(iVar1 + 0x14) + 4);
      DAT_001558b4 = *(uint *)(*(int *)(iVar1 + 0x14) + 8) & 0xffffff8f;
    }
  }
  return iVar2;
}

