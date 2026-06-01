/* FUN_00045720 @ 00045720 */

undefined * FUN_00045720(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 local_7c;
  int local_78;
  int local_74;
  code *local_70;
  undefined *local_6c;
  int local_68;
  int local_64;
  int local_60;
  code *local_5c;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  undefined *local_2c;
  
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  local_6c = (undefined *)FUN_00028374(DAT_0015cc58,DAT_0015d10c);
  if (local_6c == (undefined *)0x0) {
    uVar11 = 0x1d4f;
    local_6c = &_Py_NoneStruct;
    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
    local_7c = 0x6e;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    iVar2 = 0;
    local_78 = 0;
    local_68 = 0;
    local_64 = 0;
    iVar3 = 0;
    local_74 = 0;
    local_70 = (code *)0;
    goto LAB_000457c8;
  }
  *(undefined4 *)(local_6c + 8) = param_1;
  FUN_00027a8c/*=Py_INCREF*/(param_1);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar1 == 0) {
    local_64 = PyObject_GetItem(param_2,DAT_0015d344/*=ch*/);
  }
  else {
    local_64 = FUN_00029448();
  }
  if (local_64 == 0) {
    local_7c = 0x6f;
    uVar11 = 0x1d5e;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    iVar2 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e194/*=pres_time*/);
  if (iVar2 == 0) {
    local_7c = 0x70;
    uVar11 = 0x1d6a;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  local_40 = FUN_0002e468(iVar2,local_64);
  if (local_40 == 0) {
    local_7c = 0x70;
    uVar11 = 0x1d6c;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_40,DAT_0015e140/*=extend*/);
  if (iVar2 == 0) {
    local_7c = 0x70;
    uVar11 = 0x1d6f;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  local_40 = PyList_New(0);
  if (local_40 == 0) {
    local_7c = 0x70;
    uVar11 = 0x1d72;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015d30c/*=prtouch*/);
  if (iVar3 == 0) {
    local_7c = 0x70;
    uVar11 = 0x1d74;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015d65c/*=unzip_data*/);
  if (local_3c == 0) {
    local_7c = 0x70;
    uVar11 = 0x1d76;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar1 == 0) {
    iVar3 = PyObject_GetItem(param_2,DAT_0015e124/*=ticks*/);
  }
  else {
    iVar3 = FUN_00029448();
  }
  iVar1 = local_3c;
  if (iVar3 == 0) {
    local_7c = 0x70;
    uVar11 = 0x1d79;
    iVar1 = 0;
    iVar4 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    local_78 = 0;
    local_74 = 0;
    local_70 = (code *)0x0;
    local_68 = 0;
    goto LAB_000457c8;
  }
  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
  if (iVar4 == 0) {
    iVar1 = 0;
    iVar10 = 0;
  }
  else {
    iVar10 = *(int *)(iVar1 + 0xc);
    if (iVar10 == 0) {
      iVar1 = 0;
    }
    else {
      iVar8 = *(int *)(iVar1 + 8);
      iVar1 = 1;
      FUN_00027a8c/*=Py_INCREF*/(iVar10);
      FUN_00027a8c/*=Py_INCREF*/(iVar8);
      iVar4 = local_3c;
      local_3c = iVar8;
      FUN_00026bb0/*=Py_DECREF*/(iVar4);
    }
  }
  iVar4 = local_3c;
  iVar9 = iVar1 + 2;
  uVar11 = *(undefined4 *)(local_3c + 4);
  iVar8 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyFunction_Type);
  if (iVar8 == 0) {
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyCFunction_Type);
    if (((iVar4 != 0) || (iVar4 = PyType_IsSubtype(uVar11,&PyCFunction_Type), iVar4 != 0)) &&
       ((*(uint *)(*(int *)(local_3c + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_2c = &_Py_FalseStruct;
      local_34 = iVar10;
      local_30 = iVar3;
      iVar9 = FUN_000260b8(local_3c,&local_30 + -iVar1,iVar9);
      if (iVar9 == 0) {
        local_7c = 0x70;
        uVar11 = 0x1d93;
        iVar1 = 0;
        iVar4 = 0;
        iVar8 = 0;
        local_78 = 0;
        local_74 = 0;
        local_70 = (code *)0x0;
        local_68 = 0;
        goto LAB_000457c8;
      }
      goto LAB_00045b98;
    }
    local_38 = PyTuple_New(iVar9);
    if (local_38 == 0) {
      local_7c = 0x70;
      uVar11 = 0x1d9a;
      iVar1 = 0;
      iVar4 = 0;
      iVar8 = 0;
      iVar9 = 0;
      local_78 = 0;
      local_74 = 0;
      local_70 = (code *)0x0;
      local_68 = 0;
      goto LAB_000457c8;
    }
    if (iVar10 != 0) {
      *(int *)(local_38 + 0xc) = iVar10;
    }
    *(int *)(local_38 + iVar9 * 4 + 4) = iVar3;
    FUN_00027a8c/*=Py_INCREF*/(&_Py_FalseStruct);
    *(undefined **)(local_38 + iVar1 * 4 + 0x10) = &_Py_FalseStruct;
    iVar9 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_3c,local_38,0);
    if (iVar9 == 0) {
      local_7c = 0x70;
      uVar11 = 0x1da5;
      iVar1 = 0;
      iVar4 = 0;
      iVar8 = 0;
      iVar3 = 0;
      iVar10 = 0;
      local_78 = 0;
      local_74 = 0;
      local_70 = (code *)0x0;
      local_68 = 0;
      goto LAB_000457c8;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_38);
    local_38 = 0;
  }
  else {
    local_2c = &_Py_FalseStruct;
    local_34 = iVar10;
    local_30 = iVar3;
    iVar9 = FUN_0002e684(iVar4,&local_30 + -iVar1,iVar9);
    if (iVar9 == 0) {
      local_7c = 0x70;
      uVar11 = 0x1d8a;
      iVar1 = 0;
      iVar4 = 0;
      iVar8 = 0;
      local_78 = 0;
      local_68 = 0;
      local_74 = 0;
      local_70 = (code *)0;
      goto LAB_000457c8;
    }
LAB_00045b98:
    FUN_00027104/*=Py_XDECREF*/(iVar10);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar9,1);
  if (local_3c != 0) {
    FUN_00026bb0/*=Py_DECREF*/(iVar9);
    iVar9 = local_3c;
    uVar11 = *(undefined4 *)(local_3c + 4);
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
    if ((iVar1 == 0) && (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar1 == 0)) {
      iVar9 = PyObject_GetIter(iVar9);
      if (iVar9 == 0) {
        local_7c = 0x70;
        uVar11 = 0x1db1;
        iVar1 = 0;
        iVar4 = 0;
        iVar8 = 0;
        iVar3 = 0;
        iVar10 = 0;
        local_78 = 0;
        local_74 = 0;
        local_70 = (code *)0x0;
        local_68 = 0;
        goto LAB_000457c8;
      }
      local_70 = *(code **)(*(int *)(iVar9 + 4) + 0x70);
      if (local_70 == (code *)0x0) {
        local_7c = 0x70;
        uVar11 = 0x1db3;
        iVar1 = 0;
        iVar4 = 0;
        iVar8 = 0;
        iVar3 = 0;
        iVar10 = 0;
        local_78 = 0;
        local_74 = 0;
        local_70 = (code *)0x0;
        local_68 = 0;
        goto LAB_000457c8;
      }
      local_78 = -1;
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/(iVar9);
      local_78 = 0;
      local_70 = (code *)0x0;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_68 = 0;
LAB_00045c64:
    local_3c = 0;
    if (local_70 == (code *)0x0) {
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar9 + 4),&PyList_Type);
      if (iVar1 == 0) {
        if (*(int *)(iVar9 + 8) <= local_78) goto LAB_00045ed8;
        local_3c = *(int *)(iVar9 + local_78 * 4 + 0xc);
      }
      else {
        if (*(int *)(iVar9 + 8) <= local_78) goto LAB_00045ed8;
        local_3c = *(int *)(*(int *)(iVar9 + 0xc) + local_78 * 4);
      }
      FUN_00027a8c/*=Py_INCREF*/();
      local_78 = local_78 + 1;
    }
    else {
      local_3c = (*local_70)(iVar9);
      if (local_3c == 0) {
        iVar1 = PyErr_Occurred();
        if (iVar1 != 0) {
          iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar1,PyExc_StopIteration);
          if (iVar1 != 0) {
            PyErr_Clear();
            goto LAB_00045ed8;
          }
          local_7c = 0x70;
          uVar11 = 0x1dcf;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
LAB_00045ed8:
        FUN_00026bb0/*=Py_DECREF*/(iVar9);
        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
        if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
          iVar1 = 0;
          iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,local_40);
        }
        else {
          iVar8 = *(int *)(iVar2 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar1);
          FUN_00027a8c/*=Py_INCREF*/(iVar8);
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar8,iVar1,local_40);
          iVar2 = iVar8;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar1);
        FUN_00026bb0/*=Py_DECREF*/(local_40);
        local_40 = 0;
        if (iVar4 == 0) {
          local_7c = 0x70;
          uVar11 = 0x1e11;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        FUN_00026bb0/*=Py_DECREF*/(iVar4);
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e198/*=pres_data*/);
        if (iVar2 == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e1d;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        local_40 = FUN_0002e468(iVar2,local_64);
        if (local_40 == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e1f;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_40,DAT_0015e140/*=extend*/);
        if (iVar2 == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e22;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_40);
        local_40 = 0;
        iVar9 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015d30c/*=prtouch*/);
        if (iVar9 == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e25;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar9,DAT_0015d65c/*=unzip_data*/);
        if (local_3c == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e27;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar9);
        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
        if (iVar1 == 0) {
          iVar9 = PyObject_GetItem(param_2,DAT_0015d64c/*=datas*/);
        }
        else {
          iVar9 = FUN_00029448();
        }
        iVar1 = local_3c;
        if (iVar9 == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e2a;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
        if (iVar4 == 0) {
          iVar1 = 0;
          iVar3 = 0;
        }
        else {
          iVar3 = *(int *)(iVar1 + 0xc);
          if (iVar3 == 0) {
            iVar1 = 0;
          }
          else {
            iVar8 = *(int *)(iVar1 + 8);
            FUN_00027a8c/*=Py_INCREF*/(iVar3);
            FUN_00027a8c/*=Py_INCREF*/(iVar8);
            iVar4 = local_3c;
            iVar1 = 1;
            local_3c = iVar8;
            FUN_00026bb0/*=Py_DECREF*/(iVar4);
          }
        }
        iVar4 = local_3c;
        iVar10 = iVar1 + 2;
        uVar11 = *(undefined4 *)(local_3c + 4);
        iVar8 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyFunction_Type);
        if (iVar8 == 0) {
          iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyCFunction_Type);
          if (((iVar4 != 0) || (iVar4 = PyType_IsSubtype(uVar11,&PyCFunction_Type), iVar4 != 0)) &&
             ((*(uint *)(*(int *)(local_3c + 8) + 8) & 0xffffff8d) == 0x80)) {
            local_2c = &_Py_TrueStruct;
            local_34 = iVar3;
            local_30 = iVar9;
            local_40 = FUN_000260b8(local_3c,&local_30 + -iVar1,iVar10);
            if (local_40 != 0) goto LAB_00046288;
            local_7c = 0x71;
            uVar11 = 0x1e44;
            iVar1 = 0;
            iVar4 = 0;
            iVar8 = 0;
            iVar10 = 0;
            local_78 = 0;
            local_74 = 0;
            local_70 = (code *)0x0;
            goto LAB_000457c8;
          }
          local_38 = PyTuple_New(iVar10);
          if (local_38 == 0) {
            local_7c = 0x71;
            uVar11 = 0x1e4b;
            iVar1 = 0;
            iVar4 = 0;
            iVar8 = 0;
            iVar10 = 0;
            local_78 = 0;
            local_74 = 0;
            local_70 = (code *)0x0;
            goto LAB_000457c8;
          }
          if (iVar3 != 0) {
            *(int *)(local_38 + 0xc) = iVar3;
          }
          *(int *)(local_38 + iVar10 * 4 + 4) = iVar9;
          FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
          *(undefined **)(local_38 + iVar1 * 4 + 0x10) = &_Py_TrueStruct;
          local_40 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_3c,local_38,0);
          if (local_40 == 0) {
            local_7c = 0x71;
            uVar11 = 0x1e56;
            iVar1 = 0;
            iVar4 = 0;
            iVar8 = 0;
            iVar9 = 0;
            iVar3 = 0;
            iVar10 = 0;
            local_78 = 0;
            local_74 = 0;
            local_70 = (code *)0x0;
            goto LAB_000457c8;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_38);
          local_38 = 0;
        }
        else {
          local_2c = &_Py_TrueStruct;
          local_34 = iVar3;
          local_30 = iVar9;
          local_40 = FUN_0002e684(iVar4,&local_30 + -iVar1,iVar10);
          if (local_40 == 0) {
            local_7c = 0x71;
            uVar11 = 0x1e3b;
            iVar1 = 0;
            iVar4 = 0;
            iVar8 = 0;
            iVar10 = 0;
            local_78 = 0;
            local_74 = 0;
            local_70 = (code *)0;
            goto LAB_000457c8;
          }
LAB_00046288:
          FUN_00027104/*=Py_XDECREF*/(iVar3);
          FUN_00026bb0/*=Py_DECREF*/(iVar9);
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = 0;
        local_3c = FUN_0002d990/*=__Pyx_GetItemInt*/(local_40,1,0);
        if (local_3c == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e5b;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          local_3c = 0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_40);
        local_40 = 0;
        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
        if ((iVar1 != 0) && (local_40 = *(int *)(iVar2 + 0xc), local_40 != 0)) {
          iVar1 = *(int *)(iVar2 + 8);
          FUN_00027a8c/*=Py_INCREF*/();
          FUN_00027a8c/*=Py_INCREF*/(iVar1);
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          iVar2 = iVar1;
        }
        if (local_40 == 0) {
          iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,local_3c);
        }
        else {
          iVar1 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar2);
        }
        iVar8 = 0;
        FUN_00027104/*=Py_XDECREF*/(local_40);
        local_40 = 0;
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = 0;
        if (iVar1 == 0) {
          local_7c = 0x71;
          uVar11 = 0x1e6b;
          iVar1 = 0;
          iVar4 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e19c/*=test_pres_amplitude_read_cnt*/);
        if (iVar4 == 0) {
          local_7c = 0x73;
          uVar11 = 0x1e77;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e194/*=pres_time*/);
        if (iVar1 == 0) {
          local_7c = 0x74;
          uVar11 = 0x1e83;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        iVar2 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar1,0,0);
        if (iVar2 == 0) {
          local_7c = 0x74;
          uVar11 = 0x1e85;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        iVar1 = PyObject_Size(iVar2);
        if (iVar1 == -1) {
          local_70 = (code *)0x0;
          local_7c = 0x74;
          uVar11 = 0x1e88;
          local_74 = 0;
          iVar10 = 0;
          local_78 = 0;
          iVar3 = 0;
          iVar9 = 0;
          iVar1 = 0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar2 = PyLong_FromSsize_t(iVar1);
        if (iVar2 == 0) {
          local_7c = 0x74;
          uVar11 = 0x1e8a;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        iVar1 = PyObject_RichCompare(iVar2,iVar4,5);
        if (iVar1 == 0) {
          local_7c = 0x74;
          uVar11 = 0x1e8c;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar9 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar1);
        if (iVar9 < 0) {
          local_70 = (code *)0x0;
          local_7c = 0x74;
          uVar11 = 0x1e8e;
          local_74 = 0;
          iVar10 = 0;
          local_78 = 0;
          iVar3 = 0;
          iVar9 = 0;
          iVar2 = 0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        if (iVar9 == 0) {
LAB_00046420:
          local_70 = (code *)0x0;
          local_74 = 0;
          local_78 = 0;
          goto LAB_00046430;
        }
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a0/*=test_pres_amplitude_loop_cnt*/);
        if (iVar1 == 0) {
          iVar8 = 0;
          local_70 = (code *)0x0;
          iVar10 = 0;
          local_74 = 0;
          iVar3 = 0;
          local_78 = 0;
          iVar9 = 0;
          local_7c = 0x74;
          iVar2 = 0;
          uVar11 = 0x1e95;
          goto LAB_000457c8;
        }
        iVar2 = PyObject_RichCompare(iVar1,DAT_0015cc98,4);
        if (iVar2 == 0) {
          local_7c = 0x74;
          uVar11 = 0x1e97;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar2);
        if (iVar1 < 0) {
          iVar8 = 0;
          local_7c = 0x74;
          uVar11 = 0x1e99;
          local_70 = (code *)0x0;
          iVar10 = 0;
          local_74 = 0;
          iVar3 = 0;
          local_78 = 0;
          iVar9 = 0;
          iVar1 = 0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        if (iVar1 == 0) goto LAB_00046420;
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a4/*=test_pres_amplitude_file*/);
        if (iVar1 == 0) {
          local_7c = 0x75;
          uVar11 = 0x1ea6;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e15c/*=write*/);
        if (local_3c == 0) {
          local_7c = 0x75;
          uVar11 = 0x1ea8;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a8/*=test_pres_amplitude_cnt*/);
        if (iVar1 == 0) {
          local_7c = 0x75;
          uVar11 = 0x1eab;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a0/*=test_pres_amplitude_loop_cnt*/);
        if (local_40 == 0) {
          local_7c = 0x75;
          uVar11 = 0x1ead;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        local_38 = PyNumber_Subtract(iVar1,local_40);
        if (local_38 == 0) {
          local_7c = 0x75;
          uVar11 = 0x1eaf;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        FUN_00026bb0/*=Py_DECREF*/(local_40);
        iVar1 = local_38;
        puVar7 = DAT_0015e1ac/*=TEST_PRES_AMPLITUDE_%d,*/;
        local_40 = 0;
        if (DAT_0015e1ac/*=TEST_PRES_AMPLITUDE_%d,*/ == &_Py_NoneStruct) {
LAB_00046ee4:
          local_40 = PyNumber_Remainder(puVar7,local_38);
        }
        else {
          iVar9 = *(int *)(local_38 + 4);
          iVar8 = FUN_00029378(*(undefined4 *)(iVar9 + 0x54),0x10000000);
          if ((iVar8 != 0) && (iVar8 = FUN_00027688/*=Py_IS_TYPE*/(iVar9,&PyUnicode_Type), iVar8 == 0))
          goto LAB_00046ee4;
          local_40 = PyUnicode_Format(puVar7,iVar1);
        }
        if (local_40 == 0) {
          local_7c = 0x75;
          uVar11 = 0x1eb3;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_38);
        local_38 = 0;
        local_38 = PyNumber_Add(local_40,DAT_0015e1b0/*=\n*/);
        if (local_38 == 0) {
          local_7c = 0x75;
          uVar11 = 0x1eb6;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          local_38 = 0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_40);
        iVar1 = local_3c;
        local_40 = 0;
        iVar8 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
        if ((iVar8 != 0) && (local_40 = *(int *)(iVar1 + 0xc), local_40 != 0)) {
          iVar8 = *(int *)(iVar1 + 8);
          FUN_00027a8c/*=Py_INCREF*/();
          FUN_00027a8c/*=Py_INCREF*/(iVar8);
          iVar1 = local_3c;
          local_3c = iVar8;
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
        }
        if (local_40 == 0) {
          iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_3c,local_38);
        }
        else {
          iVar1 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
        }
        FUN_00027104/*=Py_XDECREF*/(local_40);
        local_40 = 0;
        FUN_00026bb0/*=Py_DECREF*/(local_38);
        local_38 = 0;
        if (iVar1 == 0) {
          local_7c = 0x75;
          uVar11 = 0x1ec6;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_78 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = 0;
        FUN_00026bb0/*=Py_DECREF*/(iVar1);
        local_78 = FUN_0002d54c(&DAT_00155ddc,DAT_0015e1b4/*=PrtouchPres._handle_resault.<locals>.<lambda>*/,local_6c,DAT_0015dc60/*=extras.prtouch_v3_wrapper*/,DAT_0015da8c,0);
        if (local_78 == 0) {
          local_7c = 0x76;
          uVar11 = 0x1ed2;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          iVar2 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1b8/*=sen_cout*/);
        if (iVar2 == 0) {
          local_7c = 0x77;
          uVar11 = 0x1ede;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        local_3c = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar2);
        if (local_3c == 0) {
          local_7c = 0x77;
          uVar11 = 0x1ee0;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          local_74 = 0;
          local_70 = (code *)0x0;
          goto LAB_000457c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar2 = local_3c;
        uVar11 = *(undefined4 *)(local_3c + 4);
        iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
        if ((iVar1 == 0) && (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar1 == 0)) {
          iVar2 = PyObject_GetIter(iVar2);
          if (iVar2 == 0) {
            local_7c = 0x77;
            uVar11 = 0x1ee7;
            iVar1 = 0;
            iVar8 = 0;
            iVar9 = 0;
            iVar3 = 0;
            iVar10 = 0;
            local_74 = 0;
            local_70 = (code *)0x0;
            goto LAB_000457c8;
          }
          local_5c = *(code **)(*(int *)(iVar2 + 4) + 0x70);
          if (local_5c == (code *)0x0) {
            local_7c = 0x77;
            uVar11 = 0x1ee9;
            iVar1 = 0;
            iVar8 = 0;
            iVar9 = 0;
            iVar3 = 0;
            iVar10 = 0;
            local_74 = 0;
            local_70 = (code *)0x0;
            goto LAB_000457c8;
          }
          local_60 = -1;
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/(iVar2);
          local_60 = 0;
          local_5c = (code *)0x0;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = 0;
        local_70 = (code *)0x0;
        iVar1 = 0;
        goto LAB_000468e0;
      }
    }
    iVar1 = local_3c;
    FUN_00027104/*=Py_XDECREF*/(local_68);
    local_3c = 0;
    local_38 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015dcfc/*=mcu*/);
    if (local_38 == 0) {
      local_68 = iVar1;
      local_7c = 0x70;
      uVar11 = 0x1dd7;
      iVar1 = 0;
      iVar4 = 0;
      iVar8 = 0;
      iVar10 = 0;
      local_78 = 0;
      iVar3 = 0;
      local_74 = 0;
      local_70 = (code *)0;
      goto LAB_000457c8;
    }
    iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015e128/*=clock_to_print_time*/);
    if (iVar3 == 0) {
      local_68 = iVar1;
      local_7c = 0x70;
      uVar11 = 0x1dd9;
      iVar1 = 0;
      iVar4 = 0;
      iVar8 = 0;
      iVar10 = 0;
      local_78 = 0;
      local_74 = 0;
      local_70 = (code *)0;
      goto LAB_000457c8;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_38);
    local_38 = 0;
    iVar10 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015dcfc/*=mcu*/);
    if (iVar10 == 0) {
      local_68 = iVar1;
      local_7c = 0x70;
      uVar11 = 0x1ddc;
      iVar1 = 0;
      iVar4 = 0;
      iVar8 = 0;
      local_78 = 0;
      local_74 = 0;
      local_70 = (code *)0;
      goto LAB_000457c8;
    }
    iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar10,DAT_0015e12c/*=clock32_to_clock64*/);
    if (iVar8 == 0) {
      local_68 = iVar1;
      uVar11 = 0x1dde;
      local_7c = 0x70;
      iVar1 = 0;
      iVar4 = 0;
      local_78 = 0;
      local_74 = 0;
      local_70 = (code *)0;
      goto LAB_000457c8;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar10);
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar8 + 4),&PyMethod_Type);
    if ((iVar4 == 0) || (iVar4 = *(int *)(iVar8 + 0xc), iVar4 == 0)) {
      local_38 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar8,iVar1);
      iVar4 = 0;
    }
    else {
      iVar10 = *(int *)(iVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar4);
      FUN_00027a8c/*=Py_INCREF*/(iVar10);
      FUN_00026bb0/*=Py_DECREF*/(iVar8);
      local_38 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar10,iVar4,iVar1);
      iVar8 = iVar10;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar4);
    if (local_38 == 0) {
      local_68 = iVar1;
      local_70 = (code *)local_38;
      local_74 = local_38;
      local_78 = local_38;
      uVar11 = 0x1ded;
      local_7c = 0x70;
      iVar1 = 0;
      iVar4 = 0;
      iVar10 = 0;
      goto LAB_000457c8;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar8);
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
    if ((iVar4 == 0) || (iVar4 = *(int *)(iVar3 + 0xc), iVar4 == 0)) {
      iVar4 = 0;
      local_3c = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,local_38);
    }
    else {
      iVar8 = *(int *)(iVar3 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar4);
      FUN_00027a8c/*=Py_INCREF*/(iVar8);
      FUN_00026bb0/*=Py_DECREF*/(iVar3);
      local_3c = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar8,iVar4,local_38);
      iVar3 = iVar8;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar4);
    FUN_00026bb0/*=Py_DECREF*/(local_38);
    local_38 = 0;
    if (local_3c == 0) {
      local_68 = iVar1;
      local_70 = (code *)local_3c;
      local_74 = local_3c;
      local_78 = local_3c;
      local_7c = 0x70;
      uVar11 = 0x1dfd;
      iVar1 = 0;
      iVar4 = 0;
      iVar8 = 0;
      iVar10 = 0;
      goto LAB_000457c8;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
    iVar4 = FUN_00027f04(local_40,local_3c);
    if (iVar4 != 0) goto LAB_00047a94;
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_68 = iVar1;
    goto LAB_00045c64;
  }
  local_7c = 0x70;
  uVar11 = 0x1daa;
  iVar1 = 0;
  iVar4 = 0;
  iVar8 = 0;
  iVar3 = 0;
  iVar10 = 0;
  local_78 = 0;
  local_74 = 0;
  local_70 = (code *)0x0;
  local_68 = 0;
  goto LAB_000457c8;
