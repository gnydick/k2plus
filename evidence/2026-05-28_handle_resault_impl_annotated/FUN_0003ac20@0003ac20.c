/* FUN_0003ac20 @ 0003ac20 (depth 2) */

undefined * FUN_0003ac20(undefined4 param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  int iVar11;
  undefined4 uVar12;
  code *pcVar13;
  undefined *puVar14;
  undefined *local_84;
  undefined4 local_80;
  undefined4 local_7c;
  code *local_78;
  undefined *local_74;
  undefined *local_70;
  undefined *local_6c;
  undefined *local_68;
  undefined *local_64;
  undefined *local_60;
  undefined *local_5c;
  int local_58;
  int local_54;
  undefined *local_4c;
  undefined *local_3c;
  undefined *local_38;
  undefined *local_34;
  undefined *local_30 [3];
  
  local_3c = (undefined *)0x0;
  local_38 = (undefined *)0x0;
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    local_64 = (undefined *)PyObject_GetItem(param_2,DAT_0015d344/*=ch*/);
  }
  else {
    local_64 = (undefined *)FUN_00029448();
  }
  puVar9 = local_64;
  if (local_64 == (undefined *)0x0) {
    local_80 = 0x4a28;
    local_7c = 0x1aa;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_60 = (undefined *)0x0;
    local_58 = 0;
    local_54 = 0;
    goto LAB_0003ae50;
  }
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    local_54 = PyObject_GetItem(param_2,DAT_0015e120/*=len*/);
  }
  else {
    local_54 = FUN_00029448();
  }
  if (local_54 == 0) {
    local_80 = 0x4a2a;
    local_7c = 0x1aa;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_60 = (undefined *)0x0;
    local_58 = 0;
    local_64 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  local_60 = (undefined *)PyList_New(0);
  puVar8 = local_60;
  if (local_60 == (undefined *)0x0) {
    local_80 = 19000;
    local_7c = 0x1ab;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_58 = 0;
    puVar9 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
  if (puVar3 == (undefined *)0x0) {
    local_80 = 0x4a3a;
    local_7c = 0x1ab;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_58 = 0;
    puVar9 = (undefined *)0x0;
    local_60 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015d65c/*=unzip_data*/);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4a3c;
    local_7c = 0x1ab;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_58 = 0;
    puVar9 = (undefined *)0x0;
    local_60 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
  if (iVar2 == 0) {
    puVar3 = (undefined *)PyObject_GetItem(param_2,DAT_0015e124/*=ticks*/);
  }
  else {
    puVar3 = (undefined *)FUN_00029448(param_2,DAT_0015e124/*=ticks*/);
  }
  if (puVar3 == (undefined *)0x0) {
    local_80 = 0x4a3f;
    local_7c = 0x1ab;
    puVar6 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    local_58 = 0;
    puVar9 = (undefined *)0x0;
    local_60 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
  if (iVar2 == 0) {
    iVar2 = 0;
    local_84 = (undefined *)0x0;
  }
  else {
    local_84 = *(undefined **)(puVar4 + 0xc);
    if (local_84 == (undefined *)0x0) {
      iVar2 = 0;
    }
    else {
      puVar9 = *(undefined **)(puVar4 + 8);
      FUN_00027a8c/*=Py_INCREF*/(local_84);
      FUN_00027a8c/*=Py_INCREF*/(puVar9);
      iVar2 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = puVar9;
    }
  }
  iVar11 = iVar2 + 2;
  uVar12 = *(undefined4 *)(puVar4 + 4);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyFunction_Type);
  if (iVar5 == 0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyCFunction_Type);
    if (((iVar5 != 0) || (iVar5 = PyType_IsSubtype(uVar12,&PyCFunction_Type), iVar5 != 0)) &&
       ((*(uint *)(*(int *)(puVar4 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_34 = local_84;
      local_30[1] = &_Py_FalseStruct;
      local_30[0] = puVar3;
      puVar9 = (undefined *)FUN_000260b8(puVar4,local_30 + -iVar2,iVar11);
      local_6c = puVar9;
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4a59;
        local_7c = 0x1ab;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_6c = (undefined *)0x0;
        local_68 = (undefined *)0x0;
        local_58 = 0;
        local_60 = (undefined *)0x0;
        goto LAB_0003ae50;
      }
      goto LAB_0003b030;
    }
    local_3c = (undefined *)PyTuple_New(iVar11);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4a60;
      local_7c = 0x1ab;
      puVar6 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_58 = 0;
      puVar9 = (undefined *)0x0;
      local_60 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    if (local_84 != (undefined *)0x0) {
      *(undefined **)(local_3c + 0xc) = local_84;
    }
    *(undefined **)(local_3c + iVar2 * 4 + 0xc) = puVar3;
    FUN_00027a8c/*=Py_INCREF*/(&_Py_FalseStruct);
    *(undefined **)(local_3c + iVar2 * 4 + 0x10) = &_Py_FalseStruct;
    puVar9 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar4,local_3c,0);
    if (puVar9 == (undefined *)0x0) {
      local_80 = 0x4a6b;
      local_7c = 0x1ab;
      puVar6 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_78 = (code *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_58 = 0;
      local_60 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_6c = puVar9;
  }
  else {
    local_34 = local_84;
    local_30[1] = &_Py_FalseStruct;
    local_30[0] = puVar3;
    local_6c = (undefined *)FUN_0002e684(puVar4,local_30 + -iVar2,iVar11);
    if (local_6c == (undefined *)0x0) {
      local_80 = 0x4a50;
      local_7c = 0x1ab;
      puVar6 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar9 = local_6c;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_60 = (undefined *)0x0;
      local_58 = 0;
      goto LAB_0003ae50;
    }
LAB_0003b030:
    FUN_00027104/*=Py_XDECREF*/(local_84);
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_6c,1,0);
  if (puVar4 != (undefined *)0x0) {
    FUN_00026bb0/*=Py_DECREF*/(local_6c);
    uVar12 = *(undefined4 *)(puVar4 + 4);
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
    if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyTuple_Type), iVar2 == 0)) {
      puVar9 = (undefined *)PyObject_GetIter(puVar4);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4a77;
        local_7c = 0x1ab;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_68 = (undefined *)0x0;
        local_58 = 0;
        local_6c = (undefined *)0x0;
        local_60 = (undefined *)0x0;
        goto LAB_0003ae50;
      }
      pcVar13 = *(code **)(*(int *)(puVar9 + 4) + 0x70);
      if (pcVar13 == (code *)0x0) {
        local_80 = 0x4a79;
        local_7c = 0x1ab;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_68 = (undefined *)0x0;
        local_58 = 0;
        local_6c = (undefined *)0x0;
        local_60 = (undefined *)0x0;
        goto LAB_0003ae50;
      }
      iVar2 = -1;
    }
    else {
      pcVar13 = (code *)0x0;
      iVar2 = 0;
      FUN_00027a8c/*=Py_INCREF*/(puVar4);
      puVar9 = puVar4;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    local_58 = 0;
LAB_0003b0e8:
    if (pcVar13 == (code *)0x0) {
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyList_Type);
      if (iVar5 == 0) {
        if (*(int *)(puVar9 + 8) <= iVar2) goto LAB_0003b344;
        iVar5 = *(int *)(puVar9 + iVar2 * 4 + 0xc);
      }
      else {
        if (*(int *)(puVar9 + 8) <= iVar2) goto LAB_0003b344;
        iVar5 = *(int *)(*(int *)(puVar9 + 0xc) + iVar2 * 4);
      }
      iVar2 = iVar2 + 1;
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
    }
    else {
      iVar5 = (*pcVar13)(puVar9);
      if (iVar5 == 0) {
        iVar2 = PyErr_Occurred();
        if (iVar2 != 0) {
          iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
          if (iVar2 != 0) {
            PyErr_Clear();
            goto LAB_0003b344;
          }
          local_80 = 0x4a95;
          local_7c = 0x1ab;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_68 = (undefined *)0x0;
          local_6c = (undefined *)0x0;
          local_60 = (undefined *)0x0;
          goto LAB_0003ae50;
        }
LAB_0003b344:
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4ad4;
          local_7c = 0x1ac;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_68 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015d65c/*=unzip_data*/);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4ad6;
          local_7c = 0x1ac;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_68 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
        if (iVar2 == 0) {
          puVar9 = (undefined *)PyObject_GetItem(param_2,DAT_0015d64c/*=datas*/);
        }
        else {
          puVar9 = (undefined *)FUN_00029448();
        }
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4ad9;
          local_7c = 0x1ac;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_68 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
        if (iVar2 == 0) {
          iVar2 = 0;
          puVar3 = (undefined *)0x0;
        }
        else {
          puVar3 = *(undefined **)(puVar4 + 0xc);
          if (puVar3 == (undefined *)0x0) {
            iVar2 = 0;
          }
          else {
            puVar6 = *(undefined **)(puVar4 + 8);
            FUN_00027a8c/*=Py_INCREF*/(puVar3);
            FUN_00027a8c/*=Py_INCREF*/(puVar6);
            iVar2 = 1;
            FUN_00026bb0/*=Py_DECREF*/(puVar4);
            puVar4 = puVar6;
          }
        }
        uVar12 = *(undefined4 *)(puVar4 + 4);
        iVar11 = iVar2 + 2;
        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyFunction_Type);
        if (iVar5 == 0) {
          iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyCFunction_Type);
          if (((iVar5 != 0) || (iVar5 = PyType_IsSubtype(uVar12,&PyCFunction_Type), iVar5 != 0)) &&
             ((*(uint *)(*(int *)(puVar4 + 8) + 8) & 0xffffff8d) == 0x80)) {
            local_30[1] = &_Py_TrueStruct;
            local_34 = puVar3;
            local_30[0] = puVar9;
            local_6c = (undefined *)FUN_000260b8(puVar4,local_30 + -iVar2,iVar11);
            if (local_6c != (undefined *)0x0) goto LAB_0003b608;
            local_80 = 0x4af3;
            local_7c = 0x1ac;
            puVar6 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            local_68 = (undefined *)0x0;
            puVar8 = local_6c;
            local_6c = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          local_3c = (undefined *)PyTuple_New(iVar11);
          if (local_3c == (undefined *)0x0) {
            local_80 = 0x4afa;
            local_7c = 0x1ac;
            puVar6 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            local_68 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            local_6c = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          if (puVar3 != (undefined *)0x0) {
            *(undefined **)(local_3c + 0xc) = puVar3;
          }
          *(undefined **)(local_3c + iVar2 * 4 + 0xc) = puVar9;
          FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
          *(undefined **)(local_3c + iVar2 * 4 + 0x10) = &_Py_TrueStruct;
          local_6c = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar4,local_3c,0);
          if (local_6c == (undefined *)0x0) {
            local_80 = 0x4b05;
            local_7c = 0x1ac;
            puVar6 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            local_68 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar8 = local_6c;
            local_6c = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_3c);
          local_3c = (undefined *)0x0;
        }
        else {
          local_30[1] = &_Py_TrueStruct;
          local_34 = puVar3;
          local_30[0] = puVar9;
          local_6c = (undefined *)FUN_0002e684(puVar4,local_30 + -iVar2,iVar11);
          if (local_6c == (undefined *)0x0) {
            local_80 = 0x4aea;
            local_7c = 0x1ac;
            puVar6 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            puVar8 = local_6c;
            local_5c = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_78 = (code *)(undefined *)0x0;
            local_6c = (undefined *)0x0;
            local_68 = (undefined *)0x0;
            goto LAB_0003ae50;
          }
LAB_0003b608:
          FUN_00027104/*=Py_XDECREF*/(puVar3);
          FUN_00026bb0/*=Py_DECREF*/(puVar9);
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_6c,1,0);
        if (puVar7 == (undefined *)0x0) {
          local_80 = 0x4b0a;
          local_7c = 0x1ac;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_68 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = local_6c;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_6c);
        local_68 = (undefined *)PyList_New(0);
        puVar4 = local_68;
        if (local_68 == (undefined *)0x0) {
          local_80 = 0x4b17;
          local_7c = 0x1ad;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4b19;
          local_7c = 0x1ad;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          local_68 = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d65c/*=unzip_data*/);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4b1b;
          local_7c = 0x1ad;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          local_68 = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(param_2 + 4),&PyDict_Type);
        if (iVar2 == 0) {
          local_3c = (undefined *)PyObject_GetItem(param_2,DAT_0015e130/*=espds*/);
        }
        else {
          local_3c = (undefined *)FUN_00029448(param_2,DAT_0015e130/*=espds*/);
        }
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4b1e;
          local_7c = 0x1ad;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          local_68 = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
        puVar10 = puVar9;
        if (iVar2 == 0) {
          iVar2 = 0;
          puVar3 = (undefined *)0x0;
        }
        else {
          puVar3 = *(undefined **)(puVar9 + 0xc);
          if (puVar3 == (undefined *)0x0) {
            iVar2 = 0;
          }
          else {
            puVar10 = *(undefined **)(puVar9 + 8);
            iVar2 = 1;
            FUN_00027a8c/*=Py_INCREF*/(puVar3);
            FUN_00027a8c/*=Py_INCREF*/(puVar10);
            FUN_00026bb0/*=Py_DECREF*/(puVar9);
          }
        }
        uVar12 = *(undefined4 *)(puVar10 + 4);
        iVar11 = iVar2 + 2;
        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyFunction_Type);
        puVar9 = puVar10;
        if (iVar5 == 0) {
          iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyCFunction_Type);
          if (((iVar5 != 0) || (iVar5 = PyType_IsSubtype(uVar12,&PyCFunction_Type), iVar5 != 0)) &&
             ((*(uint *)(*(int *)(puVar10 + 8) + 8) & 0xffffff8d) == 0x80)) {
            local_30[0] = local_3c;
            local_30[1] = &_Py_FalseStruct;
            local_34 = puVar3;
            puVar8 = (undefined *)FUN_000260b8(puVar10,local_30 + -iVar2,iVar11);
            if (puVar8 != (undefined *)0x0) goto LAB_0003b8f8;
            local_80 = 0x4b38;
            local_7c = 0x1ad;
            puVar6 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            local_6c = puVar7;
            local_68 = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          puVar6 = (undefined *)PyTuple_New(iVar11);
          if (puVar6 == (undefined *)0x0) {
            local_80 = 0x4b3f;
            local_7c = 0x1ad;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            local_6c = puVar7;
            local_68 = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          if (puVar3 != (undefined *)0x0) {
            *(undefined **)(puVar6 + 0xc) = puVar3;
          }
          *(undefined **)(puVar6 + iVar2 * 4 + 0xc) = local_3c;
          FUN_00027a8c/*=Py_INCREF*/(&_Py_FalseStruct);
          *(undefined **)(puVar6 + iVar2 * 4 + 0x10) = &_Py_FalseStruct;
          local_3c = (undefined *)0x0;
          puVar8 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar10,puVar6);
          if (puVar8 == (undefined *)0x0) {
            local_80 = 0x4b4a;
            local_7c = 0x1ad;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            local_6c = puVar7;
            local_68 = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          FUN_00026bb0/*=Py_DECREF*/(puVar6);
        }
        else {
          local_30[0] = local_3c;
          local_30[1] = &_Py_FalseStruct;
          local_34 = puVar3;
          puVar8 = (undefined *)FUN_0002e684(puVar10,local_30 + -iVar2,iVar11);
          if (puVar8 == (undefined *)0x0) {
            local_80 = 0x4b2f;
            local_7c = 0x1ad;
            puVar6 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_78 = (code *)(undefined *)0x0;
            local_6c = puVar7;
            local_68 = (undefined *)0x0;
            goto LAB_0003ae50;
          }
LAB_0003b8f8:
          FUN_00027104/*=Py_XDECREF*/(puVar3);
          FUN_00026bb0/*=Py_DECREF*/(local_3c);
          local_3c = (undefined *)0x0;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar10);
        puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,1,0);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4b4f;
          local_7c = 0x1ad;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_6c = puVar7;
          local_68 = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        uVar12 = *(undefined4 *)(puVar9 + 4);
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
        if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyTuple_Type), iVar2 == 0)) {
          puVar8 = (undefined *)PyObject_GetIter(puVar9);
          if (puVar8 == (undefined *)0x0) {
            local_80 = 0x4b56;
            local_7c = 0x1ad;
            puVar6 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            local_6c = puVar7;
            local_68 = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          pcVar13 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
          if (pcVar13 == (code *)0x0) {
            local_80 = 0x4b58;
            local_7c = 0x1ad;
            puVar6 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            local_6c = puVar7;
            local_68 = (undefined *)0x0;
            goto LAB_0003ae50;
          }
          iVar2 = -1;
        }
        else {
          pcVar13 = (code *)0x0;
          iVar2 = 0;
          FUN_00027a8c/*=Py_INCREF*/(puVar9);
          puVar8 = puVar9;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        goto LAB_0003b9b8;
      }
    }
    FUN_00027104/*=Py_XDECREF*/(local_58);
    local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
    local_58 = iVar5;
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4a9d;
      local_7c = 0x1ab;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_60 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015e128/*=clock_to_print_time*/);
    if (puVar3 == (undefined *)0x0) {
      local_80 = 0x4a9f;
      local_7c = 0x1ab;
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_60 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_84 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
    if (local_84 == (undefined *)0x0) {
      local_80 = 0x4aa2;
      local_7c = 0x1ab;
      puVar6 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_60 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_84,DAT_0015e12c/*=clock32_to_clock64*/);
    if (puVar6 == (undefined *)0x0) {
      local_80 = 0x4aa4;
      local_7c = 0x1ab;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_60 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_84);
    iVar11 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar6 + 4),&PyMethod_Type);
    if ((iVar11 == 0) || (iVar11 = *(int *)(puVar6 + 0xc), iVar11 == 0)) {
      iVar11 = 0;
      local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar6,iVar5);
    }
    else {
      puVar10 = *(undefined **)(puVar6 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar11);
      FUN_00027a8c/*=Py_INCREF*/(puVar10);
      FUN_00026bb0/*=Py_DECREF*/(puVar6);
      local_3c = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar10,iVar11,iVar5);
      puVar6 = puVar10;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar11);
    local_6c = local_3c;
    if (local_3c == (undefined *)0x0) {
      local_84 = local_3c;
      local_78 = (code *)local_3c;
      local_70 = local_3c;
      local_74 = local_3c;
      local_68 = local_3c;
      local_60 = local_3c;
      local_80 = 0x4ab3;
      local_7c = 0x1ab;
      puVar10 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar6);
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar3 + 4),&PyMethod_Type);
    if ((iVar5 == 0) || (iVar5 = *(int *)(puVar3 + 0xc), iVar5 == 0)) {
      iVar5 = 0;
      puVar4 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar3,local_3c);
    }
    else {
      puVar6 = *(undefined **)(puVar3 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(puVar6);
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      puVar4 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar6,iVar5,local_3c);
      puVar3 = puVar6;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    if (puVar4 == (undefined *)0x0) {
      local_80 = 0x4ac3;
      local_7c = 0x1ab;
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
      local_60 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    iVar5 = FUN_00027f04(local_60,puVar4);
    if (iVar5 != 0) goto LAB_0003eea0;
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    goto LAB_0003b0e8;
  }
  local_80 = 0x4a70;
  local_7c = 0x1ab;
  puVar6 = (undefined *)0x0;
  puVar10 = (undefined *)0x0;
  local_5c = (undefined *)0x0;
  puVar3 = (undefined *)0x0;
  puVar14 = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  local_78 = (code *)0x0;
  local_74 = (undefined *)0x0;
  local_70 = (undefined *)0x0;
  local_68 = (undefined *)0x0;
  local_58 = 0;
  puVar9 = local_6c;
  local_6c = (undefined *)0x0;
  local_60 = (undefined *)0x0;
LAB_0003ae50:
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00027104/*=Py_XDECREF*/(puVar8);
  FUN_00027104/*=Py_XDECREF*/(puVar3);
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  puVar9 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar6);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",local_80,local_7c,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_0003cc78:
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  FUN_00027104/*=Py_XDECREF*/(puVar14);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  return puVar9;
LAB_0003b9b8:
  if (pcVar13 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar8 + 8) <= iVar2) goto LAB_0003bc40;
      iVar5 = *(int *)(puVar8 + iVar2 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar8 + 8) <= iVar2) goto LAB_0003bc40;
      iVar5 = *(int *)(*(int *)(puVar8 + 0xc) + iVar2 * 4);
    }
    iVar2 = iVar2 + 1;
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
  }
  else {
    iVar5 = (*pcVar13)(puVar8);
    if (iVar5 == 0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 != 0) {
        iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
        if (iVar2 != 0) {
          PyErr_Clear();
          goto LAB_0003bc40;
        }
        local_80 = 0x4b74;
        local_7c = 0x1ad;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_6c = puVar7;
        local_68 = (undefined *)0x0;
        goto LAB_0003ae50;
      }
LAB_0003bc40:
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4ba8;
        local_7c = 0x1af;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar8 = (undefined *)FUN_0002e468(puVar4,local_64);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4baa;
        local_7c = 0x1af;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,5,0);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4bad;
        local_7c = 0x1af;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      if (puVar9 == &_Py_TrueStruct) {
        puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
        if (puVar8 == (undefined *)0x0) {
          local_80 = 0x4bbc;
          local_7c = 0x1b0;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)FUN_0002e468(puVar8,local_64);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4bbe;
          local_7c = 0x1b0;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar9,6,0);
        if (puVar8 == (undefined *)0x0) {
          local_80 = 0x4bc1;
          local_7c = 0x1b0;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e140/*=extend*/);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4bc4;
          local_7c = 0x1b0;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
        if ((iVar2 == 0) || (iVar2 = *(int *)(puVar9 + 0xc), iVar2 == 0)) {
          iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,puVar7);
          iVar2 = 0;
        }
        else {
          puVar6 = *(undefined **)(puVar9 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar2);
          FUN_00027a8c/*=Py_INCREF*/(puVar6);
          FUN_00026bb0/*=Py_DECREF*/(puVar9);
          iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar6,iVar2,puVar7);
          puVar9 = puVar6;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar2);
        if (iVar5 == 0) {
          local_80 = 0x4bd3;
          local_7c = 0x1b0;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        FUN_00026bb0/*=Py_DECREF*/(iVar5);
        puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4bdf;
          local_7c = 0x1b1;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)FUN_0002e468(puVar4,local_64);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4be1;
          local_7c = 0x1b1;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar9,6,0);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4be4;
          local_7c = 0x1b1;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar2 = PyObject_Size(puVar4);
        if (iVar2 == -1) {
          local_80 = 0x4be7;
          local_7c = 0x1b1;
          puVar6 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        if (iVar2 < 6) {
          puVar10 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = puVar10;
          goto LAB_0003cc44;
        }
        puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4bf3;
          local_7c = 0x1b2;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)FUN_0002e468(puVar4,local_64);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4bf5;
          local_7c = 0x1b2;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar9,6,0);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4bf8;
          local_7c = 0x1b2;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar2 = PyObject_Size(puVar4);
        if (iVar2 == -1) {
          local_80 = 0x4bfb;
          local_7c = 0x1b2;
          puVar6 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        puVar4 = (undefined *)PyLong_FromSsize_t(iVar2 + -5);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4bfd;
          local_7c = 0x1b2;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)PyTuple_New(3);
        uVar12 = DAT_0015ccc4;
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4bff;
          local_7c = 0x1b2;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
        *(undefined **)(puVar9 + 0x10) = puVar4;
        *(undefined4 *)(puVar9 + 0xc) = uVar12;
        FUN_00027a8c/*=Py_INCREF*/();
        *(undefined4 *)(puVar9 + 0x14) = uVar12;
        puVar4 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc04,puVar9,0);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4c0a;
          local_7c = 0x1b2;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        uVar12 = *(undefined4 *)(puVar4 + 4);
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
        if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyTuple_Type), iVar2 == 0)) {
          puVar9 = (undefined *)PyObject_GetIter(puVar4);
          if (puVar9 == (undefined *)0x0) {
            local_80 = 0x4c11;
            local_7c = 0x1b2;
            puVar6 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            local_78 = (code *)(undefined *)0x0;
            local_6c = puVar7;
            goto LAB_0003ae50;
          }
          local_78 = *(code **)(*(int *)(puVar9 + 4) + 0x70);
          if (local_78 == (code *)0x0) {
            local_80 = 0x4c13;
            local_7c = 0x1b2;
            puVar6 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_74 = (undefined *)0x0;
            local_70 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            local_78 = (code *)(undefined *)0x0;
            local_6c = puVar7;
            goto LAB_0003ae50;
          }
          local_84 = (undefined *)0xffffffff;
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/(puVar4);
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          puVar9 = puVar4;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        local_70 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        goto LAB_0003bf78;
      }
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4dc9;
        local_7c = 0x1c0;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4dcb;
        local_7c = 0x1c0;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e140/*=extend*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4dce;
        local_7c = 0x1c0;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = local_3c;
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
      if ((iVar2 == 0) || (iVar2 = *(int *)(puVar9 + 0xc), iVar2 == 0)) {
        iVar2 = 0;
        iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,local_60);
      }
      else {
        puVar6 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar2);
        FUN_00027a8c/*=Py_INCREF*/(puVar6);
        puVar9 = local_3c;
        local_3c = puVar6;
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_3c,iVar2,local_60);
      }
      FUN_00027104/*=Py_XDECREF*/(iVar2);
      if (iVar5 == 0) {
        local_80 = 0x4ddd;
        local_7c = 0x1c0;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4de9;
        local_7c = 0x1c1;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4deb;
        local_7c = 0x1c1;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e140/*=extend*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4dee;
        local_7c = 0x1c1;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = local_3c;
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
      if ((iVar2 == 0) || (iVar2 = *(int *)(puVar9 + 0xc), iVar2 == 0)) {
        iVar2 = 0;
        iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,puVar7);
      }
      else {
        puVar6 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar2);
        FUN_00027a8c/*=Py_INCREF*/(puVar6);
        puVar9 = local_3c;
        local_3c = puVar6;
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_3c,iVar2,puVar7);
      }
      FUN_00027104/*=Py_XDECREF*/(iVar2);
      if (iVar5 == 0) {
        local_80 = 0x4dfd;
        local_7c = 0x1c1;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4e09;
        local_7c = 0x1c2;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4e0b;
        local_7c = 0x1c2;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e140/*=extend*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4e0e;
        local_7c = 0x1c2;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = local_3c;
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
      if ((iVar2 == 0) || (iVar2 = *(int *)(puVar9 + 0xc), iVar2 == 0)) {
        iVar2 = 0;
        iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,local_68);
      }
      else {
        puVar6 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar2);
        FUN_00027a8c/*=Py_INCREF*/(puVar6);
        puVar9 = local_3c;
        local_3c = puVar6;
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_3c,iVar2,local_68);
      }
      FUN_00027104/*=Py_XDECREF*/(iVar2);
      if (iVar5 == 0) {
        local_80 = 0x4e1d;
        local_7c = 0x1c2;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e150/*=acq_tkms*/);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4e29;
        local_7c = 0x1c3;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_84 = (undefined *)FUN_0002c5d4(DAT_0015db54,puVar8);
      local_3c = local_84;
      if (local_84 == (undefined *)0x0) {
        local_80 = 0x4e2b;
        local_7c = 0x1c3;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_78 = (code *)local_84;
        local_74 = local_84;
        local_70 = local_84;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      puVar9 = local_3c;
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyLong_Type);
      if (iVar2 == 0) {
        local_74 = (undefined *)PyNumber_Long(puVar9);
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/();
        local_74 = local_3c;
      }
      puVar6 = (undefined *)0x0;
      if (local_74 == (undefined *)0x0) {
        local_84 = local_74;
        local_78 = (code *)local_74;
        local_70 = local_74;
        local_80 = 0x4e2e;
        local_7c = 0x1c3;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4e3b;
        local_7c = 0x1c4;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4e3d;
        local_7c = 0x1c4;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      iVar2 = PyObject_Size(puVar9);
      if (iVar2 == -1) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4e40;
        local_7c = 0x1c4;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)PyLong_FromSsize_t(iVar2);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4e42;
        local_7c = 0x1c4;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar4 = (undefined *)PyNumber_Multiply(local_74,DAT_0015db1c);
      local_3c = puVar4;
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4e44;
        local_7c = 0x1c4;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyLong_Type);
      if (iVar2 == 0) {
        puVar4 = (undefined *)PyNumber_Long(puVar4);
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/();
        puVar4 = local_3c;
      }
      puVar6 = (undefined *)0x0;
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4e46;
        local_7c = 0x1c4;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)PyObject_RichCompare(puVar9,puVar4,4);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4e49;
        local_7c = 0x1c4;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_3c);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4e4c;
        local_7c = 0x1c4;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      if (iVar2 == 0) {
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4e67;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_3c = (undefined *)FUN_0002e468(puVar9,local_64);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4e69;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = local_3c;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          local_3c = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar8 = local_3c;
      }
      else {
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4e4f;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar4 = (undefined *)FUN_0002e468(local_3c,local_64);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4e51;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4e54;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4e56;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        iVar2 = PyObject_Size(puVar9);
        if (iVar2 == -1) {
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_80 = 0x4e59;
          local_7c = 0x1c4;
          local_70 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar9 = (undefined *)PyLong_FromSsize_t(iVar2);
        if (puVar9 == (undefined *)0x0) {
          puVar6 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          puVar3 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_80 = 0x4e5b;
          local_7c = 0x1c4;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_3c = (undefined *)PyNumber_Subtract(puVar9,local_74);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4e5d;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar8 = (undefined *)FUN_0002a7b4(puVar4,0,0,&local_3c,0,0,0,0);
        if (puVar8 == (undefined *)0x0) {
          local_80 = 0x4e60;
          local_7c = 0x1c4;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
      }
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4e6f;
        local_7c = 0x1c4;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar6 = (undefined *)0x0;
      iVar2 = PyObject_SetItem(local_3c,local_64,puVar8);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4e71;
        local_7c = 0x1c4;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4e7c;
        local_7c = 0x1c5;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4e7e;
        local_7c = 0x1c5;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      iVar2 = PyObject_Size(puVar9);
      if (iVar2 == -1) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4e81;
        local_7c = 0x1c5;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)PyLong_FromSsize_t(iVar2);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4e83;
        local_7c = 0x1c5;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar4 = (undefined *)PyNumber_Multiply(local_74,DAT_0015db1c);
      local_3c = puVar4;
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4e85;
        local_7c = 0x1c5;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyLong_Type);
      if (iVar2 == 0) {
        puVar4 = (undefined *)PyNumber_Long(puVar4);
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/();
        puVar4 = local_3c;
      }
      puVar6 = (undefined *)0x0;
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4e87;
        local_7c = 0x1c5;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)PyObject_RichCompare(puVar9,puVar4,4);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4e8a;
        local_7c = 0x1c5;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_3c);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4e8d;
        local_7c = 0x1c5;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      if (iVar2 == 0) {
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4ea8;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_3c = (undefined *)FUN_0002e468(puVar9,local_64);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4eaa;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = local_3c;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          local_3c = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar8 = local_3c;
      }
      else {
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4e90;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar4 = (undefined *)FUN_0002e468(local_3c,local_64);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4e92;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4e95;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4e97;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        iVar2 = PyObject_Size(puVar9);
        if (iVar2 == -1) {
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_80 = 0x4e9a;
          local_7c = 0x1c5;
          local_70 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar9 = (undefined *)PyLong_FromSsize_t(iVar2);
        if (puVar9 == (undefined *)0x0) {
          puVar6 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          puVar3 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_80 = 0x4e9c;
          local_7c = 0x1c5;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_3c = (undefined *)PyNumber_Subtract(puVar9,local_74);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4e9e;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar8 = (undefined *)FUN_0002a7b4(puVar4,0,0,&local_3c,0,0,0,0);
        if (puVar8 == (undefined *)0x0) {
          local_80 = 0x4ea1;
          local_7c = 0x1c5;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
      }
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4eb0;
        local_7c = 0x1c5;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar6 = (undefined *)0x0;
      iVar2 = PyObject_SetItem(local_3c,local_64,puVar8);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4eb2;
        local_7c = 0x1c5;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4ebd;
        local_7c = 0x1c6;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4ebf;
        local_7c = 0x1c6;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      iVar2 = PyObject_Size(puVar9);
      if (iVar2 == -1) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4ec2;
        local_7c = 0x1c6;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)PyLong_FromSsize_t(iVar2);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4ec4;
        local_7c = 0x1c6;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar4 = (undefined *)PyNumber_Multiply(local_74,DAT_0015db1c);
      local_3c = puVar4;
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4ec6;
        local_7c = 0x1c6;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyLong_Type);
      if (iVar2 == 0) {
        puVar4 = (undefined *)PyNumber_Long(puVar4);
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/();
        puVar4 = local_3c;
      }
      puVar6 = (undefined *)0x0;
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4ec8;
        local_7c = 0x1c6;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)PyObject_RichCompare(puVar9,puVar4,4);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4ecb;
        local_7c = 0x1c6;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_3c);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4ece;
        local_7c = 0x1c6;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      if (iVar2 == 0) {
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4ee9;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_3c = (undefined *)FUN_0002e468(puVar9,local_64);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4eeb;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = local_3c;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          local_3c = (undefined *)0x0;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar8 = local_3c;
      }
      else {
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4ed1;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar4 = (undefined *)FUN_0002e468(local_3c,local_64);
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x4ed3;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4ed6;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar9 = (undefined *)FUN_0002e468(local_3c,local_64);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4ed8;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        iVar2 = PyObject_Size(puVar9);
        if (iVar2 == -1) {
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_80 = 0x4edb;
          local_7c = 0x1c6;
          local_70 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar9 = (undefined *)PyLong_FromSsize_t(iVar2);
        if (puVar9 == (undefined *)0x0) {
          puVar6 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          puVar3 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_80 = 0x4edd;
          local_7c = 0x1c6;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_3c = (undefined *)PyNumber_Subtract(puVar9,local_74);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4edf;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        puVar8 = (undefined *)FUN_0002a7b4(puVar4,0,0,&local_3c,0,0,0,0);
        if (puVar8 == (undefined *)0x0) {
          local_80 = 0x4ee2;
          local_7c = 0x1c6;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
      }
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4ef1;
        local_7c = 0x1c6;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar6 = (undefined *)0x0;
      iVar2 = PyObject_SetItem(local_3c,local_64,puVar8);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4ef3;
        local_7c = 0x1c6;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4efe;
        local_7c = 0x1c8;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e154/*=msg_show*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4f00;
        local_7c = 0x1c8;
        puVar6 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_3c);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4f03;
        local_7c = 0x1c8;
        local_70 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      if (iVar2 != 0) {
        local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x4f0a;
          local_7c = 0x1c8;
          puVar6 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        iVar2 = PyObject_Size();
        if (iVar2 == -1) {
          local_84 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_80 = 0x4f0c;
          local_7c = 0x1c8;
          local_70 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        if (iVar2 != 0) {
          puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,local_54);
          local_3c = puVar8;
          if (puVar8 == (undefined *)0x0) {
            puVar6 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_78 = (code *)0x0;
            local_70 = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            local_5c = (undefined *)0x0;
            puVar14 = (undefined *)0x0;
            local_80 = 0x4f1a;
            local_7c = 0x1c9;
            puVar10 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar4 = (undefined *)0x0;
            local_6c = puVar7;
            goto LAB_0003ae50;
          }
          uVar12 = *(undefined4 *)(puVar8 + 4);
          iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
          if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyTuple_Type), iVar2 == 0)) {
            puVar8 = (undefined *)PyObject_GetIter(puVar8);
            if (puVar8 == (undefined *)0x0) {
              local_80 = 0x4f20;
              local_7c = 0x1c9;
              puVar6 = (undefined *)0x0;
              puVar10 = (undefined *)0x0;
              local_5c = (undefined *)0x0;
              puVar3 = (undefined *)0x0;
              puVar14 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_78 = (code *)0x0;
              local_70 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              puVar4 = (undefined *)0x0;
              local_6c = puVar7;
              goto LAB_0003ae50;
            }
            local_78 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
            if (local_78 == (code *)0x0) {
              local_80 = 0x4f22;
              local_7c = 0x1c9;
              puVar6 = (undefined *)0x0;
              puVar10 = (undefined *)0x0;
              local_5c = (undefined *)0x0;
              puVar3 = (undefined *)0x0;
              puVar14 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_78 = (code *)0x0;
              local_70 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              puVar4 = (undefined *)0x0;
              local_6c = puVar7;
              goto LAB_0003ae50;
            }
            iVar2 = -1;
          }
          else {
            FUN_00027a8c/*=Py_INCREF*/(puVar8);
            local_78 = (code *)0x0;
            iVar2 = 0;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_3c);
          puVar10 = (undefined *)0x0;
          goto LAB_0003db38;
        }
      }
      local_3c = (undefined *)0x0;
      local_78 = (code *)0x0;
      puVar10 = (undefined *)0x0;
      goto LAB_0003d844;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(local_58);
  iVar11 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar5);
  puVar9 = DAT_0015cc98;
  local_58 = iVar5;
  if (iVar11 < 0) {
    local_80 = 0x4b7c;
    local_7c = 0x1ad;
    puVar6 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_70 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_68 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  if (iVar11 == 0) {
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
  }
  else {
    puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e134/*=per_step_mm*/);
    if (puVar6 == (undefined *)0x0) {
      local_80 = 0x4b7e;
      local_7c = 0x1ad;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      local_68 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e138/*=mcu_freq*/);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4b80;
      local_7c = 0x1ad;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      local_68 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    puVar3 = (undefined *)PyNumber_TrueDivide(iVar5,local_3c);
    if (puVar3 == (undefined *)0x0) {
      local_80 = 0x4b82;
      local_7c = 0x1ad;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      local_68 = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_3c = (undefined *)PyNumber_TrueDivide(puVar6,puVar3);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4b85;
      local_7c = 0x1ad;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar9 = local_3c;
      local_5c = (undefined *)0x0;
      puVar14 = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      local_68 = (undefined *)0x0;
      local_3c = (undefined *)0x0;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar6);
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    puVar9 = local_3c;
    local_3c = (undefined *)0x0;
  }
  local_3c = (undefined *)PyTuple_New(2);
  if (local_3c == (undefined *)0x0) {
    local_80 = 0x4b8f;
    local_7c = 0x1ad;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    local_68 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  *(undefined **)(local_3c + 0xc) = puVar9;
  uVar12 = DAT_0015cca0;
  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cca0);
  *(undefined4 *)(local_3c + 0x10) = uVar12;
  puVar6 = (undefined *)0x0;
  puVar9 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc2c,local_3c,0);
  if (puVar9 == (undefined *)0x0) {
    local_80 = 0x4b97;
    local_7c = 0x1ad;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    local_68 = (undefined *)0x0;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  iVar5 = FUN_00027f04(local_68,puVar9);
  if (iVar5 != 0) goto LAB_0003f46c;
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  goto LAB_0003b9b8;
LAB_0003bf78:
  if (local_78 == (code *)0x0) {
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyList_Type);
    if (iVar2 == 0) {
      if (*(int *)(puVar9 + 8) <= (int)local_84) goto LAB_0003c414;
      local_5c = *(undefined **)(puVar9 + (int)local_84 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar9 + 8) <= (int)local_84) goto LAB_0003c414;
      local_5c = *(undefined **)(*(int *)(puVar9 + 0xc) + (int)local_84 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/(local_5c);
    local_84 = (undefined *)((int)local_84 + 1);
  }
  else {
    local_5c = (undefined *)(*local_78)(puVar9);
    if (local_5c == (undefined *)0x0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 != 0) {
        iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
        if (iVar2 != 0) {
          PyErr_Clear();
          goto LAB_0003c414;
        }
        local_80 = 0x4c2f;
        local_7c = 0x1b2;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
LAB_0003c414:
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4ca4;
        local_7c = 0x1b5;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_3c = (undefined *)FUN_0002e468(puVar9,local_64);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4ca6;
        local_7c = 0x1b5;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,6,0);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4ca9;
        local_7c = 0x1b5;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_0002a7b4(puVar9,0,0xfffffffa,0,0,&DAT_0015ce34,0,1);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4cac;
        local_7c = 0x1b5;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = local_3c;
      uVar12 = *(undefined4 *)(local_3c + 4);
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
      if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyTuple_Type), iVar2 == 0)) {
        puVar9 = (undefined *)PyObject_GetIter(puVar9);
        if (puVar9 == (undefined *)0x0) {
          local_80 = 0x4cb3;
          local_7c = 0x1b5;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_78 = *(code **)(*(int *)(puVar9 + 4) + 0x70);
        if (local_78 == (code *)0x0) {
          local_80 = 0x4cb5;
          local_7c = 0x1b5;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        local_84 = (undefined *)0xffffffff;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(puVar9);
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      goto LAB_0003c558;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  puVar6 = (undefined *)PyList_New(0);
  puVar4 = puVar6;
  puVar10 = local_5c;
  if (puVar6 == (undefined *)0x0) {
    local_80 = 0x4c3f;
    local_7c = 0x1b3;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  iVar2 = 0;
  local_4c = local_70;
  do {
    local_70 = (undefined *)PyLong_FromLong(iVar2);
    if (local_70 == (undefined *)0x0) {
      local_70 = local_4c;
      local_80 = 0x4c42;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00027104/*=Py_XDECREF*/(local_4c);
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
    if (puVar8 == (undefined *)0x0) {
      local_80 = 0x4c46;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    local_3c = (undefined *)FUN_0002e468(puVar8,local_64);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4c48;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,6,0);
    if (puVar8 == (undefined *)0x0) {
      local_80 = 0x4c4b;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_3c = (undefined *)PyNumber_Add(local_5c,local_70);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4c4e;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    puVar3 = (undefined *)FUN_0002e468(puVar8,local_3c);
    if (puVar3 == (undefined *)0x0) {
      local_80 = 0x4c50;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4c54;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    puVar8 = (undefined *)FUN_0002e468(local_3c,local_64);
    if (puVar8 == (undefined *)0x0) {
      local_80 = 0x4c56;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_3c = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,6,0);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4c59;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    puVar8 = (undefined *)FUN_0002e468(local_3c,local_5c);
    if (puVar8 == (undefined *)0x0) {
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_78 = (code *)0x0;
      local_74 = (undefined *)0x0;
      local_80 = 0x4c5c;
      local_7c = 0x1b3;
      local_5c = (undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    local_3c = (undefined *)PyNumber_Subtract(puVar3,puVar8);
    if (local_3c == (undefined *)0x0) {
      local_80 = 0x4c5f;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    puVar8 = local_3c;
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyLong_Type);
    if (iVar5 == 0) {
      puVar8 = (undefined *)PyNumber_Absolute(puVar8);
    }
    else if (*(int *)(puVar8 + 8) < 0) {
      puVar8 = (undefined *)FUN_00027a50(puVar8);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      puVar8 = local_3c;
    }
    if (puVar8 == (undefined *)0x0) {
      local_80 = 0x4c63;
      local_7c = 0x1b3;
      puVar6 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_78 = (code *)(undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = (undefined *)0x0;
    puVar3 = (undefined *)FUN_00027f04(puVar6,puVar8);
    if (puVar3 != (undefined *)0x0) {
      puVar6 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_78 = (code *)0x0;
      local_80 = 0x4c66;
      local_7c = 0x1b3;
      local_74 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_5c = (undefined *)0x0;
      local_6c = puVar7;
      goto LAB_0003ae50;
    }
    iVar2 = iVar2 + 1;
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    local_4c = local_70;
  } while (iVar2 != 5);
  FUN_00027104/*=Py_XDECREF*/(puVar14);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
  puVar14 = puVar6;
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4c73;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar8 = (undefined *)FUN_0002e468(puVar4,local_64);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4c75;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,6,0);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4c78;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,puVar6);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4c7b;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  local_3c = (undefined *)FUN_0002c920(puVar6,puVar8);
  if (local_3c == (undefined *)0x0) {
    local_80 = 0x4c7d;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)PyNumber_Add(local_5c,local_3c);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4c80;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = puVar3;
  local_3c = (undefined *)FUN_0002e468(puVar4,puVar8);
  if (local_3c == (undefined *)0x0) {
    puVar6 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    puVar3 = (undefined *)0x0;
    local_80 = 0x4c83;
    local_7c = 0x1b4;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4c87;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar4 = (undefined *)FUN_0002e468(puVar8,local_64);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4c89;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar4,6,0);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4c8c;
    local_7c = 0x1b4;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar2 = PyObject_SetItem(puVar8,local_5c,local_3c);
  if (iVar2 < 0) goto LAB_0003fdcc;
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  goto LAB_0003bf78;
LAB_0003c558:
  if (local_78 == (code *)0x0) {
    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyList_Type);
    if (iVar2 == 0) {
      if (*(int *)(puVar9 + 8) <= (int)local_84) goto LAB_0003cad0;
      local_3c = *(undefined **)(puVar9 + (int)local_84 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar9 + 8) <= (int)local_84) goto LAB_0003cad0;
      local_3c = *(undefined **)(*(int *)(puVar9 + 0xc) + (int)local_84 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_84 = (undefined *)((int)local_84 + 1);
  }
  else {
    puVar4 = (undefined *)(*local_78)(puVar9);
    local_3c = puVar4;
    if (puVar4 == (undefined *)0x0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 != 0) {
        iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
        if (iVar2 != 0) {
          PyErr_Clear();
          goto LAB_0003cad0;
        }
        local_80 = 0x4cd1;
        local_7c = 0x1b5;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
LAB_0003cad0:
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4d87;
        local_7c = 0x1bd;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
      }
      else {
        puVar8 = (undefined *)FUN_0002e468(puVar9,local_64);
        if (puVar8 == (undefined *)0x0) {
          local_80 = 0x4d89;
          local_7c = 0x1bd;
          puVar6 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_78 = (code *)(undefined *)0x0;
          local_6c = puVar7;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar9);
          puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,6,0);
          if (puVar9 == (undefined *)0x0) {
            local_80 = 0x4d8c;
            local_7c = 0x1bd;
            puVar6 = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_74 = (undefined *)0x0;
            puVar4 = (undefined *)0x0;
            local_78 = (code *)(undefined *)0x0;
            local_6c = puVar7;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(puVar8);
            puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
            if (puVar8 == (undefined *)0x0) {
              local_80 = 0x4d8f;
              local_7c = 0x1bd;
              puVar6 = (undefined *)0x0;
              puVar3 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_74 = (undefined *)0x0;
              puVar4 = (undefined *)0x0;
              local_78 = (code *)(undefined *)0x0;
              local_6c = puVar7;
            }
            else {
              local_3c = (undefined *)FUN_0002e468(puVar8,local_64);
              if (local_3c == (undefined *)0x0) {
                local_80 = 0x4d91;
                local_7c = 0x1bd;
                puVar6 = (undefined *)0x0;
                puVar3 = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                local_74 = (undefined *)0x0;
                puVar4 = (undefined *)0x0;
                local_78 = (code *)(undefined *)0x0;
                local_6c = puVar7;
              }
              else {
                puVar6 = (undefined *)0x0;
                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,6,0);
                if (puVar8 == (undefined *)0x0) {
                  local_80 = 0x4d94;
                  local_7c = 0x1bd;
                  puVar6 = (undefined *)0x0;
                  puVar3 = (undefined *)0x0;
                  local_84 = (undefined *)0x0;
                  local_74 = (undefined *)0x0;
                  puVar4 = (undefined *)0x0;
                  local_78 = (code *)(undefined *)0x0;
                  local_6c = puVar7;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(local_3c);
                  local_3c = (undefined *)0x0;
                  iVar2 = PyObject_Size(puVar8);
                  if (iVar2 == -1) {
                    local_84 = (undefined *)0x0;
                    local_80 = 0x4d97;
                    local_7c = 0x1bd;
                    local_78 = (code *)0x0;
                    local_74 = (undefined *)0x0;
                    puVar3 = (undefined *)0x0;
                    puVar4 = (undefined *)0x0;
                    local_6c = puVar7;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(puVar8);
                    puVar8 = (undefined *)FUN_0002a7b4(puVar9,iVar2 + -6,0,0,0,0,1,0);
                    if (puVar8 == (undefined *)0x0) {
                      local_80 = 0x4d99;
                      local_7c = 0x1bd;
                      puVar6 = (undefined *)0x0;
                      puVar3 = (undefined *)0x0;
                      local_84 = (undefined *)0x0;
                      local_74 = (undefined *)0x0;
                      puVar4 = (undefined *)0x0;
                      local_78 = (code *)(undefined *)0x0;
                      local_6c = puVar7;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(puVar9);
                      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
                      if (puVar9 == (undefined *)0x0) {
                        local_80 = 0x4d9c;
                        local_7c = 0x1bd;
                        puVar6 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        local_84 = (undefined *)0x0;
                        local_74 = (undefined *)0x0;
                        puVar4 = (undefined *)0x0;
                        local_78 = (code *)(undefined *)0x0;
                        local_6c = puVar7;
                      }
                      else {
                        local_3c = (undefined *)FUN_0002e468(puVar9,local_64);
                        if (local_3c == (undefined *)0x0) {
                          puVar6 = (undefined *)0x0;
                          local_84 = (undefined *)0x0;
                          local_78 = (code *)0x0;
                          puVar3 = (undefined *)0x0;
                          local_80 = 0x4d9e;
                          local_7c = 0x1bd;
                          local_74 = (undefined *)0x0;
                          puVar4 = (undefined *)0x0;
                          local_6c = puVar7;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(puVar9);
                          iVar2 = FUN_0002d850(local_3c,6,puVar8,0,0);
                          if (-1 < iVar2) {
                            FUN_00026bb0/*=Py_DECREF*/(local_3c);
                            local_3c = (undefined *)0x0;
                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
LAB_0003cc44:
                            FUN_00027104/*=Py_XDECREF*/(0);
                            puVar9 = &_Py_NoneStruct;
                            FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                            local_78 = (code *)0x0;
                            local_74 = (undefined *)0x0;
                            local_6c = puVar7;
                            goto LAB_0003cc78;
                          }
                          puVar6 = (undefined *)0x0;
                          local_84 = (undefined *)0x0;
                          local_78 = (code *)0x0;
                          local_80 = 0x4da1;
                          local_7c = 0x1bd;
                          local_74 = (undefined *)0x0;
                          puVar3 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          puVar4 = (undefined *)0x0;
                          local_6c = puVar7;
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
      goto LAB_0003ae50;
    }
  }
  puVar1 = local_3c;
  puVar6 = (undefined *)0x0;
  puVar3 = local_3c;
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
  local_5c = puVar1;
  if (local_3c == (undefined *)0x0) {
    local_80 = 0x4ce1;
    local_7c = 0x1b6;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar8 = (undefined *)FUN_0002e468(local_3c,local_64);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4ce3;
    local_7c = 0x1b6;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  local_3c = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,4,1);
  if (local_3c == (undefined *)0x0) {
    local_80 = 0x4ce7;
    local_7c = 0x1b6;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar4 = (undefined *)FUN_0002a030(local_3c,DAT_0015ccc4,1);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4ce9;
    local_7c = 0x1b6;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = (undefined *)0x0;
  iVar2 = FUN_0002d850(puVar8,4,puVar4,0,1);
  if (iVar2 < 0) {
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_80 = 0x4cec;
    local_7c = 0x1b6;
    local_74 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4cf7;
    local_7c = 0x1b7;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar4 = (undefined *)FUN_0002e468(puVar8,local_64);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4cf9;
    local_7c = 0x1b7;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar4,4,0);
  if (puVar8 == (undefined *)0x0) {
    local_80 = 0x4cfc;
    local_7c = 0x1b7;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)PyObject_RichCompare(puVar8,DAT_0015dbcc,5);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4cff;
    local_7c = 0x1b7;
    puVar6 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar4);
  if (-1 < iVar2) {
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    if (iVar2 != 0) {
      FUN_00027a8c/*=Py_INCREF*/(puVar1);
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      puVar4 = puVar1;
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4d0e;
        local_7c = 0x1b8;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_3c = (undefined *)FUN_0002e468(puVar8,local_64);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4d10;
        local_7c = 0x1b8;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar6 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,0);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4d13;
        local_7c = 0x1b8;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      puVar3 = (undefined *)PyObject_RichCompare(puVar1,puVar8,0);
      if (puVar3 == (undefined *)0x0) {
        local_80 = 0x4d16;
        local_7c = 0x1b8;
        puVar6 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_80 = 0x4d17;
        local_7c = 0x1b8;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      if (iVar2 == 0) {
        FUN_00027a8c/*=Py_INCREF*/(puVar8);
        local_3c = puVar8;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(puVar1);
        local_3c = puVar1;
      }
      puVar6 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      FUN_00026bb0/*=Py_DECREF*/(puVar1);
      puVar4 = local_3c;
      FUN_00027a8c/*=Py_INCREF*/(local_3c);
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4d25;
        local_7c = 0x1b8;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar8 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4d27;
        local_7c = 0x1b8;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      iVar2 = FUN_0002d850(puVar8,0,puVar4,0,0);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4d2a;
        local_7c = 0x1b8;
        local_74 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      FUN_00027a8c/*=Py_INCREF*/(puVar1);
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4d37;
        local_7c = 0x1b9;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar4 = puVar1;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_3c = (undefined *)FUN_0002e468(puVar8,local_64);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4d39;
        local_7c = 0x1b9;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar4 = puVar1;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_3c,1,0);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4d3c;
        local_7c = 0x1b9;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar4 = puVar1;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      puVar3 = (undefined *)PyObject_RichCompare(puVar1,puVar8,4);
      if (puVar3 == (undefined *)0x0) {
        local_80 = 0x4d3f;
        local_7c = 0x1b9;
        puVar6 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar4 = puVar1;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_74 = (undefined *)0x0;
        local_80 = 0x4d40;
        local_7c = 0x1b9;
        puVar4 = puVar1;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      if (iVar2 == 0) {
        FUN_00027a8c/*=Py_INCREF*/(puVar8);
        local_3c = puVar8;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(puVar1);
        local_3c = puVar1;
      }
      puVar6 = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      FUN_00026bb0/*=Py_DECREF*/(puVar1);
      puVar4 = local_3c;
      FUN_00027a8c/*=Py_INCREF*/(local_3c);
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4d4e;
        local_7c = 0x1b9;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar8 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4d50;
        local_7c = 0x1b9;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      iVar2 = FUN_0002d850(puVar8,1,puVar4,0,0);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4d53;
        local_7c = 0x1b9;
        local_74 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4d5e;
        local_7c = 0x1ba;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar8 = (undefined *)FUN_0002e468(puVar4,local_64);
      if (puVar8 == (undefined *)0x0) {
        local_80 = 0x4d60;
        local_7c = 0x1ba;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,3,1);
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4d64;
        local_7c = 0x1ba;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_3c = (undefined *)PyNumber_InPlaceAdd(puVar4,puVar1);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4d66;
        local_7c = 0x1ba;
        puVar6 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_78 = (code *)(undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      iVar2 = FUN_0002d850(puVar8,3,local_3c,0,1);
      if (iVar2 < 0) {
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_80 = 0x4d69;
        local_7c = 0x1ba;
        local_74 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
    }
    goto LAB_0003c558;
  }
  puVar6 = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  local_80 = 0x4d01;
  local_7c = 0x1b7;
  local_78 = (code *)0x0;
  puVar3 = (undefined *)0x0;
  local_74 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  local_6c = puVar7;
  goto LAB_0003ae50;
LAB_0003fdcc:
  puVar6 = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  local_78 = (code *)0x0;
  local_74 = (undefined *)0x0;
  local_80 = 0x4c8f;
  local_7c = 0x1b4;
  puVar3 = (undefined *)0x0;
  puVar4 = (undefined *)0x0;
  local_5c = (undefined *)0x0;
  local_6c = puVar7;
  goto LAB_0003ae50;
LAB_0003db38:
  local_3c = (undefined *)0x0;
  if (local_78 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar8 + 8) <= iVar2) goto LAB_0003def4;
      local_3c = *(undefined **)(puVar8 + iVar2 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar8 + 8) <= iVar2) goto LAB_0003def4;
      local_3c = *(undefined **)(*(int *)(puVar8 + 0xc) + iVar2 * 4);
    }
    iVar2 = iVar2 + 1;
    FUN_00027a8c/*=Py_INCREF*/();
  }
  else {
    local_3c = (undefined *)(*local_78)(puVar8);
    if (local_3c == (undefined *)0x0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 != 0) {
        iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
        if (iVar2 != 0) {
          PyErr_Clear();
          goto LAB_0003def4;
        }
        local_80 = 0x4f3e;
        local_7c = 0x1c9;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
LAB_0003def4:
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4fb1;
        local_7c = 0x1cb;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d6ac/*=print_msg*/);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x4fb3;
        local_7c = 0x1cb;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      puVar6 = DAT_0015e164/*=APAX_CH%d_CHART*/;
      local_3c = (undefined *)0x0;
      if (DAT_0015e164/*=APAX_CH%d_CHART*/ == &_Py_NoneStruct) {
LAB_0003e16c:
        local_3c = (undefined *)PyNumber_Remainder(puVar6,local_64);
      }
      else {
        iVar5 = *(int *)(local_64 + 4);
        iVar2 = FUN_00029378(*(undefined4 *)(iVar5 + 0x54),0x10000000);
        if ((iVar2 != 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar5,&PyUnicode_Type), iVar2 == 0))
        goto LAB_0003e16c;
        local_3c = (undefined *)PyUnicode_Format(puVar6,local_64);
      }
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x4fb6;
        local_7c = 0x1cb;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_84 = (undefined *)PyList_New(0);
      if (local_84 == (undefined *)0x0) {
        local_80 = 0x4fb8;
        local_7c = 0x1cb;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_38 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
      if (local_38 == (undefined *)0x0) {
        local_80 = 0x4fba;
        local_7c = 0x1cb;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar6 = (undefined *)FUN_0002e468(local_38,local_64);
      if (puVar6 == (undefined *)0x0) {
        local_80 = 0x4fbc;
        local_7c = 0x1cb;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_38);
      local_38 = (undefined *)0x0;
      local_38 = (undefined *)PyNumber_Negative(local_54);
      if (local_38 == (undefined *)0x0) {
        local_80 = 0x4fbf;
        local_7c = 0x1cb;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar4 = (undefined *)FUN_0002a7b4(puVar6,0,0,&local_38,0,0,0,0);
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x4fc1;
        local_7c = 0x1cb;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_78 = (code *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar6);
      FUN_00026bb0/*=Py_DECREF*/(local_38);
      uVar12 = *(undefined4 *)(puVar4 + 4);
      local_38 = (undefined *)0x0;
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
      if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyTuple_Type), iVar2 == 0)) {
        local_38 = (undefined *)PyObject_GetIter(puVar4);
        if (local_38 == (undefined *)0x0) {
          local_80 = 0x4fc9;
          local_7c = 0x1cb;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        pcVar13 = *(code **)(*(int *)(local_38 + 4) + 0x70);
        if (pcVar13 == (code *)0x0) {
          puVar6 = (undefined *)0x0;
          local_78 = (code *)0x0;
          local_80 = 0x4fcb;
          local_7c = 0x1cb;
          local_70 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        iVar2 = -1;
      }
      else {
        pcVar13 = (code *)0x0;
        iVar2 = 0;
        local_38 = puVar4;
        FUN_00027a8c/*=Py_INCREF*/(puVar4);
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      local_78 = (code *)0x0;
      goto LAB_0003e0cc;
    }
  }
  puVar14 = local_3c;
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  local_3c = (undefined *)0x0;
  puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e158/*=dbg_file*/);
  puVar10 = puVar14;
  if (puVar9 == (undefined *)0x0) {
    local_80 = 0x4f4e;
    local_7c = 0x1ca;
    puVar6 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar4 = (undefined *)FUN_0002e468(puVar9,local_64);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4f50;
    local_7c = 0x1ca;
    puVar6 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e15c/*=write*/);
  if (puVar9 == (undefined *)0x0) {
    local_80 = 0x4f53;
    local_7c = 0x1ca;
    puVar6 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4f56;
    local_7c = 0x1ca;
    puVar6 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar3 = (undefined *)FUN_0002e468(puVar4,local_64);
  if (puVar3 == (undefined *)0x0) {
    local_80 = 0x4f58;
    local_7c = 0x1ca;
    puVar6 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)PyNumber_Negative(local_54);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4f5b;
    local_7c = 0x1ca;
    puVar6 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar6 = (undefined *)PyNumber_Add(puVar4,puVar14);
  if (puVar6 == (undefined *)0x0) {
    local_80 = 0x4f5d;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_0002e468(puVar3,puVar6);
  if (puVar4 == (undefined *)0x0) {
    local_80 = 0x4f60;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  FUN_00026bb0/*=Py_DECREF*/(puVar6);
  puVar6 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/);
  if (puVar6 == (undefined *)0x0) {
    local_80 = 0x4f64;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar3 = (undefined *)FUN_0002e468(puVar6,local_64);
  if (puVar3 == (undefined *)0x0) {
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_70 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_80 = 0x4f66;
    local_7c = 0x1ca;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar6);
  puVar6 = (undefined *)PyNumber_Negative(local_54);
  if (puVar6 == (undefined *)0x0) {
    local_80 = 0x4f69;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  local_84 = (undefined *)PyNumber_Add(puVar6,puVar14);
  if (local_84 == (undefined *)0x0) {
    local_80 = 0x4f6b;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar6);
  puVar6 = (undefined *)FUN_0002e468(puVar3,local_84);
  if (puVar6 == (undefined *)0x0) {
    local_80 = 0x4f6e;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  FUN_00026bb0/*=Py_DECREF*/(local_84);
  local_84 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
  if (local_84 == (undefined *)0x0) {
    local_80 = 0x4f72;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  puVar3 = (undefined *)FUN_0002e468(local_84,local_64);
  if (puVar3 == (undefined *)0x0) {
    local_80 = 0x4f74;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_84);
  local_84 = (undefined *)PyNumber_Negative(local_54);
  if (local_84 == (undefined *)0x0) {
    local_80 = 0x4f77;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  local_38 = (undefined *)PyNumber_Add(local_84,puVar14);
  if (local_38 == (undefined *)0x0) {
    local_80 = 0x4f79;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_84);
  local_84 = (undefined *)FUN_0002e468(puVar3,local_38);
  if (local_84 == (undefined *)0x0) {
    local_80 = 0x4f7c;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  local_38 = (undefined *)PyTuple_New(3);
  if (local_38 == (undefined *)0x0) {
    local_80 = 0x4f80;
    local_7c = 0x1ca;
    local_5c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar14 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_78 = (code *)(undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  *(undefined **)(local_38 + 0xc) = puVar4;
  *(undefined **)(local_38 + 0x14) = local_84;
  *(undefined **)(local_38 + 0x10) = puVar6;
  iVar5 = PyUnicode_Format(DAT_0015e160/*=%.3f\t%d\t%.6f\n*/,local_38);
  if (iVar5 == 0) {
    puVar6 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_78 = (code *)0x0;
    local_70 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_5c = (undefined *)0x0;
    local_80 = 0x4f8b;
    local_7c = 0x1ca;
    puVar14 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_6c = puVar7;
    goto LAB_0003ae50;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_38);
  local_38 = (undefined *)0x0;
  iVar11 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
  puVar4 = puVar9;
  if ((iVar11 != 0) && (local_38 = *(undefined **)(puVar9 + 0xc), local_38 != (undefined *)0x0)) {
    puVar4 = *(undefined **)(puVar9 + 8);
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00027a8c/*=Py_INCREF*/(puVar4);
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
  }
  if (local_38 == (undefined *)0x0) {
    local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,iVar5);
  }
  else {
    local_3c = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar4,local_38,iVar5);
  }
  FUN_00027104/*=Py_XDECREF*/(local_38);
  local_38 = (undefined *)0x0;
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  if (local_3c == (undefined *)0x0) goto LAB_00041a8c;
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  goto LAB_0003db38;
LAB_0003e0cc:
  puVar6 = local_38;
  if (pcVar13 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_38 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar6 + 8) <= iVar2) goto LAB_0003e1fc;
      puVar6 = *(undefined **)(puVar6 + iVar2 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar6 + 8) <= iVar2) goto LAB_0003e1fc;
      puVar6 = *(undefined **)(*(int *)(puVar6 + 0xc) + iVar2 * 4);
    }
    iVar2 = iVar2 + 1;
    FUN_00027a8c/*=Py_INCREF*/(puVar6);
  }
  else {
    puVar6 = (undefined *)(*pcVar13)(local_38);
    if (puVar6 == (undefined *)0x0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 != 0) {
        iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
        if (iVar2 != 0) {
          PyErr_Clear();
          goto LAB_0003e1fc;
        }
        local_80 = 0x4fe7;
        local_7c = 0x1cb;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
LAB_0003e1fc:
      FUN_00026bb0/*=Py_DECREF*/(local_38);
      local_38 = (undefined *)0x0;
      local_38 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,local_84);
      if (local_38 == (undefined *)0x0) {
        local_80 = 0x4ff2;
        local_7c = 0x1cb;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_84);
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      puVar6 = puVar9;
      if (iVar2 == 0) {
        iVar2 = 0;
        local_84 = (undefined *)0x0;
      }
      else {
        local_84 = *(undefined **)(puVar9 + 0xc);
        if (local_84 == (undefined *)0x0) {
          iVar2 = 0;
        }
        else {
          puVar6 = *(undefined **)(puVar9 + 8);
          FUN_00027a8c/*=Py_INCREF*/(local_84);
          FUN_00027a8c/*=Py_INCREF*/(puVar6);
          iVar2 = 1;
          FUN_00026bb0/*=Py_DECREF*/(puVar9);
        }
      }
      iVar11 = iVar2 + 2;
      uVar12 = *(undefined4 *)(puVar6 + 4);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyFunction_Type);
      puVar9 = puVar6;
      if (iVar5 == 0) {
        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyCFunction_Type);
        if (((iVar5 != 0) || (iVar5 = PyType_IsSubtype(uVar12,&PyCFunction_Type), iVar5 != 0)) &&
           ((*(uint *)(*(int *)(puVar6 + 8) + 8) & 0xffffff8d) == 0x80)) {
          local_34 = local_84;
          local_30[0] = local_3c;
          local_30[1] = local_38;
          iVar2 = FUN_000260b8(puVar6,local_30 + -iVar2,iVar11);
          if (iVar2 != 0) goto LAB_0003e43c;
          local_80 = 0x500e;
          local_7c = 0x1cb;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar4 = (undefined *)PyTuple_New(iVar11);
        puVar3 = local_38;
        puVar8 = local_3c;
        if (puVar4 == (undefined *)0x0) {
          local_80 = 0x5016;
          local_7c = 0x1cb;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        if (local_84 != (undefined *)0x0) {
          *(undefined **)(puVar4 + 0xc) = local_84;
        }
        local_3c = (undefined *)0x0;
        *(undefined **)(puVar4 + iVar2 * 4 + 0xc) = puVar8;
        local_38 = (undefined *)0x0;
        *(undefined **)(puVar4 + iVar2 * 4 + 0x10) = puVar3;
        iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar6,puVar4);
        if (iVar2 == 0) {
          local_80 = 0x5021;
          local_7c = 0x1cb;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
      }
      else {
        local_34 = local_84;
        local_30[0] = local_3c;
        local_30[1] = local_38;
        iVar2 = FUN_0002e684(puVar6,local_30 + -iVar2,iVar11);
        if (iVar2 == 0) {
          local_80 = 0x5004;
          local_7c = 0x1cb;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
LAB_0003e43c:
        FUN_00027104/*=Py_XDECREF*/(local_84);
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
        FUN_00026bb0/*=Py_DECREF*/(local_38);
        local_38 = (undefined *)0x0;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar6);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x502f;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015d6ac/*=print_msg*/);
      if (puVar4 == (undefined *)0x0) {
        local_80 = 0x5031;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)FUN_0002a030(local_64,DAT_0015d0b4,2,0);
      puVar6 = DAT_0015e164/*=APAX_CH%d_CHART*/;
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x5034;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      if (DAT_0015e164/*=APAX_CH%d_CHART*/ == &_Py_NoneStruct) {
LAB_0003e6cc:
        local_38 = (undefined *)PyNumber_Remainder(puVar6,puVar9);
      }
      else {
        iVar5 = *(int *)(puVar9 + 4);
        iVar2 = FUN_00029378(*(undefined4 *)(iVar5 + 0x54),0x10000000);
        if ((iVar2 != 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(iVar5,&PyUnicode_Type), iVar2 == 0))
        goto LAB_0003e6cc;
        local_38 = (undefined *)PyUnicode_Format(puVar6,puVar9);
      }
      if (local_38 == (undefined *)0x0) {
        local_80 = 0x5036;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      puVar9 = (undefined *)PyList_New(0);
      if (puVar9 == (undefined *)0x0) {
        local_80 = 0x5039;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_3c = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x503b;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      local_84 = (undefined *)FUN_0002e468(local_3c,local_64);
      if (local_84 == (undefined *)0x0) {
        local_80 = 0x503d;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)PyNumber_Negative(local_54);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x5040;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      puVar6 = (undefined *)FUN_0002a7b4(local_84,0,0,&local_3c,0,0,0,0);
      if (puVar6 == (undefined *)0x0) {
        local_80 = 0x5042;
        local_7c = 0x1cc;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_84);
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      uVar12 = *(undefined4 *)(puVar6 + 4);
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyList_Type);
      if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyTuple_Type), iVar2 == 0)) {
        local_3c = (undefined *)PyObject_GetIter(puVar6);
        if (local_3c == (undefined *)0x0) {
          local_80 = 0x504a;
          local_7c = 0x1cc;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        pcVar13 = *(code **)(*(int *)(local_3c + 4) + 0x70);
        if (pcVar13 == (code *)0x0) {
          local_84 = (undefined *)0x0;
          local_80 = 0x504c;
          local_7c = 0x1cc;
          local_70 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        iVar2 = -1;
      }
      else {
        pcVar13 = (code *)0x0;
        iVar2 = 0;
        local_3c = puVar6;
        FUN_00027a8c/*=Py_INCREF*/(puVar6);
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar6);
      goto LAB_0003e62c;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(local_78);
  iVar5 = FUN_00027f04(local_84,puVar6);
  local_78 = (code *)puVar6;
  if (iVar5 != 0) goto code_r0x0003e12c;
  goto LAB_0003e0cc;
LAB_0003e62c:
  puVar6 = local_3c;
  if (pcVar13 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(puVar6 + 8) <= iVar2) goto LAB_0003e75c;
      puVar6 = *(undefined **)(puVar6 + iVar2 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar6 + 8) <= iVar2) goto LAB_0003e75c;
      puVar6 = *(undefined **)(*(int *)(puVar6 + 0xc) + iVar2 * 4);
    }
    iVar2 = iVar2 + 1;
    FUN_00027a8c/*=Py_INCREF*/(puVar6);
  }
  else {
    puVar6 = (undefined *)(*pcVar13)(local_3c);
    if (puVar6 == (undefined *)0x0) {
      iVar2 = PyErr_Occurred();
      if (iVar2 != 0) {
        iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
        if (iVar2 != 0) {
          PyErr_Clear();
          goto LAB_0003e75c;
        }
        local_80 = 0x5068;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
LAB_0003e75c:
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = (undefined *)0x0;
      local_3c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar9);
      if (local_3c == (undefined *)0x0) {
        local_80 = 0x5073;
        local_7c = 0x1cc;
        puVar6 = (undefined *)0x0;
        local_5c = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar14 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_6c = puVar7;
        goto LAB_0003ae50;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
      puVar8 = puVar4;
      if (iVar2 == 0) {
        puVar9 = (undefined *)0x0;
        iVar2 = 0;
      }
      else {
        puVar9 = *(undefined **)(puVar4 + 0xc);
        if (puVar9 == (undefined *)0x0) {
          iVar2 = 0;
        }
        else {
          puVar8 = *(undefined **)(puVar4 + 8);
          iVar2 = 1;
          FUN_00027a8c/*=Py_INCREF*/(puVar9);
          FUN_00027a8c/*=Py_INCREF*/(puVar8);
          FUN_00026bb0/*=Py_DECREF*/(puVar4);
        }
      }
      uVar12 = *(undefined4 *)(puVar8 + 4);
      iVar11 = iVar2 + 2;
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyFunction_Type);
      puVar4 = puVar8;
      if (iVar5 == 0) {
        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar12,&PyCFunction_Type);
        if (((iVar5 != 0) || (iVar5 = PyType_IsSubtype(uVar12,&PyCFunction_Type), iVar5 != 0)) &&
           ((*(uint *)(*(int *)(puVar8 + 8) + 8) & 0xffffff8d) == 0x80)) {
          local_30[0] = local_38;
          local_30[1] = local_3c;
          local_34 = puVar9;
          iVar2 = FUN_000260b8(puVar8,local_30 + -iVar2,iVar11);
          if (iVar2 != 0) goto LAB_0003e95c;
          local_80 = 0x508f;
          local_7c = 0x1cc;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        puVar6 = (undefined *)PyTuple_New(iVar11);
        if (puVar6 == (undefined *)0x0) {
          local_80 = 0x5097;
          local_7c = 0x1cc;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        if (puVar9 != (undefined *)0x0) {
          *(undefined **)(puVar6 + 0xc) = puVar9;
        }
        *(undefined **)(puVar6 + iVar2 * 4 + 0xc) = local_38;
        local_38 = (undefined *)0x0;
        *(undefined **)(puVar6 + iVar2 * 4 + 0x10) = local_3c;
        local_3c = (undefined *)0x0;
        iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar8,puVar6);
        if (iVar2 == 0) {
          local_80 = 0x50a2;
          local_7c = 0x1cc;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar6);
      }
      else {
        local_30[0] = local_38;
        local_30[1] = local_3c;
        local_34 = puVar9;
        iVar2 = FUN_0002e684(puVar8,local_30 + -iVar2,iVar11);
        if (iVar2 == 0) {
          local_80 = 0x5085;
          local_7c = 0x1cc;
          puVar6 = (undefined *)0x0;
          local_5c = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar14 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_6c = puVar7;
          goto LAB_0003ae50;
        }
LAB_0003e95c:
        FUN_00027104/*=Py_XDECREF*/(puVar9);
        FUN_00026bb0/*=Py_DECREF*/(local_38);
        local_38 = (undefined *)0x0;
        FUN_00026bb0/*=Py_DECREF*/(local_3c);
        local_3c = (undefined *)0x0;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
LAB_0003d844:
      puVar9 = &_Py_NoneStruct;
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      local_5c = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      puVar14 = local_5c;
      local_6c = puVar7;
      goto LAB_0003cc78;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(local_78);
  iVar5 = FUN_00027f04(puVar9,puVar6);
  local_78 = (code *)puVar6;
  if (iVar5 != 0) goto code_r0x0003e69c;
  goto LAB_0003e62c;
code_r0x0003e69c:
  puVar6 = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  local_70 = (undefined *)0x0;
  local_80 = 0x5070;
  local_7c = 0x1cc;
  puVar3 = (undefined *)0x0;
  local_5c = (undefined *)0x0;
  puVar14 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  local_6c = puVar7;
  goto LAB_0003ae50;
code_r0x0003e12c:
  puVar6 = (undefined *)0x0;
  local_70 = (undefined *)0x0;
  puVar3 = (undefined *)0x0;
  local_80 = 0x4fef;
  local_7c = 0x1cb;
  local_5c = (undefined *)0x0;
  puVar14 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  puVar4 = (undefined *)0x0;
  local_6c = puVar7;
  goto LAB_0003ae50;
LAB_00041a8c:
  local_84 = local_3c;
  local_78 = (code *)local_3c;
  local_70 = local_3c;
  local_80 = 0x4f9b;
  local_7c = 0x1ca;
  puVar6 = (undefined *)0x0;
  local_5c = (undefined *)0x0;
  puVar3 = (undefined *)0x0;
  puVar14 = (undefined *)0x0;
  puVar9 = puVar4;
  puVar4 = (undefined *)0x0;
  local_6c = puVar7;
  goto LAB_0003ae50;
LAB_0003f46c:
  local_80 = 0x4b9a;
  local_7c = 0x1ad;
  local_84 = (undefined *)0x0;
  puVar3 = (undefined *)0x0;
  local_78 = (code *)0x0;
  local_70 = (undefined *)0x0;
  local_74 = (undefined *)0x0;
  local_68 = (undefined *)0x0;
  puVar10 = (undefined *)0x0;
  local_5c = (undefined *)0x0;
  puVar14 = (undefined *)0x0;
  local_6c = puVar7;
  goto LAB_0003ae50;
LAB_0003eea0:
  local_80 = 0x4ac6;
  local_7c = 0x1ab;
  puVar6 = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  puVar3 = (undefined *)0x0;
  local_78 = (code *)0x0;
  local_70 = (undefined *)0x0;
  local_74 = (undefined *)0x0;
  local_68 = (undefined *)0x0;
  local_6c = (undefined *)0x0;
  local_60 = (undefined *)0x0;
  puVar10 = (undefined *)0x0;
  local_5c = (undefined *)0x0;
  puVar14 = (undefined *)0x0;
  goto LAB_0003ae50;
}

