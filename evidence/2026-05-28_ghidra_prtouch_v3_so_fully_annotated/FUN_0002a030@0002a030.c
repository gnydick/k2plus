/* FUN_0002a030 @ 0002a030 */

void FUN_0002a030(int param_1,undefined4 param_2,uint param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int extraout_r2;
  uint uVar4;
  code *pcVar5;
  undefined4 uVar6;
  
  uVar6 = *(undefined4 *)(param_1 + 4);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&PyLong_Type,param_3,0x2b8,param_1,param_2);
  if (iVar1 == 0) {
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&PyFloat_Type);
    if (iVar1 != 0) {
      PyFloat_FromDouble(SUB84((double)(longlong)extraout_r2 + *(double *)(param_1 + 8),0));
      return;
    }
    iVar1 = 0x260;
    if (param_4 != 0) {
      iVar1 = 0x25c;
    }
    pcVar5 = *(code **)((int)&__DT_PLTGOT + iVar1);
    goto LAB_0002a1f4;
  }
  uVar2 = *(uint *)(param_1 + 8);
  if (uVar2 + 1 < 3) {
    uVar4 = uVar2;
    if ((uVar2 != 0) && (uVar4 = (uint)*(ushort *)(param_1 + 0xc), uVar2 == 0xffffffff)) {
      uVar4 = -uVar4;
    }
    goto LAB_0002a0dc;
  }
  switch(uVar2) {
  case 0:
    break;
  case 1:
    break;
  case 2:
    uVar4 = (uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf;
LAB_0002a0dc:
    PyLong_FromLong(param_3 + uVar4);
    return;
  case 3:
    uVar2 = (uint)*(ushort *)(param_1 + 0x10);
    goto LAB_0002a160;
  case 4:
    uVar2 = (uint)*(ushort *)(param_1 + 0x12) << 0xf | (uint)*(ushort *)(param_1 + 0x10);
LAB_0002a160:
    uVar4 = (uVar2 >> 0x11) << 0xf | (uVar2 << 0xf) >> 0x11;
    uVar2 = (uVar2 << 0xf | (uint)*(ushort *)(param_1 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_1 + 0xc);
    goto LAB_0002a144;
  case 0xfffffffc:
    uVar4 = (uint)*(ushort *)(param_1 + 0x12) << 0xf | (uint)*(ushort *)(param_1 + 0x10);
    goto LAB_0002a104;
  case 0xfffffffd:
    uVar4 = (uint)*(ushort *)(param_1 + 0x10);
LAB_0002a104:
    uVar3 = (uVar4 << 0xf | (uint)*(ushort *)(param_1 + 0xe)) << 0xf |
            (uint)*(ushort *)(param_1 + 0xc);
    uVar2 = -uVar3;
    uVar4 = -(((uVar4 >> 0x11) << 0xf | (uVar4 << 0xf) >> 0x11) + (uint)(uVar3 != 0));
LAB_0002a144:
    PyLong_FromLongLong(uVar2 + param_3,uVar4 + ((int)param_3 >> 0x1f) + (uint)CARRY4(uVar2,param_3)
                       );
    return;
  case 0xfffffffe:
    uVar4 = -((uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf);
    goto LAB_0002a0dc;
  case 0xffffffff:
  }
  pcVar5 = (code *)*PyExc_StopIteration;
LAB_0002a1f4:
  (*pcVar5)(param_1,param_2);
  return;
}

