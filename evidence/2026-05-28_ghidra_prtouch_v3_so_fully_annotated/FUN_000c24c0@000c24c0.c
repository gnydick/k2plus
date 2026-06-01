/* FUN_000c24c0 @ 000c24c0 */

void FUN_000c24c0(undefined4 param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int extraout_r2;
  uint uVar4;
  undefined4 uVar5;
  
  uVar5 = *(undefined4 *)(param_2 + 4);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar5,&PyLong_Type,param_3,0x2b8,param_1,param_2,param_3);
  if (iVar1 == 0) {
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar5,&PyFloat_Type);
    if (iVar1 != 0) {
      PyFloat_FromDouble(SUB84((double)(longlong)extraout_r2 + *(double *)(param_2 + 8),0));
      return;
    }
    PyNumber_Add(param_1,param_2);
    return;
  }
  uVar2 = *(uint *)(param_2 + 8);
  if (uVar2 + 1 < 3) {
    uVar4 = uVar2;
    if ((uVar2 != 0) && (uVar4 = (uint)*(ushort *)(param_2 + 0xc), uVar2 == 0xffffffff)) {
      uVar4 = -uVar4;
    }
    goto LAB_000c2568;
  }
  switch(uVar2) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    uVar4 = (uint)*(ushort *)(param_2 + 0xc) | (uint)*(ushort *)(param_2 + 0xe) << 0xf;
LAB_000c2568:
    PyLong_FromLong(param_3 + uVar4);
    return;
  case 3:
    uVar2 = (uint)*(ushort *)(param_2 + 0x10);
    goto LAB_000c25ec;
  case 4:
    uVar2 = (uint)*(ushort *)(param_2 + 0x12) << 0xf | (uint)*(ushort *)(param_2 + 0x10);
LAB_000c25ec:
    uVar4 = (uVar2 >> 0x11) << 0xf | (uVar2 << 0xf) >> 0x11;
    uVar2 = (uVar2 << 0xf | (uint)*(ushort *)(param_2 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_2 + 0xc);
    goto LAB_000c25d0;
  case 0xfffffffc:
    uVar4 = (uint)*(ushort *)(param_2 + 0x12) << 0xf | (uint)*(ushort *)(param_2 + 0x10);
    goto LAB_000c2590;
  case 0xfffffffd:
    uVar4 = (uint)*(ushort *)(param_2 + 0x10);
LAB_000c2590:
    uVar3 = (uVar4 << 0xf | (uint)*(ushort *)(param_2 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_2 + 0xc);
    uVar2 = -uVar3;
    uVar4 = -(((uVar4 >> 0x11) << 0xf | (uVar4 << 0xf) >> 0x11) + (uint)(uVar3 != 0));
LAB_000c25d0:
    PyLong_FromLongLong(uVar2 + param_3,uVar4 + ((int)param_3 >> 0x1f) + (uint)CARRY4(uVar2,param_3)
                       );
    return;
  case 0xfffffffe:
    uVar4 = -((uint)*(ushort *)(param_2 + 0xc) | (uint)*(ushort *)(param_2 + 0xe) << 0xf);
    goto LAB_000c2568;
  case 0xffffffff:
  }
                    /* WARNING: Could not recover jumptable at 0x000c2690. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*PyExc_StopIteration)(param_1,param_2);
  return;
}

