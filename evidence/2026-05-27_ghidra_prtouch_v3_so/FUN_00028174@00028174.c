/* FUN_00028174 @ 00028174 */

undefined8 * FUN_00028174(int param_1)

{
  undefined8 *puVar1;
  
  if (DAT_0015d990 < 1 || *(int *)(param_1 + 0x10) != 0x18) {
                    /* WARNING: Could not recover jumptable at 0x000281b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar1 = (undefined8 *)(**(code **)(param_1 + 0x98))(param_1,0);
    return puVar1;
  }
  DAT_0015d990 = DAT_0015d990 + -1;
  puVar1 = *(undefined8 **)(&DAT_0015d994 + DAT_0015d990 * 4);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  FUN_00027fc0(puVar1,param_1);
  PyObject_GC_Track(puVar1);
  return puVar1;
}

