/* FUN_000262b4 @ 000262b4 */

int FUN_000262b4(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_1 - param_2 * (param_1 / (int)param_2);
  uVar2 = param_2 ^ uVar1;
  if (uVar1 != 0) {
    uVar1 = 1;
  }
  return param_1 / (int)param_2 - (uVar1 & uVar2 >> 0x1f);
}

