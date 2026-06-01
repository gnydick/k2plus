/* FUN_00027788 @ 00027788 */

uint FUN_00027788(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_1 + 4),&PyLong_Type,0x2b8,&PyLong_Type,param_1,
                       &PyLong_Type,param_3);
  if (iVar1 == 0) {
    iVar1 = PyNumber_Index(param_1);
    if (iVar1 == 0) {
      uVar2 = 0xffffffff;
    }
    else {
      uVar2 = PyLong_AsSsize_t();
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
    }
  }
  else {
    uVar3 = *(uint *)(param_1 + 8);
    if (uVar3 + 1 < 3) {
      uVar2 = uVar3;
      if ((uVar3 != 0) && (uVar2 = (uint)*(ushort *)(param_1 + 0xc), uVar3 == 0xffffffff)) {
        uVar2 = -uVar2;
      }
    }
    else if (uVar3 == 0xfffffffe) {
      uVar2 = -((uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf);
    }
    else {
      if (uVar3 != 2) {
        uVar2 = PyLong_AsSsize_t(param_1);
        return uVar2;
      }
      uVar2 = (uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf;
    }
  }
  return uVar2;
}

