/* FUN_00029e08 @ 00029e08 */

void FUN_00029e08(undefined4 *param_1)

{
  do {
    if ((undefined *)*param_1 != (undefined *)0x0 && (undefined *)*param_1 != &_Py_NoneStruct) {
      return;
    }
    param_1 = (undefined4 *)param_1[3];
  } while (param_1 != (undefined4 *)0x0);
  return;
}

