/* FUN_0001e128 @ 0001e128 */

undefined4 FUN_0001e128(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)PyObject_Malloc(4);
  *(undefined4 **)(param_1 + 0x3c) = puVar2;
  if (puVar2 == (undefined4 *)0x0) {
    uVar1 = PyErr_NoMemory();
    return uVar1;
  }
  *puVar2 = 0;
  *(undefined4 *)(param_1 + 0x40) = 1;
  *(undefined4 *)(param_1 + 0x44) = 4;
  return *(undefined4 *)(param_1 + 0x3c);
}

