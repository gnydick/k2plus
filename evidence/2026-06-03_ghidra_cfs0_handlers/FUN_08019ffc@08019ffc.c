/* FUN_08019ffc @ 08019ffc (depth 1) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08019ffc(int param_1,int param_2,int param_3)

{
  FUN_0801d078((int)(char)param_1,param_2 != 0);
  FUN_0801ce20((int)(char)param_1,param_3);
  if (param_3 != 0) {
    *(char *)(_DAT_0801a100 + param_1) = (char)param_2;
  }
  return 0;
}

