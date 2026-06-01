/* FUN_000260f8 @ 000260f8 */

int FUN_000260f8(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if ((*(int *)(param_1 + 0x34) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x34),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x10) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x10),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x1c) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x1c),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x20) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x20),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x24) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x24),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x28) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x28),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x2c) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x2c),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x30) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x30),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x38) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x38),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x4c) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x4c),param_3), iVar3 != 0)) {
    return iVar3;
  }
  if ((*(int *)(param_1 + 0x50) != 0) &&
     (iVar3 = (*param_2)(*(int *)(param_1 + 0x50),param_3), iVar3 != 0)) {
    return iVar3;
  }
  iVar3 = *(int *)(param_1 + 0x3c);
  if (iVar3 != 0) {
    for (iVar2 = 0; iVar2 < *(int *)(param_1 + 0x40); iVar2 = iVar2 + 1) {
      iVar1 = *(int *)(iVar3 + iVar2 * 4);
      if ((iVar1 != 0) && (iVar1 = (*param_2)(iVar1,param_3), iVar1 != 0)) {
        return iVar1;
      }
    }
  }
  return 0;
}

