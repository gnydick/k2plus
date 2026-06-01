/* FUN_0002c5d4 @ 0002c5d4 (depth 1) */

undefined4 FUN_0002c5d4(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_s1;
  double dVar3;
  
  uVar2 = *(undefined4 *)(param_2 + 4);
  iVar1 = FUN_00027688(uVar2,&PyFloat_Type);
  if (iVar1 != 0) {
    dVar3 = *(double *)(param_2 + 8);
    goto joined_r0x0002c720;
  }
  iVar1 = FUN_00027688(uVar2,&PyLong_Type);
  if (iVar1 == 0) {
    uVar2 = PyNumber_TrueDivide(param_1,param_2);
    return uVar2;
  }
  switch(*(int *)(param_2 + 8)) {
  case 0:
    goto LAB_0002c634;
  case 1:
    dVar3 = (double)*(ushort *)(param_2 + 0xc);
    break;
  case 2:
LAB_0002c6c0:
    dVar3 = (double)(longlong)
                    (int)((uint)*(ushort *)(param_2 + 0xc) | (uint)*(ushort *)(param_2 + 0xe) << 0xf
                         );
    if (*(int *)(param_2 + 8) == -2) {
LAB_0002c6a8:
      dVar3 = -dVar3;
    }
    break;
  case -2:
    goto LAB_0002c6c0;
  case -1:
    dVar3 = (double)*(ushort *)(param_2 + 0xc);
    goto LAB_0002c6a8;
  default:
    uVar2 = PyLong_AsDouble(param_2);
    dVar3 = (double)CONCAT44(extraout_s1,uVar2);
    if (dVar3 == -1.0) {
      iVar1 = PyErr_Occurred();
      if (iVar1 != 0) {
        return 0;
      }
      goto LAB_0002c750;
    }
  }
joined_r0x0002c720:
  if (dVar3 != 0.0) {
LAB_0002c750:
    uVar2 = PyFloat_FromDouble(SUB84(60.0 / dVar3,0));
    return uVar2;
  }
LAB_0002c634:
  PyErr_SetString(PyExc_ZeroDivisionError,"float division by zero");
  return 0;
}

