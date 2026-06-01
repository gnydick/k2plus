/* FUN_00026b50 @ 00026b50 */

uint FUN_00026b50(undefined4 param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = PySequence_Contains(param_2,param_1);
  if ((int)uVar1 < 0) {
    return uVar1;
  }
  return (uint)((param_3 == 2) == uVar1);
}

