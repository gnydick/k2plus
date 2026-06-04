/* FUN_08017730 @ 08017730 (depth 2) */

undefined4 FUN_08017730(char *param_1,uint param_2)

{
  uint uVar1;
  
  if (*param_1 == -9) {
    uVar1 = (uint)(byte)param_1[1];
    if ((((uVar1 == 0xff) || (uVar1 == 0xfe)) || (uVar1 == param_2)) &&
       ((byte)param_1[2] - 3 < 0x62)) {
      return 1;
    }
  }
  else {
    FUN_0802cd4c(&DAT_08017a98);
    FUN_0802cd4c(s_error_package_>head_is__02X_08017ab4,*param_1);
    FUN_0802cd4c(&DAT_08017ad4);
  }
  return 0;
}

