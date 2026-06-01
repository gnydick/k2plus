/* FUN_000abbb0 @ 000abbb0 */

undefined4 FUN_000abbb0(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  double in_d0;
  undefined4 extraout_s1;
  double dVar3;
  
  uVar2 = *(undefined4 *)(param_1 + 4);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyFloat_Type);
  if (iVar1 != 0) {
    dVar3 = *(double *)(param_1 + 8);
    goto LAB_000abc60;
  }
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyLong_Type);
  if (iVar1 == 0) {
    uVar2 = PyNumber_TrueDivide(param_1,param_2);
    return uVar2;
  }
  switch(*(int *)(param_1 + 8)) {
  case 0:
    dVar3 = 0.0;
    break;
  case 1:
    dVar3 = (double)*(ushort *)(param_1 + 0xc);
    break;
  case 2:
LAB_000abc74:
    dVar3 = (double)(longlong)
                    (int)((uint)*(ushort *)(param_1 + 0xc) | (uint)*(ushort *)(param_1 + 0xe) << 0xf
                         );
    if (*(int *)(param_1 + 8) == -2) {
LAB_000abc4c:
      dVar3 = -dVar3;
    }
    break;
  case -2:
    goto LAB_000abc74;
  case -1:
    dVar3 = (double)*(ushort *)(param_1 + 0xc);
    goto LAB_000abc4c;
  default:
    uVar2 = PyLong_AsDouble(param_1);
    dVar3 = (double)CONCAT44(extraout_s1,uVar2);
    if ((dVar3 == -1.0) && (iVar1 = PyErr_Occurred(), iVar1 != 0)) {
      return 0;
    }
  }
LAB_000abc60:
  uVar2 = PyFloat_FromDouble(SUB84(dVar3 / in_d0,0));
  return uVar2;
}

