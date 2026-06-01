/* FUN_00027ffc @ 00027ffc */

undefined8 * FUN_00027ffc(int param_1)

{
  undefined8 *puVar1;
  
  if (DAT_0015d948 < 1 || *(int *)(param_1 + 0x10) != 0x14) {
                    /* WARNING: Could not recover jumptable at 0x00028038. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar1 = (undefined8 *)(**(code **)(param_1 + 0x98))(param_1,0);
    return puVar1;
  }
  DAT_0015d948 = DAT_0015d948 + -1;
  puVar1 = *(undefined8 **)(&DAT_0015d94c + DAT_0015d948 * 4);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(undefined8 *)((int)puVar1 + 0xc) = 0;
  FUN_00027fc0(puVar1,param_1);
  PyObject_GC_Track(puVar1);
  return puVar1;
}

