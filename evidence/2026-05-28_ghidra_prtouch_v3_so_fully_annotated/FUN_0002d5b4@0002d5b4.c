/* FUN_0002d5b4 @ 0002d5b4 */

void FUN_0002d5b4(int param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_1 + 4),&PyLong_Type);
  if (iVar1 == 0) {
    PyNumber_Remainder(param_1,param_2);
    return;
  }
  uVar2 = *(uint *)(param_1 + 8);
  if (uVar2 + 1 < 3) {
    uVar4 = uVar2;
    if ((uVar2 != 0) && (uVar4 = (uint)*(ushort *)(param_1 + 0xc), uVar2 == 0xffffffff)) {
      uVar4 = -uVar4;
    }
    goto LAB_0002d654;
  }
  switch(uVar2) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    uVar4 = (uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf;
LAB_0002d654:
    uVar2 = uVar4 & 1;
    if ((int)uVar4 < 0) {
      uVar2 = -uVar2;
    }
    uVar4 = uVar2;
    if (uVar2 != 0) {
      uVar4 = 1;
    }
    PyLong_FromLong(uVar2 + (uVar4 & uVar2 >> 0x1f) * 2);
    return;
  case 3:
    goto LAB_0002d73c;
  case 4:
LAB_0002d73c:
    uVar2 = (uint)*(ushort *)(param_1 + 0xc);
    uVar4 = 0;
    goto LAB_0002d6d0;
  case 0xfffffffc:
    uVar4 = (uint)*(ushort *)(param_1 + 0x12) << 0xf | (uint)*(ushort *)(param_1 + 0x10);
    goto LAB_0002d690;
  case 0xfffffffd:
    uVar4 = (uint)*(ushort *)(param_1 + 0x10);
LAB_0002d690:
    uVar3 = (uVar4 << 0xf | (uint)*(ushort *)(param_1 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_1 + 0xc);
    uVar2 = -uVar3;
    uVar4 = -(((uVar4 >> 0x11) << 0xf | (uVar4 << 0xf) >> 0x11) + (uint)(uVar3 != 0));
LAB_0002d6d0:
    uVar2 = uVar2 & 1;
    uVar4 = uVar4 & 0x80000000;
    if (uVar4 != 0) {
      uVar4 = uVar2 - 1 | 0xfffffffe;
      uVar2 = uVar4 + 1;
      uVar4 = (0xfffffffe < uVar4) - 1;
    }
    uVar3 = (uint)(uVar2 != 0 || uVar4 != 0) & uVar4 >> 0x1f;
    PyLong_FromLongLong(uVar3 * 2 + uVar2,
                        CARRY4(uVar3,uVar3) + uVar4 + (uint)CARRY4(uVar3 * 2,uVar2));
    return;
  case 0xfffffffe:
    uVar4 = -((uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf);
    goto LAB_0002d654;
  case 0xffffffff:
  }
                    /* WARNING: Could not recover jumptable at 0x0002d7dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PyExc_StopIteration + 0xc))(param_1,param_2);
  return;
}

