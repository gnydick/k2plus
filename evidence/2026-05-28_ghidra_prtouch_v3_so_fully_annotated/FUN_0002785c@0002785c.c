/* FUN_0002785c @ 0002785c */

uint FUN_0002785c(undefined *param_1,undefined *param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint *__s1;
  uint *__s2;
  uint uVar6;
  bool bVar7;
  
  if (param_1 == param_2) {
LAB_00027a1c:
    bVar7 = param_3 == 2;
  }
  else {
    uVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_1 + 4),&PyUnicode_Type,param_3,&PyUnicode_Type,
                         param_1);
    uVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyUnicode_Type);
    if ((uVar3 & uVar4) == 0) {
      if (param_1 == &_Py_NoneStruct) {
        uVar4 = uVar4 & 1;
      }
      else {
        uVar4 = 0;
      }
      if (param_2 == &_Py_NoneStruct) {
        uVar3 = uVar3 & 1;
      }
      else {
        uVar3 = 0;
      }
      if (uVar4 == 0 && uVar3 == 0) {
        iVar5 = PyObject_RichCompare(param_1,param_2);
        if (iVar5 == 0) {
          return 0xffffffff;
        }
        uVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
        FUN_00026bb0/*=Py_DECREF*/(iVar5);
        return uVar3;
      }
    }
    else {
      if (((-1 < (char)param_1[0x10]) && (iVar5 = _PyUnicode_Ready(param_1), iVar5 < 0)) ||
         ((-1 < (char)param_2[0x10] && (iVar5 = _PyUnicode_Ready(param_2), iVar5 < 0)))) {
        return 0xffffffff;
      }
      iVar5 = *(int *)(param_1 + 8);
      if (*(int *)(param_2 + 8) == iVar5) {
        uVar3 = *(int *)(param_2 + 0xc) + 1;
        if (uVar3 != 0) {
          uVar3 = 1;
        }
        if ((uVar3 & (*(int *)(param_1 + 0xc) != *(int *)(param_2 + 0xc) &&
                     *(int *)(param_1 + 0xc) != -1)) == 0) {
          bVar1 = param_1[0x10];
          bVar2 = param_2[0x10];
          uVar3 = ((uint)bVar1 << 0x1b) >> 0x1d;
          if (((uint)bVar2 << 0x1b) >> 0x1d == uVar3) {
            if ((bVar1 & 0x20) == 0) {
              __s1 = *(uint **)(param_1 + 0x24);
            }
            else if ((bVar1 & 0x40) == 0) {
              __s1 = (uint *)(param_1 + 0x24);
            }
            else {
              __s1 = (uint *)(param_1 + 0x18);
            }
            if ((bVar2 & 0x20) == 0) {
              __s2 = *(uint **)(param_2 + 0x24);
            }
            else if ((bVar2 & 0x40) == 0) {
              __s2 = (uint *)(param_2 + 0x24);
            }
            else {
              __s2 = (uint *)(param_2 + 0x18);
            }
            if (uVar3 == 1) {
              uVar4 = (uint)(byte)*__s1;
              uVar6 = (uint)(byte)*__s2;
            }
            else if (uVar3 == 2) {
              uVar4 = (uint)(ushort)*__s1;
              uVar6 = (uint)(ushort)*__s2;
            }
            else {
              uVar4 = *__s1;
              uVar6 = *__s2;
            }
            if (uVar6 == uVar4) {
              if (iVar5 != 1) {
                iVar5 = memcmp(__s1,__s2,uVar3 * iVar5);
                if (param_3 == 2) {
                  return (uint)(iVar5 == 0);
                }
                if (iVar5 != 0) {
                  return 1;
                }
                return 0;
              }
              goto LAB_00027a1c;
            }
          }
        }
      }
    }
    bVar7 = param_3 == 3;
  }
  return (uint)bVar7;
}

