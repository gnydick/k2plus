/* FUN_0002d1e0 @ 0002d1e0 */

void FUN_0002d1e0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14 [2];
  
  local_18 = 0;
  local_14[0] = 0;
  iVar1 = PyArg_UnpackTuple(param_2,"throw",1,3,&local_1c,&local_18,local_14);
  if (iVar1 != 0) {
    FUN_0002d000(param_1,local_1c,local_18,local_14[0],param_2);
  }
  return;
}

