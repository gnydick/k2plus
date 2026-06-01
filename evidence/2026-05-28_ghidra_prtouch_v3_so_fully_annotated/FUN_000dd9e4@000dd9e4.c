/* FUN_000dd9e4 @ 000dd9e4 */

void FUN_000dd9e4(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  
  uVar5 = *(undefined4 *)(param_2 + 4);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar5,&PyLong_Type,param_3,0x2b8,param_1,param_2);
  if (iVar1 == 0) {
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar5,&PyFloat_Type);
    if (iVar1 != 0) {
      PyFloat_FromDouble(SUB84(1.0 - *(double *)(param_2 + 8),0));
      return;
    }
    PyNumber_Subtract(param_1,param_2);
    return;
  }
  uVar2 = *(uint *)(param_2 + 8);
  if (uVar2 + 1 < 3) {
    uVar4 = uVar2;
    if ((uVar2 != 0) && (uVar4 = (uint)*(ushort *)(param_2 + 0xc), uVar2 == 0xffffffff)) {
      uVar4 = -uVar4;
    }
    goto LAB_000dda88;
  }
  switch(uVar2) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    uVar4 = (uint)*(ushort *)(param_2 + 0xc) | (uint)*(ushort *)(param_2 + 0xe) << 0xf;
LAB_000dda88:
    PyLong_FromLong(1 - uVar4);
    return;
  case 3:
    uVar2 = (uint)*(ushort *)(param_2 + 0x10);
    goto LAB_000ddb1c;
  case 4:
    uVar2 = (uint)*(ushort *)(param_2 + 0x12) << 0xf | (uint)*(ushort *)(param_2 + 0x10);
LAB_000ddb1c:
    uVar4 = (uVar2 >> 0x11) << 0xf | (uVar2 << 0xf) >> 0x11;
    uVar2 = (uVar2 << 0xf | (uint)*(ushort *)(param_2 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_2 + 0xc);
    goto LAB_000ddaf0;
  case 0xfffffffc:
    uVar4 = (uint)*(ushort *)(param_2 + 0x12) << 0xf | (uint)*(ushort *)(param_2 + 0x10);
    goto LAB_000ddab0;
  case 0xfffffffd:
    uVar4 = (uint)*(ushort *)(param_2 + 0x10);
LAB_000ddab0:
    uVar3 = (uVar4 << 0xf | (uint)*(ushort *)(param_2 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_2 + 0xc);
    uVar2 = -uVar3;
    uVar4 = -(((uVar4 >> 0x11) << 0xf | (uVar4 << 0xf) >> 0x11) + (uint)(uVar3 != 0));
LAB_000ddaf0:
    PyLong_FromLongLong(1 - uVar2,-(uVar4 + (1 < uVar2)));
    return;
  case 0xfffffffe:
    uVar4 = -((uint)*(ushort *)(param_2 + 0xc) | (uint)*(ushort *)(param_2 + 0xe) << 0xf);
    goto LAB_000dda88;
  case 0xffffffff:
  }
                    /* WARNING: Could not recover jumptable at 0x000ddbc0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PyExc_StopIteration + 4))(param_1,param_2);
  return;
}

