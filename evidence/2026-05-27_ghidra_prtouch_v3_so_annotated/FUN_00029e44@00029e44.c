/* FUN_00029e44 @ 00029e44 */

void FUN_00029e44(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined8 uVar3;
  
  uVar3 = FUN_00029e08(*(undefined4 *)(param_1 + 0x50));
  puVar2 = (undefined4 *)((ulonglong)uVar3 >> 0x20);
  puVar1 = (undefined4 *)uVar3;
  *puVar2 = *puVar1;
  *param_3 = puVar1[1];
  *param_4 = puVar1[2];
  FUN_00027a9c(*puVar2);
  FUN_00027a9c(*param_3);
  FUN_00027a9c(*param_4);
  return;
}

