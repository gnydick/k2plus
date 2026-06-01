/* FUN_0002d254 @ 0002d254 */

void FUN_0002d254(int param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_1 + 4),&PyLong_Type);
  if (iVar1 == 0) {
    PyNumber_FloorDivide(param_1,param_2);
    return;
  }
  uVar4 = *(uint *)(param_1 + 8);
  if (uVar4 + 1 < 3) {
    uVar2 = uVar4;
    if ((uVar4 != 0) && (uVar2 = (uint)*(ushort *)(param_1 + 0xc), uVar4 == 0xffffffff)) {
      uVar2 = -uVar2;
    }
    goto LAB_0002d2f4;
  }
  switch(uVar4) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    uVar2 = (uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf;
LAB_0002d2f4:
    uVar4 = uVar2 & 1;
    if ((int)uVar2 < 0) {
      uVar4 = -uVar4;
    }
    uVar3 = uVar4;
    if (uVar4 != 0) {
      uVar3 = 1;
    }
    PyLong_FromLong((int)uVar2 / 2 - (uVar3 & uVar4 >> 0x1f));
    return;
  case 3:
    uVar4 = (uint)*(ushort *)(param_1 + 0x10);
    goto LAB_0002d3ec;
  case 4:
    uVar4 = (uint)*(ushort *)(param_1 + 0x12) << 0xf | (uint)*(ushort *)(param_1 + 0x10);
LAB_0002d3ec:
    uVar2 = (uVar4 >> 0x11) << 0xf | (uVar4 << 0xf) >> 0x11;
    uVar4 = (uVar4 << 0xf | (uint)*(ushort *)(param_1 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_1 + 0xc);
    goto LAB_0002d374;
  case 0xfffffffc:
    uVar2 = (uint)*(ushort *)(param_1 + 0x12) << 0xf | (uint)*(ushort *)(param_1 + 0x10);
    goto LAB_0002d334;
  case 0xfffffffd:
    uVar2 = (uint)*(ushort *)(param_1 + 0x10);
LAB_0002d334:
    uVar3 = (uVar2 << 0xf | (uint)*(ushort *)(param_1 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_1 + 0xc);
    uVar4 = -uVar3;
    uVar2 = -(((uVar2 >> 0x11) << 0xf | (uVar2 << 0xf) >> 0x11) + (uint)(uVar3 != 0));
LAB_0002d374:
    uVar3 = uVar4 & 1;
    uVar5 = uVar2 & 0x80000000;
    iVar1 = uVar2 + CARRY4(uVar4,-((int)uVar2 >> 0x1f));
    uVar4 = uVar4 + -((int)uVar2 >> 0x1f) >> 1 | iVar1 * -0x80000000;
    if (uVar5 != 0) {
      uVar2 = uVar3 - 1 | 0xfffffffe;
      uVar3 = uVar2 + 1;
      uVar5 = (0xfffffffe < uVar2) - 1;
    }
    uVar2 = (uint)(uVar3 != 0 || uVar5 != 0) & uVar5 >> 0x1f;
    PyLong_FromLongLong(uVar4 - uVar2,(iVar1 >> 1) - (uint)(uVar4 < uVar2));
    return;
  case 0xfffffffe:
    uVar2 = -((uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf);
    goto LAB_0002d2f4;
  case 0xffffffff:
  }
                    /* WARNING: Could not recover jumptable at 0x0002d48c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PyExc_StopIteration + 0x74))(param_1,param_2);
  return;
}

