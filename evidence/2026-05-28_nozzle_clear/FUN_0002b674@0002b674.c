/* FUN_0002b674 @ 0002b674 (depth 1) */

undefined4 FUN_0002b674(undefined4 param_1,int *param_2,int param_3,int param_4,undefined4 param_5)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c [2];
  
  piVar4 = param_2 + param_4;
  local_34 = 0;
  local_30 = 0;
  local_2c[0] = 0;
LAB_0002b6b8:
  do {
    iVar1 = PyDict_Next(param_1,local_2c,&local_34,&local_30);
    piVar3 = piVar4;
    if (iVar1 == 0) {
      return 0;
    }
    do {
      piVar2 = piVar3;
      if ((int *)*piVar2 == (int *)0x0) {
        iVar1 = FUN_00029378(*(undefined4 *)(*(int *)(local_34 + 4) + 0x54),0x10000000);
        piVar3 = piVar4;
        if (iVar1 == 0) {
          PyErr_Format(PyExc_TypeError,"%.200s() keywords must be strings",param_5);
          return 0xffffffff;
        }
        goto LAB_0002b744;
      }
      piVar3 = piVar2 + 1;
    } while (*(int *)*piVar2 != local_34);
    *(undefined4 *)((int)piVar2 + (param_3 - (int)param_2)) = local_30;
  } while( true );
  while (iVar1 != 0) {
LAB_0002b744:
    do {
      piVar2 = piVar3;
      piVar3 = piVar2 + 1;
      if ((int *)*piVar2 == (int *)0x0) goto LAB_0002b770;
      iVar1 = *(int *)*piVar2;
      if (iVar1 == local_34) goto LAB_0002b764;
    } while (*(int *)(iVar1 + 8) != *(int *)(local_34 + 8));
    iVar1 = PyUnicode_Compare();
    if (iVar1 < 0) {
      iVar1 = PyErr_Occurred();
      if (iVar1 != 0) {
        return 0xffffffff;
      }
      goto LAB_0002b744;
    }
  }
LAB_0002b764:
  *(undefined4 *)((int)piVar2 + (param_3 - (int)param_2)) = local_30;
LAB_0002b770:
  if (*piVar2 == 0) goto LAB_0002b77c;
  goto LAB_0002b6b8;
LAB_0002b77c:
  if (piVar4 == param_2) {
    PyErr_Format(PyExc_TypeError,"%s() got an unexpected keyword argument \'%U\'",param_5);
    return 0xffffffff;
  }
  piVar3 = (int *)*param_2;
  param_2 = param_2 + 1;
  iVar1 = *piVar3;
  if (iVar1 == local_34) {
LAB_0002b7c0:
    FUN_000265c8(param_5,local_34);
    return 0xffffffff;
  }
  if (*(int *)(iVar1 + 8) == *(int *)(local_34 + 8)) {
    iVar1 = PyUnicode_Compare(iVar1,local_34);
    if (iVar1 < 0) {
      iVar1 = PyErr_Occurred();
      if (iVar1 != 0) {
        return 0xffffffff;
      }
    }
    else if (iVar1 == 0) goto LAB_0002b7c0;
  }
  goto LAB_0002b77c;
}

