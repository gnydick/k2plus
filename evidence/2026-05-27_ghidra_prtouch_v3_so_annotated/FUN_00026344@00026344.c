/* FUN_00026344 @ 00026344 */

int FUN_00026344(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = param_2 + -1;
  if ((iVar3 < 0) || (param_3 <= *(int *)(param_1 + iVar3 * 8 + 4))) {
    param_2 = 0;
    iVar2 = 0;
    if (0 < iVar3) {
      do {
        iVar1 = iVar2 + (iVar3 - iVar2 >> 1);
        iVar5 = *(int *)(param_1 + iVar1 * 8 + 4);
        iVar4 = iVar1;
        if (iVar5 <= param_3) {
          if (param_3 <= iVar5) {
            return iVar1;
          }
          iVar2 = iVar1 + 1;
          iVar4 = iVar3;
        }
        iVar3 = iVar4;
      } while (iVar2 < iVar4);
      if (*(int *)(param_1 + iVar1 * 8 + 4) < param_3) {
        iVar1 = iVar1 + 1;
      }
      return iVar1;
    }
    if (*(int *)(param_1 + 4) < param_3) {
      param_2 = 1;
    }
  }
  return param_2;
}

