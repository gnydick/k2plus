/* FUN_000262d4 @ 000262d4 */

void FUN_000262d4(uint *param_1,int *param_2,int *param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = *param_1;
  iVar3 = *param_3;
  iVar1 = *param_2;
  if ((int)uVar2 < 0) {
    uVar2 = uVar2 + iVar3 & ~((int)(uVar2 + iVar3) >> 0x1f);
  }
  if (iVar1 < 0) {
    iVar1 = iVar1 + iVar3;
  }
  else if (iVar3 <= iVar1) {
    iVar1 = iVar3;
  }
  *param_3 = iVar1 - uVar2;
  *param_1 = uVar2;
  *param_2 = iVar1;
  return;
}

