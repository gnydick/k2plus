/* FUN_0001d908 @ 0001d908 */

int FUN_0001d908(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  uint uVar7;
  ushort *puVar8;
  uint *puVar9;
  int iVar10;
  int iVar11;
  
  iVar2 = PyObject_GetAttrString(param_2,"__all__",param_3,param_4,param_1,param_2,param_3);
  if (iVar2 == 0) {
    iVar2 = PyErr_ExceptionMatches(PyExc_AttributeError);
    if (iVar2 != 0) {
      PyErr_Clear();
      iVar5 = PyObject_GetAttrString(param_2,"__dict__");
      if (iVar5 == 0) {
        iVar2 = PyErr_ExceptionMatches(PyExc_AttributeError);
        if (iVar2 != 0) {
          PyErr_SetString(PyExc_ImportError,"from-import-* object has no __dict__ and no __all__");
        }
      }
      else {
        iVar2 = PyMapping_Keys();
        FUN_00026bb0/*=Py_DECREF*/(iVar5);
        if (iVar2 != 0) {
          iVar5 = 1;
          goto LAB_0001d9c4;
        }
      }
    }
    iVar10 = -1;
  }
  else {
    iVar5 = 0;
LAB_0001d9c4:
    iVar11 = 0;
    while (iVar3 = PySequence_GetItem(iVar2,iVar11), iVar3 != 0) {
      if (((iVar5 == 0) ||
          (iVar4 = FUN_00029378(*(undefined4 *)(*(int *)(iVar3 + 4) + 0x54),0x10000000), iVar4 == 0)
          ) || (*(int *)(iVar3 + 8) == 0)) {
LAB_0001dadc:
        iVar4 = PyObject_GetAttr(param_2,iVar3);
        if (iVar4 == 0) {
          iVar10 = -1;
        }
        else {
          iVar10 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_1 + 4),&PyDict_Type);
          if (iVar10 == 0) {
            iVar10 = PyObject_SetItem(param_1,iVar3,iVar4);
          }
          else {
            iVar10 = PyDict_SetItem();
          }
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar3);
        FUN_00027104/*=Py_XDECREF*/(iVar4);
        if (iVar10 != 0) goto LAB_0001da04;
      }
      else {
        bVar1 = *(byte *)(iVar3 + 0x10);
        if ((bVar1 & 0x1c) == 4) {
          if ((bVar1 & 0x20) == 0) {
            pbVar6 = *(byte **)(iVar3 + 0x24);
          }
          else if ((bVar1 & 0x40) == 0) {
            pbVar6 = (byte *)(iVar3 + 0x24);
          }
          else {
            pbVar6 = (byte *)(iVar3 + 0x18);
          }
          uVar7 = (uint)*pbVar6;
        }
        else if ((bVar1 & 0x1c) == 8) {
          if ((bVar1 & 0x20) == 0) {
            puVar8 = *(ushort **)(iVar3 + 0x24);
          }
          else if ((bVar1 & 0x40) == 0) {
            puVar8 = (ushort *)(iVar3 + 0x24);
          }
          else {
            puVar8 = (ushort *)(iVar3 + 0x18);
          }
          uVar7 = (uint)*puVar8;
        }
        else {
          if ((bVar1 & 0x20) == 0) {
            puVar9 = *(uint **)(iVar3 + 0x24);
          }
          else if ((bVar1 & 0x40) == 0) {
            puVar9 = (uint *)(iVar3 + 0x24);
          }
          else {
            puVar9 = (uint *)(iVar3 + 0x18);
          }
          uVar7 = *puVar9;
        }
        if (uVar7 != 0x5f) goto LAB_0001dadc;
        FUN_00026bb0/*=Py_DECREF*/(iVar3);
      }
      iVar11 = iVar11 + 1;
    }
    iVar5 = PyErr_ExceptionMatches(PyExc_IndexError);
    if (iVar5 == 0) {
      iVar10 = -1;
    }
    else {
      PyErr_Clear();
      iVar10 = 0;
    }
LAB_0001da04:
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
  }
  return iVar10;
}