LAB_000468e0:
  local_74 = iVar1;
  if (local_5c == (code *)0x0) {
    iVar8 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyList_Type);
    if (iVar8 == 0) {
      if (*(int *)(iVar2 + 8) <= local_60) goto LAB_00046f88;
      local_3c = *(int *)(iVar2 + local_60 * 4 + 0xc);
    }
    else {
      if (*(int *)(iVar2 + 8) <= local_60) goto LAB_00046f88;
      local_3c = *(int *)(*(int *)(iVar2 + 0xc) + local_60 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_60 = local_60 + 1;
  }
  else {
    local_3c = (*local_5c)(iVar2);
    if (local_3c == 0) {
      iVar1 = PyErr_Occurred();
      if (iVar1 != 0) {
        iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar1,PyExc_StopIteration);
        if (iVar1 != 0) {
          PyErr_Clear();
          goto LAB_00046f88;
        }
        local_7c = 0x77;
        uVar11 = 0x1f05;
        iVar1 = 0;
        iVar8 = 0;
        iVar9 = 0;
        iVar3 = 0;
        iVar10 = 0;
        goto LAB_000457c8;
      }
LAB_00046f88:
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1b8/*=sen_cout*/);
      if (iVar2 == 0) {
        local_7c = 0x7d;
        uVar11 = 0x1fad;
        iVar1 = 0;
        iVar8 = 0;
        iVar9 = 0;
        iVar3 = 0;
        iVar10 = 0;
        goto LAB_000457c8;
      }
      local_40 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar2);
      if (local_40 == 0) {
        local_7c = 0x7d;
        uVar11 = 0x1faf;
        iVar1 = 0;
        iVar8 = 0;
        iVar9 = 0;
        iVar3 = 0;
        iVar10 = 0;
        goto LAB_000457c8;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = local_40;
      uVar11 = *(undefined4 *)(local_40 + 4);
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
      if ((iVar1 == 0) && (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar1 == 0)) {
        iVar2 = PyObject_GetIter(iVar2);
        if (iVar2 == 0) {
          local_7c = 0x7d;
          uVar11 = 0x1fb6;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          goto LAB_000457c8;
        }
        local_5c = *(code **)(*(int *)(iVar2 + 4) + 0x70);
        if (local_5c == (code *)0x0) {
          uVar11 = 0x1fb8;
          local_7c = 0x7d;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
          goto LAB_000457c8;
        }
        local_60 = -1;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(iVar2);
        local_60 = 0;
        local_5c = (code *)0x0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_40);
      goto LAB_00047068;
    }
  }
  iVar8 = local_3c;
  local_74 = local_3c;
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  local_3c = 0;
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e198/*=pres_data*/);
  if (local_3c == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f15;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_38 = FUN_0002e468(local_3c,iVar8);
  if (local_38 == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f17;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = PyNumber_Negative(iVar4);
  if (local_3c == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f1a;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_40 = FUN_0002a7b4(local_38,0,0,&local_3c,0,0,0,0);
  if (local_40 == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f1c;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc14,local_40);
  if (local_3c == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f20;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e198/*=pres_data*/);
  if (local_40 == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f23;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_38 = FUN_0002e468(local_40,iVar8);
  if (local_38 == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f25;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  local_40 = PyNumber_Negative(iVar4);
  if (local_40 == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f28;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  iVar1 = FUN_0002a7b4(local_38,0,0,&local_40,0,0,0,0);
  if (iVar1 == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f2a;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  local_40 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,iVar1);
  if (local_40 == 0) {
    iVar8 = 0;
    local_7c = 0x78;
    iVar10 = 0;
    iVar3 = 0;
    uVar11 = 0x1f2e;
    iVar9 = 0;
    goto LAB_000457c8;
  }
  iVar10 = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  iVar5 = PyNumber_Subtract(local_3c,local_40);
  if (iVar5 == 0) {
    local_7c = 0x78;
    uVar11 = 0x1f31;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  FUN_00027104/*=Py_XDECREF*/(local_70);
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1bc/*=pres_diff_isOK_cnt*/);
  local_70 = (code *)iVar5;
  if (iVar1 == 0) {
    local_7c = 0x79;
    uVar11 = 7999;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00027a8c/*=Py_INCREF*/(iVar8);
  local_40 = iVar8;
  local_3c = FUN_0002e468(iVar1,iVar8);
  if (local_3c == 0) {
    local_7c = 0x79;
    uVar11 = 0x1f43;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  iVar9 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1c0/*=test_pres_amplitude_threshold*/);
  if (iVar9 == 0) {
    local_7c = 0x79;
    uVar11 = 0x1f45;
    iVar8 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  iVar3 = PyObject_RichCompare(iVar5,iVar9,0);
  if (iVar3 == 0) {
    local_7c = 0x79;
    uVar11 = 0x1f47;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar9);
  iVar9 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar3);
  if (iVar9 < 0) {
    local_7c = 0x79;
    uVar11 = 0x1f49;
    iVar8 = 0;
    iVar9 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = DAT_0015cc98;
  if (iVar9 != 0) {
    iVar3 = DAT_0015ccc4;
  }
  iVar10 = 0;
  FUN_00027a8c/*=Py_INCREF*/(iVar3);
  local_38 = iVar3;
  iVar3 = PyNumber_InPlaceAdd(local_3c,iVar3);
  if (iVar3 == 0) {
    local_7c = 0x79;
    uVar11 = 0x1f52;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  iVar9 = PyObject_SetItem(iVar1,local_40,iVar3);
  if (iVar9 < 0) {
    local_7c = 0x79;
    uVar11 = 0x1f56;
    iVar8 = 0;
    iVar9 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1c4/*=pres_data_amplitude*/);
  if (iVar1 == 0) {
    local_7c = 0x7a;
    uVar11 = 0x1f62;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_40 = FUN_0002e468(iVar1,iVar8);
  if (local_40 == 0) {
    local_7c = 0x7a;
    uVar11 = 0x1f64;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  iVar1 = FUN_000304e0(local_40,iVar5);
  if (iVar1 == -1) {
    local_7c = 0x7a;
    uVar11 = 0x1f67;
    iVar8 = 0;
    iVar3 = 0;
    iVar9 = 0;
    iVar1 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a4/*=test_pres_amplitude_file*/);
  if (iVar1 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f71;
    iVar8 = 0;
    iVar9 = 0;
    iVar3 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e15c/*=write*/);
  if (iVar3 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f73;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  puVar7 = DAT_0015e1c8/*=PRES_DATA_CH%d_INFO,*/;
  if (DAT_0015e1c8/*=PRES_DATA_CH%d_INFO,*/ == &_Py_NoneStruct) {
LAB_0004740c:
    iVar1 = PyNumber_Remainder(puVar7,iVar8);
  }
  else {
    iVar9 = *(int *)(iVar8 + 4);
    iVar1 = FUN_00029378(*(undefined4 *)(iVar9 + 0x54),0x10000000);
    if ((iVar1 != 0) && (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar9,&PyUnicode_Type), iVar1 == 0))
    goto LAB_0004740c;
    iVar1 = PyUnicode_Format(puVar7,iVar8);
  }
  if (iVar1 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f76;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_38 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e198/*=pres_data*/);
  if (local_38 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f78;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_3c = FUN_0002e468(local_38,iVar8);
  if (local_3c == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f7a;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  local_38 = PyNumber_Negative(iVar4);
  if (local_38 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f7d;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  iVar9 = FUN_0002a7b4(local_3c,0,0,&local_38,0,0,0,0);
  if (iVar9 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f7f;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  local_38 = FUN_00045444(local_78,iVar9);
  if (local_38 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f83;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar9);
  iVar9 = PyNumber_Add(iVar1,local_38);
  if (iVar9 == 0) {
    local_7c = 0x7b;
    uVar11 = 0x1f86;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),&PyMethod_Type);
  iVar5 = iVar3;
  if ((iVar1 != 0) && (local_38 = *(int *)(iVar3 + 0xc), local_38 != 0)) {
    iVar5 = *(int *)(iVar3 + 8);
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
  }
  if (local_38 == 0) {
    local_40 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar5,iVar9);
  }
  else {
    local_40 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar5,local_38,iVar9);
  }
  FUN_00027104/*=Py_XDECREF*/(local_38);
  local_38 = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar9);
  if (local_40 == 0) goto LAB_000484bc;
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  iVar1 = iVar8;
  goto LAB_000468e0;
LAB_00047068:
  local_40 = 0;
  if (local_5c == (code *)0x0) {
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyList_Type);
    if (iVar1 == 0) {
      if (*(int *)(iVar2 + 8) <= local_60) goto LAB_000474b4;
      local_40 = *(int *)(iVar2 + local_60 * 4 + 0xc);
    }
    else {
      if (*(int *)(iVar2 + 8) <= local_60) goto LAB_000474b4;
      local_40 = *(int *)(*(int *)(iVar2 + 0xc) + local_60 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_60 = local_60 + 1;
  }
  else {
    local_40 = (*local_5c)(iVar2);
    if (local_40 == 0) {
      iVar1 = PyErr_Occurred();
      if (iVar1 != 0) {
        iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar1,PyExc_StopIteration);
        if (iVar1 != 0) {
          PyErr_Clear();
          goto LAB_000474b4;
        }
        local_7c = 0x7d;
        uVar11 = 0x1fd4;
        iVar1 = 0;
        iVar8 = 0;
        iVar9 = 0;
        iVar3 = 0;
        iVar10 = 0;
        goto LAB_000457c8;
      }
LAB_000474b4:
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a0/*=test_pres_amplitude_loop_cnt*/);
      if (iVar2 == 0) {
        local_7c = 0x80;
        uVar11 = 0x202f;
        iVar1 = 0;
        iVar8 = 0;
        iVar9 = 0;
        iVar3 = 0;
        iVar10 = 0;
      }
      else {
        local_40 = FUN_0002a26c(iVar2,DAT_0015ccc4,1);
        if (local_40 == 0) {
          local_7c = 0x80;
          uVar11 = 0x2031;
          iVar1 = 0;
          iVar8 = 0;
          iVar9 = 0;
          iVar3 = 0;
          iVar10 = 0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(iVar2);
          iVar8 = 0;
          iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a0/*=test_pres_amplitude_loop_cnt*/,local_40);
          if (iVar1 < 0) {
            uVar11 = 0x2034;
            local_7c = 0x80;
            iVar10 = 0;
            iVar3 = 0;
            iVar9 = 0;
            iVar2 = 0;
            iVar1 = 0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(local_40);
            local_40 = 0;
            local_40 = PyList_New(0);
            if (local_40 == 0) {
              local_7c = 0x82;
              uVar11 = 0x203e;
              iVar1 = 0;
              iVar8 = 0;
              iVar9 = 0;
              iVar3 = 0;
              iVar10 = 0;
              iVar2 = 0;
            }
            else {
              iVar2 = PyList_New(0);
              if (iVar2 == 0) {
                local_7c = 0x82;
                uVar11 = 0x2040;
                iVar1 = 0;
                iVar8 = 0;
                iVar9 = 0;
                iVar3 = 0;
                iVar10 = 0;
              }
              else {
                iVar9 = PyList_New(0);
                if (iVar9 == 0) {
                  local_7c = 0x82;
                  uVar11 = 0x2042;
                  iVar1 = 0;
                  iVar8 = 0;
                  iVar3 = 0;
                  iVar10 = 0;
                }
                else {
                  local_38 = PyList_New(0);
                  if (local_38 == 0) {
                    local_7c = 0x82;
                    uVar11 = 0x2044;
                    iVar1 = 0;
                    iVar8 = 0;
                    iVar3 = 0;
                    iVar10 = 0;
                  }
                  else {
                    local_3c = PyList_New(4);
                    if (local_3c == 0) {
                      local_7c = 0x82;
                      uVar11 = 0x2046;
                      iVar1 = 0;
                      iVar8 = 0;
                      iVar3 = 0;
                      iVar10 = 0;
                    }
                    else {
                      **(int **)(local_3c + 0xc) = local_40;
                      iVar1 = *(int *)(local_3c + 0xc);
                      local_40 = 0;
                      *(int *)(iVar1 + 4) = iVar2;
                      *(int *)(iVar1 + 8) = iVar9;
                      *(int *)(iVar1 + 0xc) = local_38;
                      local_38 = 0;
                      local_38 = PyList_New(0);
                      if (local_38 == 0) {
                        local_7c = 0x82;
                        uVar11 = 0x2054;
                        iVar1 = 0;
                        iVar8 = 0;
                        iVar9 = 0;
                        iVar3 = 0;
                        iVar10 = 0;
                        iVar2 = 0;
                      }
                      else {
                        iVar9 = PyList_New(0);
                        if (iVar9 == 0) {
                          iVar8 = 0;
                          local_7c = 0x82;
                          iVar10 = 0;
                          iVar3 = 0;
                          iVar2 = 0;
                          iVar1 = 0;
                          uVar11 = 0x2056;
                        }
                        else {
                          iVar2 = PyList_New(0);
                          if (iVar2 == 0) {
                            local_7c = 0x82;
                            uVar11 = 0x2058;
                            iVar1 = 0;
                            iVar8 = 0;
                            iVar3 = 0;
                            iVar10 = 0;
                          }
                          else {
                            local_40 = PyList_New(0);
                            if (local_40 == 0) {
                              local_7c = 0x82;
                              uVar11 = 0x205a;
                              iVar1 = 0;
                              iVar8 = 0;
                              iVar3 = 0;
                              iVar10 = 0;
                            }
                            else {
                              iVar3 = PyList_New(4);
                              if (iVar3 == 0) {
                                local_7c = 0x82;
                                uVar11 = 0x205c;
                                iVar1 = 0;
                                iVar8 = 0;
                                iVar10 = 0;
                              }
                              else {
                                piVar6 = *(int **)(iVar3 + 0xc);
                                *piVar6 = local_38;
                                piVar6[1] = iVar9;
                                piVar6[2] = iVar2;
                                piVar6[3] = local_40;
                                local_38 = 0;
                                local_40 = 0;
                                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e194/*=pres_time*/,
                                                     local_3c);
                                if (iVar1 < 0) {
                                  uVar11 = 0x206a;
                                  local_7c = 0x82;
                                  iVar10 = 0;
                                  iVar9 = 0;
                                  iVar2 = 0;
                                  iVar1 = 0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                  local_3c = 0;
                                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e198/*=pres_data*/,
                                                       iVar3);
                                  if (-1 < iVar1) {
                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
LAB_00046430:
                                    puVar7 = &_Py_NoneStruct;
                                    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                    goto LAB_0004644c;
                                  }
                                  uVar11 = 0x206c;
                                  local_7c = 0x82;
                                  iVar10 = 0;
                                  iVar9 = 0;
                                  iVar2 = 0;
                                  iVar1 = 0;
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      goto LAB_000457c8;
    }
  }
  iVar8 = local_40;
  FUN_00027104/*=Py_XDECREF*/(local_74);
  local_40 = 0;
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e1a4/*=test_pres_amplitude_file*/);
  if (iVar3 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1fe4;
    iVar1 = 0;
    iVar8 = 0;
    iVar9 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  iVar9 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e15c/*=write*/);
  if (iVar9 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1fe6;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  puVar7 = DAT_0015e1cc/*=PRES_DATA_CH%d_SRC,*/;
  if (DAT_0015e1cc/*=PRES_DATA_CH%d_SRC,*/ == &_Py_NoneStruct) {
LAB_000476a0:
    iVar3 = PyNumber_Remainder(puVar7,iVar8);
  }
  else {
    iVar10 = *(int *)(iVar8 + 4);
    iVar1 = FUN_00029378(*(undefined4 *)(iVar10 + 0x54),0x10000000);
    if ((iVar1 != 0) && (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar10,&PyUnicode_Type), iVar1 == 0))
    goto LAB_000476a0;
    iVar3 = PyUnicode_Format(puVar7,iVar8);
  }
  if (iVar3 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1fe9;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_38 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_6c + 8),DAT_0015e198/*=pres_data*/);
  if (local_38 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1feb;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  iVar1 = FUN_0002e468(local_38,iVar8);
  if (iVar1 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1fed;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  local_38 = PyNumber_Negative(iVar4);
  if (local_38 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1ff0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  local_3c = FUN_0002a7b4(iVar1,0,0,&local_38,0,0,0,0);
  if (local_3c == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1ff2;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar1);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  local_38 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,local_3c);
  if (local_38 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1ff6;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015e1d0/*=replace*/);
  if (local_3c == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1ff9;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  local_38 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_3c,DAT_0015cd34,0);
  if (local_38 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1ffc;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_38,DAT_0015e1d0/*=replace*/);
  if (local_3c == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x1fff;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  local_38 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_3c,DAT_0015cd3c,0);
  if (local_38 == 0) {
    local_74 = iVar8;
    iVar8 = 0;
    iVar10 = 0;
    local_7c = 0x7e;
    uVar11 = 0x2002;
    iVar1 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = PyNumber_Add(iVar3,local_38);
  if (local_3c == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x2005;
    iVar1 = 0;
    iVar8 = 0;
    iVar10 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  local_38 = PyNumber_Add(local_3c,DAT_0015e1b0/*=\n*/);
  if (local_38 == 0) {
    local_74 = iVar8;
    local_7c = 0x7e;
    uVar11 = 0x2009;
    iVar1 = 0;
    iVar8 = 0;
    iVar3 = 0;
    iVar10 = 0;
    local_38 = 0;
    goto LAB_000457c8;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar9 + 4),&PyMethod_Type);
  if ((iVar1 != 0) && (local_3c = *(int *)(iVar9 + 0xc), local_3c != 0)) {
    iVar1 = *(int *)(iVar9 + 8);
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(iVar1);
    FUN_00026bb0/*=Py_DECREF*/(iVar9);
    iVar9 = iVar1;
  }
  if (local_3c == 0) {
    local_40 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar9,local_38);
  }
  else {
    local_40 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar9);
  }
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  local_3c = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = 0;
  if (local_40 == 0) goto LAB_00048730;
  FUN_00026bb0/*=Py_DECREF*/(iVar9);
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_74 = iVar8;
  goto LAB_00047068;
LAB_00048730:
  local_74 = iVar8;
  local_7c = 0x7e;
  uVar11 = 0x2019;
  iVar1 = 0;
  iVar8 = 0;
  iVar3 = 0;
  iVar10 = 0;
  goto LAB_000457c8;
LAB_000484bc:
  local_7c = 0x7b;
  uVar11 = 0x1f97;
  iVar1 = 0;
  iVar8 = 0;
  iVar9 = 0;
  iVar10 = 0;
  iVar3 = iVar5;
  goto LAB_000457c8;
LAB_00047a94:
  local_68 = iVar1;
  iVar8 = 0;
  local_70 = (code *)0x0;
  local_7c = 0x70;
  uVar11 = 0x1e00;
  local_74 = 0;
  iVar10 = 0;
  local_78 = 0;
  iVar1 = 0;
  iVar4 = 0;
  iVar3 = 0;
LAB_000457c8:
  puVar7 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  FUN_00027104/*=Py_XDECREF*/(iVar9);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  FUN_00027104/*=Py_XDECREF*/(iVar10);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00027104/*=Py_XDECREF*/(iVar8);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres._handle_resault",uVar11,local_7c,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_0004644c:
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00026bb0/*=Py_DECREF*/(local_6c);
  return puVar7;
}

