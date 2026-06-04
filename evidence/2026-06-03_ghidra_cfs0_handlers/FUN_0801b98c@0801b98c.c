/* FUN_0801b98c @ 0801b98c (depth 2) */

undefined4 FUN_0801b98c(undefined4 param_1,undefined1 *param_2,int param_3)

{
  undefined1 uVar1;
  
  switch(param_1) {
  case 0:
    if (param_3 != 0) {
      return 1;
    }
    uVar1 = 4;
    break;
  case 1:
    uVar1 = 0;
    break;
  case 2:
    uVar1 = 1;
    break;
  default:
    return 1;
  case 4:
    uVar1 = 2;
    break;
  case 8:
    uVar1 = 3;
  }
  *param_2 = uVar1;
  DAT_0801bbf0[2] = *DAT_0801bbf0;
  return 0;
}

