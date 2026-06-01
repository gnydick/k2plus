/* FUN_00028374 @ 00028374 */

undefined8 * FUN_00028374(int param_1)

{
  undefined8 *puVar1;
  
  if (DAT_0015da44 < 1 || *(int *)(param_1 + 0x10) != 0xc) {
                    /* WARNING: Could not recover jumptable at 0x000283b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    puVar1 = (undefined8 *)(**(code **)(param_1 + 0x98))(param_1,0);
    return puVar1;
  }
  DAT_0015da44 = DAT_0015da44 + -1;
  puVar1 = *(undefined8 **)(&DAT_0015da48 + DAT_0015da44 * 4);
  *puVar1 = 0;
  *(undefined8 *)((int)puVar1 + 4) = 0;
  FUN_00027fc0(puVar1,param_1);
  PyObject_GC_Track(puVar1);
  return puVar1;
}

