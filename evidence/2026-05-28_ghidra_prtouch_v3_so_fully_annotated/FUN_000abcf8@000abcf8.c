/* FUN_000abcf8 @ 000abcf8 */

undefined * FUN_000abcf8(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  undefined *puVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int iVar13;
  int local_8c;
  int local_88;
  int local_84;
  undefined *local_80;
  int local_7c;
  int local_78;
  code *local_70;
  code *local_6c;
  code *local_68;
  code *local_64;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34 [4];
  
  iVar13 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_80 = (undefined *)FUN_000282f4(DAT_0015cc5c,DAT_0015d10c,0);
  if (local_80 == (undefined *)0x0) {
    uVar11 = 0x2d41;
    local_80 = &_Py_NoneStruct;
    uVar12 = 0xcf;
    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
    iVar4 = 0;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_84 = 0;
    local_7c = 0;
    local_8c = 0;
    local_88 = 0;
    goto LAB_000abd90;
  }
  *(undefined4 *)(local_80 + 8) = param_1;
  FUN_00027a8c/*=Py_INCREF*/(param_1);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (iVar2 == 0) {
    uVar11 = 0x2d50;
    uVar12 = 0xd0;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    local_7c = 0;
    goto LAB_000abd90;
  }
  iVar3 = PyDict_New();
  if (iVar3 == 0) {
    uVar11 = 0x2d52;
    uVar12 = 0xd0;
    iVar4 = 0;
    iVar5 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    local_7c = 0;
    goto LAB_000abd90;
  }
  iVar4 = PyDict_SetItem(iVar3,DAT_0015d13c/*=default*/,DAT_0015dbe8);
  if (iVar4 < 0) {
    local_88 = 0;
    uVar11 = 0x2d54;
    local_84 = 0;
    uVar12 = 0xd0;
    local_8c = 0;
    iVar5 = 0;
    local_7c = 0;
    iVar8 = 0;
    iVar4 = 0;
    goto LAB_000abd90;
  }
  local_7c = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar2,DAT_0015cd48,iVar3);
  if (local_7c == 0) {
    uVar11 = 0x2d55;
    uVar12 = 0xd0;
    iVar4 = 0;
    iVar5 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015dcfc/*=mcu*/);
  if (iVar3 == 0) {
    uVar11 = 0x2d63;
    uVar12 = 0xd1;
    iVar4 = 0;
    iVar5 = 0;
    iVar2 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015ea70/*=register_response*/);
  if (iVar2 == 0) {
    uVar11 = 0x2d65;
    uVar12 = 0xd1;
    iVar4 = 0;
    iVar5 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015d35c/*=_handle_resault*/);
  if (iVar3 == 0) {
    uVar11 = 0x2d68;
    uVar12 = 0xd1;
    iVar4 = 0;
    iVar5 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e048/*=oid*/);
  if (iVar5 == 0) {
    uVar11 = 0x2d6a;
    uVar12 = 0xd1;
    iVar4 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
  iVar13 = 0;
  if (iVar4 != 0) {
    iVar13 = *(int *)(iVar2 + 0xc);
    if (iVar13 == 0) {
      iVar4 = 0;
    }
    else {
      iVar8 = *(int *)(iVar2 + 8);
      iVar4 = 1;
      FUN_00027a8c/*=Py_INCREF*/(iVar13);
      FUN_00027a8c/*=Py_INCREF*/(iVar8);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = iVar8;
    }
  }
  iVar9 = iVar4 + 3;
  uVar11 = *(undefined4 *)(iVar2 + 4);
  iVar8 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyFunction_Type);
  if (iVar8 == 0) {
    iVar8 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyCFunction_Type);
    if (((iVar8 != 0) || (iVar8 = PyType_IsSubtype(uVar11,&PyCFunction_Type), iVar8 != 0)) &&
       ((*(uint *)(*(int *)(iVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_34[1] = DAT_0015ea74/*=resault_prtouch_pres*/;
      local_38 = iVar13;
      local_34[0] = iVar3;
      local_34[2] = iVar5;
      iVar4 = FUN_000260b8(iVar2,local_34 + -iVar4,iVar9);
      if (iVar4 == 0) {
        uVar11 = 0x2d85;
        uVar12 = 0xd1;
        iVar4 = 0;
        iVar8 = 0;
        local_8c = 0;
        local_88 = 0;
        local_84 = 0;
        goto LAB_000abd90;
      }
      goto LAB_000ac0c4;
    }
    local_44 = PyTuple_New(iVar9);
    if (local_44 == 0) {
      uVar11 = 0x2d8d;
      uVar12 = 0xd1;
      iVar4 = 0;
      iVar8 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
      goto LAB_000abd90;
    }
    if (iVar13 != 0) {
      *(int *)(local_44 + 0xc) = iVar13;
    }
    *(int *)(local_44 + iVar4 * 4 + 0xc) = iVar3;
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015ea74/*=resault_prtouch_pres*/);
    iVar13 = local_44 + iVar4 * 4;
    *(int *)(iVar13 + 0x10) = DAT_0015ea74/*=resault_prtouch_pres*/;
    *(int *)(iVar13 + 0x14) = iVar5;
    iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar2,local_44,0);
    if (iVar4 == 0) {
      uVar11 = 0x2d9b;
      uVar12 = 0xd1;
      iVar4 = 0;
      iVar5 = 0;
      iVar3 = 0;
      iVar8 = 0;
      iVar13 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
      goto LAB_000abd90;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_44);
    local_44 = 0;
  }
  else {
    local_34[1] = DAT_0015ea74/*=resault_prtouch_pres*/;
    local_38 = iVar13;
    local_34[0] = iVar3;
    local_34[2] = iVar5;
    iVar4 = FUN_0002e684(iVar2,local_34 + -iVar4,iVar9);
    if (iVar4 == 0) {
      uVar11 = 0x2d7b;
      uVar12 = 0xd1;
      iVar4 = 0;
      iVar8 = 0;
      local_84 = 0;
      local_8c = 0;
      local_88 = 0;
      goto LAB_000abd90;
    }
LAB_000ac0c4:
    FUN_00027104/*=Py_XDECREF*/(iVar13);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
    FUN_00026bb0/*=Py_DECREF*/(iVar5);
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(iVar4);
  iVar8 = PyList_New(0);
  if (iVar8 == 0) {
    uVar11 = 0x2da9;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar2 = PyList_New(0);
  if (iVar2 == 0) {
    uVar11 = 0x2dab;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  local_44 = PyList_New(0);
  if (local_44 == 0) {
    uVar11 = 0x2dad;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar5 = PyList_New(0);
  if (iVar5 == 0) {
    uVar11 = 0x2daf;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar3 = PyList_New(4);
  if (iVar3 == 0) {
    uVar11 = 0x2db1;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  piVar7 = *(int **)(iVar3 + 0xc);
  *piVar7 = iVar8;
  piVar7[3] = iVar5;
  piVar7[1] = iVar2;
  piVar7[2] = local_44;
  local_44 = 0;
  iVar5 = PyList_New(0);
  if (iVar5 == 0) {
    uVar11 = 0x2dbf;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar2 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  local_44 = PyList_New(0);
  if (local_44 == 0) {
    uVar11 = 0x2dc1;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar2 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar2 = PyList_New(0);
  if (iVar2 == 0) {
    uVar11 = 0x2dc3;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar8 = PyList_New(0);
  if (iVar8 == 0) {
    uVar11 = 0x2dc5;
    uVar12 = 0xd2;
    iVar4 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar13 = PyList_New(4);
  if (iVar13 == 0) {
    uVar11 = 0x2dc7;
    local_88 = 0;
    iVar4 = 0;
    local_84 = 0;
    uVar12 = 0xd2;
    local_8c = 0;
    goto LAB_000abd90;
  }
  piVar7 = *(int **)(iVar13 + 0xc);
  *piVar7 = iVar5;
  piVar7[1] = local_44;
  piVar7[2] = iVar2;
  piVar7[3] = iVar8;
  local_44 = 0;
  iVar4 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e194/*=pres_time*/,iVar3);
  if (iVar4 < 0) {
    iVar5 = 0;
    uVar11 = 0x2dd5;
    local_88 = 0;
    uVar12 = 0xd2;
    local_84 = 0;
    iVar8 = 0;
    local_8c = 0;
    iVar2 = 0;
    iVar4 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar4 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e198/*=pres_data*/,iVar13);
  if (iVar4 < 0) {
    iVar5 = 0;
    uVar11 = 0x2dd7;
    local_88 = 0;
    uVar12 = 0xd2;
    local_84 = 0;
    iVar8 = 0;
    local_8c = 0;
    iVar3 = 0;
    iVar2 = 0;
    iVar4 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015d30c/*=prtouch*/);
  if (iVar3 == 0) {
    uVar11 = 0x2de1;
    uVar12 = 0xd3;
    iVar4 = 0;
    iVar5 = 0;
    iVar2 = 0;
    iVar8 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015d6ac/*=print_msg*/);
  if (iVar8 == 0) {
    uVar11 = 0x2de3;
    uVar12 = 0xd3;
    iVar4 = 0;
    iVar5 = 0;
    iVar2 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015ea78/*=Pres acq_tkms:{} ded_tkms:{}*/,DAT_0015dc74/*=format*/);
  if (iVar2 == 0) {
    uVar11 = 0x2de6;
    uVar12 = 0xd3;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e150/*=acq_tkms*/);
  if (local_44 == 0) {
    uVar11 = 0x2de8;
    uVar12 = 0xd3;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015ea7c/*=ded_tkms*/);
  if (iVar5 == 0) {
    uVar11 = 0x2dea;
    uVar12 = 0xd3;
    iVar4 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    goto LAB_000abd90;
  }
  local_40 = 0;
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
  if (iVar13 != 0) {
    local_40 = *(int *)(iVar2 + 0xc);
    if (local_40 == 0) {
      iVar13 = 0;
    }
    else {
      iVar4 = *(int *)(iVar2 + 8);
      FUN_00027a8c/*=Py_INCREF*/();
      iVar13 = 1;
      FUN_00027a8c/*=Py_INCREF*/(iVar4);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      iVar2 = iVar4;
    }
  }
  uVar11 = *(undefined4 *)(iVar2 + 4);
  iVar3 = iVar13 + 2;
  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyFunction_Type);
  if (iVar4 == 0) {
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyCFunction_Type);
    if (((iVar4 != 0) || (iVar4 = PyType_IsSubtype(uVar11,&PyCFunction_Type), iVar4 != 0)) &&
       ((*(uint *)(*(int *)(iVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_38 = local_40;
      local_34[0] = local_44;
      local_34[1] = iVar5;
      iVar3 = FUN_000260b8(iVar2,local_34 + -iVar13,iVar3);
      if (iVar3 == 0) {
        uVar11 = 0x2e05;
        uVar12 = 0xd3;
        iVar4 = 0;
        iVar13 = 0;
        local_8c = 0;
        local_88 = 0;
        local_84 = 0;
        goto LAB_000abd90;
      }
      goto LAB_000ac47c;
    }
    local_3c = PyTuple_New(iVar3);
    if (local_3c == 0) {
      uVar11 = 0x2e0d;
      uVar12 = 0xd3;
      iVar4 = 0;
      iVar3 = 0;
      iVar13 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
      goto LAB_000abd90;
    }
    iVar13 = local_3c + iVar13 * 4;
    if (local_40 != 0) {
      *(int *)(local_3c + 0xc) = local_40;
      local_40 = 0;
    }
    *(int *)(iVar13 + 0x10) = iVar5;
    *(int *)(iVar13 + 0xc) = local_44;
    local_44 = 0;
    iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar2,local_3c,0);
    if (iVar3 == 0) {
      uVar11 = 0x2e18;
      uVar12 = 0xd3;
      iVar4 = 0;
      iVar5 = 0;
      iVar13 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
      goto LAB_000abd90;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = 0;
  }
  else {
    local_38 = local_40;
    local_34[0] = local_44;
    local_34[1] = iVar5;
    iVar3 = FUN_0002e684(iVar2,local_34 + -iVar13,iVar3);
    if (iVar3 == 0) {
      uVar11 = 0x2dfb;
      uVar12 = 0xd3;
      iVar4 = 0;
      iVar13 = 0;
      local_84 = 0;
      local_8c = 0;
      local_88 = 0;
      goto LAB_000abd90;
    }
LAB_000ac47c:
    FUN_00027104/*=Py_XDECREF*/(local_40);
    local_40 = 0;
    FUN_00026bb0/*=Py_DECREF*/(local_44);
    local_44 = 0;
    FUN_00026bb0/*=Py_DECREF*/(iVar5);
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar8 + 4),&PyMethod_Type);
  if (iVar13 == 0) {
    iVar13 = 0;
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(iVar8 + 0xc);
    if (iVar2 == 0) {
      iVar13 = 0;
    }
    else {
      iVar4 = *(int *)(iVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar2);
      FUN_00027a8c/*=Py_INCREF*/(iVar4);
      iVar13 = 1;
      FUN_00026bb0/*=Py_DECREF*/(iVar8);
      iVar8 = iVar4;
    }
  }
  uVar11 = *(undefined4 *)(iVar8 + 4);
  iVar5 = iVar13 + 2;
  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyFunction_Type);
  if (iVar4 == 0) {
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyCFunction_Type);
    if (((iVar4 != 0) || (iVar4 = PyType_IsSubtype(uVar11,&PyCFunction_Type), iVar4 != 0)) &&
       ((*(uint *)(*(int *)(iVar8 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_34[0] = DAT_0015ea80/*=READ_PRES*/;
      local_38 = iVar2;
      local_34[1] = iVar3;
      iVar13 = FUN_000260b8(iVar8,local_34 + -iVar13,iVar5);
      if (iVar13 == 0) {
        uVar11 = 0x2e35;
        uVar12 = 0xd3;
        iVar4 = 0;
        iVar5 = 0;
        iVar13 = 0;
        local_8c = 0;
        local_88 = 0;
        local_84 = 0;
        goto LAB_000abd90;
      }
      goto LAB_000ac6c8;
    }
    local_3c = PyTuple_New(iVar5);
    if (local_3c == 0) {
      uVar11 = 0x2e3c;
      uVar12 = 0xd3;
      iVar4 = 0;
      iVar5 = 0;
      iVar13 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
      goto LAB_000abd90;
    }
    if (iVar2 != 0) {
      *(int *)(local_3c + 0xc) = iVar2;
    }
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015ea80/*=READ_PRES*/);
    iVar13 = local_3c + iVar13 * 4;
    *(int *)(iVar13 + 0xc) = DAT_0015ea80/*=READ_PRES*/;
    *(int *)(iVar13 + 0x10) = iVar3;
    iVar13 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar8,local_3c,0);
    if (iVar13 == 0) {
      uVar11 = 0x2e47;
      uVar12 = 0xd3;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      iVar3 = 0;
      iVar13 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
      goto LAB_000abd90;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_3c);
    local_3c = 0;
  }
  else {
    local_34[0] = DAT_0015ea80/*=READ_PRES*/;
    local_38 = iVar2;
    local_34[1] = iVar3;
    iVar13 = FUN_0002e684(iVar8,local_34 + -iVar13,iVar5);
    if (iVar13 == 0) {
      uVar11 = 0x2e2c;
      uVar12 = 0xd3;
      iVar4 = 0;
      iVar5 = 0;
      iVar13 = 0;
      local_84 = 0;
      local_8c = 0;
      local_88 = 0;
      goto LAB_000abd90;
    }
LAB_000ac6c8:
    FUN_00027104/*=Py_XDECREF*/(iVar2);
    FUN_00026bb0/*=Py_DECREF*/(iVar3);
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e200/*=cmd_start*/);
  if (iVar8 == 0) {
    uVar11 = 0x2e55;
    uVar12 = 0xd4;
    iVar4 = 0;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar13 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
  }
  else {
    local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar8,DAT_0015e014/*=send*/);
    if (local_3c == 0) {
      uVar11 = 0x2e57;
      uVar12 = 0xd4;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      iVar3 = 0;
      iVar13 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar8);
      iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e048/*=oid*/);
      if (iVar8 == 0) {
        uVar11 = 0x2e5a;
        uVar12 = 0xd4;
        iVar4 = 0;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar13 = 0;
        local_8c = 0;
        local_88 = 0;
        local_84 = 0;
      }
      else {
        iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e184/*=cfg_regs*/);
        if (iVar3 == 0) {
          uVar11 = 0x2e5c;
          uVar12 = 0xd4;
          iVar4 = 0;
          iVar5 = 0;
          iVar2 = 0;
          iVar13 = 0;
          local_8c = 0;
          local_88 = 0;
          local_84 = 0;
        }
        else {
          iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015dcfc/*=mcu*/);
          if (iVar5 == 0) {
            uVar11 = 0x2e5e;
            uVar12 = 0xd4;
            iVar4 = 0;
            iVar2 = 0;
            iVar13 = 0;
            local_8c = 0;
            local_88 = 0;
            local_84 = 0;
          }
          else {
            local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015ea84/*=seconds_to_clock*/);
            if (local_44 == 0) {
              uVar11 = 0x2e60;
              uVar12 = 0xd4;
              iVar4 = 0;
              iVar2 = 0;
              iVar13 = 0;
              local_8c = 0;
              local_88 = 0;
              local_84 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar5);
              iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e150/*=acq_tkms*/);
              if (iVar5 == 0) {
                uVar11 = 0x2e63;
                uVar12 = 0xd4;
                iVar4 = 0;
                iVar2 = 0;
                iVar13 = 0;
                local_8c = 0;
                local_88 = 0;
                local_84 = 0;
              }
              else {
                local_40 = FUN_000abbb0(0,iVar5,DAT_0015db80);
                if (local_40 == 0) {
                  uVar11 = 0x2e65;
                  uVar12 = 0xd4;
                  iVar4 = 0;
                  iVar2 = 0;
                  iVar13 = 0;
                  local_8c = 0;
                  local_88 = 0;
                  local_84 = 0;
                  local_40 = 0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                  iVar13 = local_44;
                  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_44 + 4),&PyMethod_Type);
                  if ((iVar4 == 0) || (iVar4 = *(int *)(iVar13 + 0xc), iVar4 == 0)) {
                    iVar4 = 0;
                    iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar13,local_40);
                  }
                  else {
                    iVar5 = *(int *)(iVar13 + 8);
                    FUN_00027a8c/*=Py_INCREF*/(iVar4);
                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                    iVar13 = local_44;
                    local_44 = iVar5;
                    FUN_00026bb0/*=Py_DECREF*/(iVar13);
                    iVar2 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_44,iVar4,local_40);
                  }
                  FUN_00027104/*=Py_XDECREF*/(iVar4);
                  FUN_00026bb0/*=Py_DECREF*/(local_40);
                  local_40 = 0;
                  if (iVar2 == 0) {
                    uVar11 = 0x2e75;
                    uVar12 = 0xd4;
                    iVar4 = 0;
                    iVar5 = 0;
                    iVar13 = 0;
                    local_8c = 0;
                    local_88 = 0;
                    local_84 = 0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(local_44);
                    local_44 = 0;
                    iVar13 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015ea7c/*=ded_tkms*/);
                    local_44 = iVar13;
                    if (iVar13 == 0) {
                      uVar11 = 0x2e78;
                      uVar12 = 0xd4;
                      iVar4 = 0;
                      iVar5 = 0;
                      iVar13 = 0;
                      local_8c = 0;
                      local_88 = 0;
                      local_84 = 0;
                    }
                    else {
                      iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar13 + 4),&PyLong_Type);
                      if (iVar4 == 0) {
                        local_40 = PyNumber_Long(iVar13);
                      }
                      else {
                        FUN_00027a8c/*=Py_INCREF*/();
                        local_40 = local_44;
                      }
                      if (local_40 == 0) {
                        uVar11 = 0x2e7a;
                        uVar12 = 0xd4;
                        iVar4 = 0;
                        iVar5 = 0;
                        iVar13 = 0;
                        local_8c = 0;
                        local_88 = 0;
                        local_84 = 0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(local_44);
                        local_44 = 0;
                        local_44 = PyList_New(10);
                        if (local_44 == 0) {
                          uVar11 = 0x2e7d;
                          uVar12 = 0xd4;
                          iVar4 = 0;
                          iVar5 = 0;
                          iVar13 = 0;
                          local_8c = 0;
                          local_88 = 0;
                          local_84 = 0;
                          local_44 = 0;
                        }
                        else {
                          **(int **)(local_44 + 0xc) = iVar8;
                          iVar13 = *(int *)(local_44 + 0xc);
                          *(int *)(iVar13 + 8) = iVar2;
                          *(int *)(iVar13 + 4) = iVar3;
                          iVar13 = DAT_0015cc98;
                          FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                          *(int *)(*(int *)(local_44 + 0xc) + 0xc) = iVar13;
                          FUN_00027a8c/*=Py_INCREF*/();
                          *(int *)(*(int *)(local_44 + 0xc) + 0x10) = iVar13;
                          FUN_00027a8c/*=Py_INCREF*/();
                          uVar11 = DAT_0015dbe8;
                          *(int *)(*(int *)(local_44 + 0xc) + 0x14) = iVar13;
                          FUN_00027a8c/*=Py_INCREF*/(uVar11);
                          *(undefined4 *)(*(int *)(local_44 + 0xc) + 0x18) = uVar11;
                          FUN_00027a8c/*=Py_INCREF*/();
                          *(undefined4 *)(*(int *)(local_44 + 0xc) + 0x1c) = uVar11;
                          FUN_00027a8c/*=Py_INCREF*/(iVar13);
                          iVar4 = local_3c;
                          iVar5 = *(int *)(local_44 + 0xc);
                          *(int *)(iVar5 + 0x20) = iVar13;
                          *(int *)(iVar5 + 0x24) = local_40;
                          local_40 = 0;
                          iVar13 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
                          if ((iVar13 != 0) && (local_40 = *(int *)(iVar4 + 0xc), local_40 != 0)) {
                            iVar4 = *(int *)(iVar4 + 8);
                            FUN_00027a8c/*=Py_INCREF*/();
                            FUN_00027a8c/*=Py_INCREF*/(iVar4);
                            iVar13 = local_3c;
                            local_3c = iVar4;
                            FUN_00026bb0/*=Py_DECREF*/(iVar13);
                          }
                          if (local_40 == 0) {
                            iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_3c,local_44);
                          }
                          else {
                            iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                          }
                          FUN_00027104/*=Py_XDECREF*/(local_40);
                          local_40 = 0;
                          FUN_00026bb0/*=Py_DECREF*/(local_44);
                          local_44 = 0;
                          if (iVar13 == 0) {
                            uVar11 = 0x2eaa;
                            uVar12 = 0xd4;
                            iVar4 = 0;
                            iVar5 = 0;
                            iVar2 = 0;
                            iVar3 = 0;
                            iVar8 = 0;
                            iVar13 = 0;
                            local_8c = 0;
                            local_88 = 0;
                            local_84 = 0;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(local_3c);
                            local_3c = 0;
                            FUN_00026bb0/*=Py_DECREF*/(iVar13);
                            while (iVar13 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e194/*=pres_time*/)
                                  , iVar13 != 0) {
                              local_3c = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar13,0);
                              if (local_3c == 0) {
                                uVar11 = 0x2eb9;
                                uVar12 = 0xd5;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar8 = 0;
                                local_8c = 0;
                                local_88 = 0;
                                local_84 = 0;
                                goto LAB_000abd90;
                              }
                              iVar5 = 0;
                              FUN_00026bb0/*=Py_DECREF*/(iVar13);
                              iVar13 = PyObject_Size(local_3c);
                              if (iVar13 == -1) {
                                local_88 = 0;
                                uVar11 = 0x2ebc;
                                local_84 = 0;
                                uVar12 = 0xd5;
                                local_8c = 0;
                                iVar13 = 0;
                                iVar8 = 0;
                                iVar3 = 0;
                                iVar2 = 0;
                                iVar4 = 0;
                                goto LAB_000abd90;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_3c);
                              local_3c = 0;
                              local_3c = PyLong_FromSsize_t(iVar13);
                              if (local_3c == 0) {
                                uVar11 = 0x2ebe;
                                uVar12 = 0xd5;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar8 = 0;
                                iVar13 = 0;
                                local_8c = 0;
                                local_88 = 0;
                                local_84 = 0;
                                goto LAB_000abd90;
                              }
                              iVar13 = PyObject_RichCompare(local_3c,local_7c,0);
                              if (iVar13 == 0) {
                                uVar11 = 0x2ec0;
                                uVar12 = 0xd5;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar8 = 0;
                                local_8c = 0;
                                local_88 = 0;
                                local_84 = 0;
                                goto LAB_000abd90;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_3c);
                              local_3c = 0;
                              iVar4 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar13);
                              if (iVar4 < 0) {
                                local_88 = 0;
                                uVar11 = 0x2ec2;
                                local_84 = 0;
                                uVar12 = 0xd5;
                                local_8c = 0;
                                iVar8 = 0;
                                iVar3 = 0;
                                iVar2 = 0;
                                iVar4 = 0;
                                goto LAB_000abd90;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(iVar13);
                              if (iVar4 == 0) {
                                local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e044/*=cmd_stop*/);
                                if (local_44 == 0) {
                                  uVar11 = 0x2eeb;
                                  uVar12 = 0xd7;
                                  iVar4 = 0;
                                  iVar5 = 0;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar8 = 0;
                                  iVar13 = 0;
                                  local_8c = 0;
                                  local_88 = 0;
                                  local_84 = 0;
                                  goto LAB_000abd90;
                                }
                                local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_44,DAT_0015e014/*=send*/);
                                if (local_3c == 0) {
                                  uVar11 = 0x2eed;
                                  uVar12 = 0xd7;
                                  iVar4 = 0;
                                  iVar5 = 0;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar8 = 0;
                                  iVar13 = 0;
                                  local_8c = 0;
                                  local_88 = 0;
                                  local_84 = 0;
                                  goto LAB_000abd90;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_44);
                                local_44 = iVar4;
                                local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e048/*=oid*/);
                                if (local_44 == 0) {
                                  iVar13 = 0;
                                  uVar11 = 0x2ef0;
                                  local_88 = 0;
                                  iVar5 = 0;
                                  local_84 = 0;
                                  iVar8 = 0;
                                  local_8c = 0;
                                  iVar3 = 0;
                                  iVar2 = 0;
                                  uVar12 = 0xd7;
                                  iVar4 = 0;
                                  goto LAB_000abd90;
                                }
                                local_40 = PyList_New(2);
                                if (local_40 == 0) {
                                  uVar11 = 0x2ef2;
                                  uVar12 = 0xd7;
                                  iVar4 = 0;
                                  iVar5 = 0;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar8 = 0;
                                  iVar13 = 0;
                                  local_8c = 0;
                                  local_88 = 0;
                                  local_84 = 0;
                                  local_40 = 0;
                                  goto LAB_000abd90;
                                }
                                **(int **)(local_40 + 0xc) = local_44;
                                uVar11 = DAT_0015ccc4;
                                FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
                                iVar13 = local_3c;
                                *(undefined4 *)(*(int *)(local_40 + 0xc) + 4) = uVar11;
                                local_44 = 0;
                                iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_3c + 4),&PyMethod_Type);
                                if ((iVar4 != 0) &&
                                   (local_44 = *(int *)(iVar13 + 0xc), local_44 != 0)) {
                                  iVar4 = *(int *)(iVar13 + 8);
                                  FUN_00027a8c/*=Py_INCREF*/();
                                  FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                  iVar13 = local_3c;
                                  local_3c = iVar4;
                                  FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                }
                                if (local_44 == 0) {
                                  iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_3c,local_40);
                                }
                                else {
                                  iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                                }
                                FUN_00027104/*=Py_XDECREF*/(local_44);
                                local_44 = 0;
                                FUN_00026bb0/*=Py_DECREF*/(local_40);
                                local_40 = 0;
                                if (iVar13 == 0) {
                                  uVar11 = 0x2f07;
                                  uVar12 = 0xd7;
                                  iVar4 = 0;
                                  iVar5 = 0;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar8 = 0;
                                  iVar13 = 0;
                                  local_8c = 0;
                                  local_88 = 0;
                                  local_84 = 0;
                                  goto LAB_000abd90;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                local_3c = 0;
                                FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                iVar4 = FUN_0002d54c(&DAT_00155f70,DAT_0015ea88/*=PrtouchPres.cmd_READ_PRES.<locals>.<lambda>*/,local_80,
                                                     DAT_0015dc60/*=extras.prtouch_v3_wrapper*/,DAT_0015da8c,0);
                                if (iVar4 == 0) {
                                  uVar11 = 0x2f13;
                                  uVar12 = 0xd8;
                                  iVar5 = 0;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar8 = 0;
                                  iVar13 = 0;
                                  local_8c = 0;
                                  local_88 = 0;
                                  local_84 = 0;
                                  goto LAB_000abd90;
                                }
                                iVar13 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e1b8/*=sen_cout*/);
                                if (iVar13 == 0) {
                                  uVar11 = 0x2f1f;
                                  uVar12 = 0xd9;
                                  iVar5 = 0;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar8 = 0;
                                  local_8c = 0;
                                  local_88 = 0;
                                  local_84 = 0;
                                  goto LAB_000abd90;
                                }
                                local_3c = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar13);
                                if (local_3c == 0) {
                                  uVar11 = 0x2f21;
                                  uVar12 = 0xd9;
                                  iVar5 = 0;
                                  iVar2 = 0;
                                  iVar3 = 0;
                                  iVar8 = 0;
                                  local_8c = 0;
                                  local_88 = 0;
                                  local_84 = 0;
                                  goto LAB_000abd90;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                iVar13 = local_3c;
                                uVar11 = *(undefined4 *)(local_3c + 4);
                                iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
                                if ((iVar5 == 0) &&
                                   (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar5 == 0)) {
                                  iVar13 = PyObject_GetIter(iVar13);
                                  if (iVar13 == 0) {
                                    uVar11 = 0x2f28;
                                    uVar12 = 0xd9;
                                    iVar5 = 0;
                                    iVar2 = 0;
                                    iVar3 = 0;
                                    iVar8 = 0;
                                    local_8c = 0;
                                    local_88 = 0;
                                    local_84 = 0;
                                    goto LAB_000abd90;
                                  }
                                  local_68 = *(code **)(*(int *)(iVar13 + 4) + 0x70);
                                  if (local_68 == (code *)0x0) {
                                    uVar11 = 0x2f2a;
                                    uVar12 = 0xd9;
                                    iVar5 = 0;
                                    iVar2 = 0;
                                    iVar3 = 0;
                                    iVar8 = 0;
                                    local_8c = 0;
                                    local_88 = 0;
                                    local_84 = 0;
                                    goto LAB_000abd90;
                                  }
                                  local_70 = (code *)0xffffffff;
                                }
                                else {
                                  FUN_00027a8c/*=Py_INCREF*/(iVar13);
                                  local_70 = (code *)0x0;
                                  local_68 = (code *)0x0;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_3c);
                                local_3c = 0;
                                local_88 = 0;
                                local_84 = 0;
                                iVar9 = 0;
                                goto LAB_000acf00;
                              }
                              local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015d30c/*=prtouch*/);
                              if (local_3c == 0) {
                                uVar11 = 0x2ecd;
                                uVar12 = 0xd6;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar8 = 0;
                                iVar13 = 0;
                                local_84 = 0;
                                local_8c = 0;
                                local_88 = 0;
                                goto LAB_000abd90;
                              }
                              local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d694/*=delay_s*/);
                              if (local_44 == 0) {
                                uVar11 = 0x2ecf;
                                uVar12 = 0xd6;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar8 = 0;
                                iVar13 = 0;
                                local_84 = 0;
                                local_8c = 0;
                                local_88 = 0;
                                goto LAB_000abd90;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_3c);
                              iVar13 = local_44;
                              local_3c = 0;
                              iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_44 + 4),&PyMethod_Type);
                              if ((iVar4 != 0) && (local_3c = *(int *)(iVar13 + 0xc), local_3c != 0)
                                 ) {
                                iVar4 = *(int *)(iVar13 + 8);
                                FUN_00027a8c/*=Py_INCREF*/();
                                FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                iVar13 = local_44;
                                local_44 = iVar4;
                                FUN_00026bb0/*=Py_DECREF*/(iVar13);
                              }
                              if (local_3c == 0) {
                                iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_44,DAT_0015db6c);
                              }
                              else {
                                iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                              }
                              FUN_00027104/*=Py_XDECREF*/(local_3c);
                              local_3c = 0;
                              if (iVar13 == 0) {
                                uVar11 = 0x2ede;
                                uVar12 = 0xd6;
                                iVar4 = 0;
                                iVar5 = 0;
                                iVar2 = 0;
                                iVar3 = 0;
                                iVar8 = 0;
                                iVar13 = 0;
                                local_84 = 0;
                                local_8c = 0;
                                local_88 = 0;
                                goto LAB_000abd90;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_44);
                              local_44 = 0;
                              FUN_00026bb0/*=Py_DECREF*/(iVar13);
                            }
                            uVar11 = 0x2eb7;
                            uVar12 = 0xd5;
                            iVar4 = 0;
                            iVar5 = 0;
                            iVar2 = 0;
                            iVar3 = 0;
                            iVar8 = 0;
                            local_8c = 0;
                            local_88 = 0;
                            local_84 = 0;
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
  goto LAB_000abd90;
LAB_000acf00:
  local_8c = iVar9;
  if (local_68 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar13 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(iVar13 + 8) <= (int)local_70) goto LAB_000ad280;
      local_3c = *(int *)(iVar13 + (int)local_70 * 4 + 0xc);
    }
    else {
      if (*(int *)(iVar13 + 8) <= (int)local_70) goto LAB_000ad280;
      local_3c = *(int *)(*(int *)(iVar13 + 0xc) + (int)local_70 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_70 = (code *)((int)local_70 + 1);
  }
  else {
    local_3c = (*local_68)(iVar13);
    if (local_3c == 0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_000ad280;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        uVar11 = 0x2f46;
        uVar12 = 0xd9;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar8 = 0;
        goto LAB_000abd90;
      }
      PyErr_Clear();
LAB_000ad280:
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      iVar13 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e1b8/*=sen_cout*/);
      if (iVar13 == 0) {
        uVar11 = 0x304f;
        uVar12 = 0xdd;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar8 = 0;
        goto LAB_000abd90;
      }
      local_40 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar13);
      if (local_40 == 0) {
        uVar11 = 0x3051;
        uVar12 = 0xdd;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar8 = 0;
        goto LAB_000abd90;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      iVar13 = local_40;
      uVar11 = *(undefined4 *)(local_40 + 4);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar5 == 0)) {
        iVar13 = PyObject_GetIter(iVar13);
        if (iVar13 == 0) {
          uVar11 = 0x3058;
          uVar12 = 0xdd;
          iVar5 = 0;
          iVar2 = 0;
          iVar3 = 0;
          iVar8 = 0;
          goto LAB_000abd90;
        }
        local_6c = *(code **)(*(int *)(iVar13 + 4) + 0x70);
        if (local_6c == (code *)0x0) {
          uVar12 = 0xdd;
          uVar11 = 0x305a;
          iVar5 = 0;
          iVar2 = 0;
          iVar3 = 0;
          iVar8 = 0;
          goto LAB_000abd90;
        }
        local_70 = (code *)0xffffffff;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(iVar13);
        local_70 = (code *)0x0;
        local_6c = (code *)0x0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_40);
      local_40 = 0;
      goto LAB_000ad358;
    }
  }
  iVar1 = local_3c;
  local_8c = local_3c;
  FUN_00027104/*=Py_XDECREF*/(iVar9);
  local_3c = 0;
  local_3c = PyList_New(0);
  if (local_3c == 0) {
    uVar11 = 0x2f56;
    uVar12 = 0xda;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
  }
  else {
    iVar5 = DAT_0015cc98;
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
    local_40 = iVar5;
    local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e194/*=pres_time*/);
    if (local_44 == 0) {
      uVar11 = 0x2f5a;
      uVar12 = 0xda;
      iVar5 = 0;
      iVar2 = 0;
      iVar3 = 0;
      iVar8 = 0;
    }
    else {
      iVar2 = FUN_0002e468(local_44,iVar1);
      if (iVar2 != 0) {
        FUN_00026bb0/*=Py_DECREF*/(local_44);
        local_44 = 0;
        local_44 = FUN_0002a7b4(iVar2,1,0,0,0,&DAT_0015cd4c,1,0);
        if (local_44 == 0) {
          uVar11 = 0x2f5f;
          uVar12 = 0xda;
          iVar5 = 0;
          iVar3 = 0;
          iVar8 = 0;
          goto LAB_000abd90;
        }
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar2 = local_44;
        uVar11 = *(undefined4 *)(local_44 + 4);
        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
        if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar5 == 0)) {
          iVar2 = PyObject_GetIter(iVar2);
          if (iVar2 == 0) {
            uVar11 = 0x2f66;
            uVar12 = 0xda;
            iVar5 = 0;
            iVar3 = 0;
            iVar8 = 0;
            goto LAB_000abd90;
          }
          local_64 = *(code **)(*(int *)(iVar2 + 4) + 0x70);
          if (local_64 == (code *)0x0) {
            uVar11 = 0x2f68;
            uVar12 = 0xda;
            iVar5 = 0;
            iVar3 = 0;
            iVar8 = 0;
            goto LAB_000abd90;
          }
          iVar5 = -1;
        }
        else {
          iVar5 = 0;
          FUN_00027a8c/*=Py_INCREF*/(iVar2);
          local_64 = (code *)0x0;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_44);
        local_44 = 0;
        do {
          if (local_64 == (code *)0x0) {
            iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyList_Type);
            if (iVar3 == 0) {
              if (*(int *)(iVar2 + 8) <= iVar5) goto LAB_000ad694;
              local_44 = *(int *)(iVar2 + iVar5 * 4 + 0xc);
            }
            else {
              if (*(int *)(iVar2 + 8) <= iVar5) goto LAB_000ad694;
              local_44 = *(int *)(*(int *)(iVar2 + 0xc) + iVar5 * 4);
            }
            iVar5 = iVar5 + 1;
            FUN_00027a8c/*=Py_INCREF*/();
          }
          else {
            local_44 = (*local_64)(iVar2);
            if (local_44 == 0) goto code_r0x000ad66c;
          }
          iVar8 = local_44;
          FUN_00027104/*=Py_XDECREF*/(local_88);
          local_44 = 0;
          FUN_00027a8c/*=Py_INCREF*/(local_40);
          iVar9 = local_40;
          FUN_00027104/*=Py_XDECREF*/(local_84);
          local_44 = FUN_0002a030(local_40,DAT_0015ccc4,1,0);
          if (local_44 == 0) {
            local_84 = iVar9;
            local_88 = iVar8;
            uVar11 = 0x2f8e;
            uVar12 = 0xda;
            iVar5 = 0;
            iVar3 = 0;
            iVar8 = 0;
            local_44 = 0;
            goto LAB_000abd90;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_40);
          local_40 = local_44;
          local_44 = 0;
          local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e194/*=pres_time*/);
          if (local_44 == 0) {
            local_84 = iVar9;
            local_88 = iVar8;
            uVar11 = 0x2f93;
            uVar12 = 0xda;
            iVar5 = 0;
            iVar3 = 0;
            iVar8 = 0;
            goto LAB_000abd90;
          }
          iVar3 = FUN_0002e468(local_44,iVar1);
          if (iVar3 == 0) {
            local_84 = iVar9;
            local_88 = iVar8;
            uVar11 = 0x2f95;
            uVar12 = 0xda;
            iVar5 = 0;
            iVar8 = 0;
            goto LAB_000abd90;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_44);
          local_44 = 0;
          local_44 = FUN_0002e468(iVar3,iVar9);
          if (local_44 == 0) {
            local_84 = iVar9;
            uVar12 = 0xda;
            local_88 = iVar8;
            uVar11 = 0x2f98;
            iVar5 = 0;
            iVar8 = 0;
            goto LAB_000abd90;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          iVar3 = PyNumber_Subtract(iVar8,local_44);
          if (iVar3 == 0) {
            local_84 = iVar9;
            local_88 = iVar8;
            uVar11 = 0x2f9b;
            uVar12 = 0xda;
            iVar5 = 0;
            iVar8 = 0;
            goto LAB_000abd90;
          }
          FUN_00026bb0/*=Py_DECREF*/(local_44);
          local_44 = 0;
          iVar6 = FUN_00027f04(local_3c,iVar3);
          if (iVar6 != 0) {
            iVar5 = 0;
            local_84 = iVar9;
            uVar12 = 0xda;
            local_88 = iVar8;
            uVar11 = 0x2f9e;
            iVar8 = 0;
            goto LAB_000abd90;
          }
          FUN_00026bb0/*=Py_DECREF*/(iVar3);
          local_88 = iVar8;
          local_84 = iVar9;
        } while( true );
      }
      uVar11 = 0x2f5c;
      uVar12 = 0xda;
      iVar5 = 0;
      iVar3 = 0;
      iVar8 = 0;
    }
  }
  goto LAB_000abd90;
LAB_000ad358:
  local_8c = iVar9;
  if (local_6c == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar13 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(iVar13 + 8) <= (int)local_70) goto LAB_000ade10;
      local_40 = *(int *)(iVar13 + (int)local_70 * 4 + 0xc);
    }
    else {
      if (*(int *)(iVar13 + 8) <= (int)local_70) goto LAB_000ade10;
      local_40 = *(int *)(*(int *)(iVar13 + 0xc) + (int)local_70 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_70 = (code *)((int)local_70 + 1);
  }
  else {
    local_40 = (*local_6c)(iVar13);
    if (local_40 == 0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_000ade10;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        uVar11 = 0x3076;
        uVar12 = 0xdd;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar8 = 0;
        goto LAB_000abd90;
      }
      PyErr_Clear();
LAB_000ade10:
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      iVar13 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e1b8/*=sen_cout*/);
      if (iVar13 == 0) {
        uVar11 = 0x30bd;
        uVar12 = 0xdf;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar8 = 0;
        goto LAB_000abd90;
      }
      local_3c = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar13);
      if (local_3c == 0) {
        uVar11 = 0x30bf;
        uVar12 = 0xdf;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar8 = 0;
        goto LAB_000abd90;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      iVar13 = local_3c;
      uVar11 = *(undefined4 *)(local_3c + 4);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar5 == 0)) {
        iVar13 = PyObject_GetIter(iVar13);
        if (iVar13 == 0) {
          uVar11 = 0x30c6;
          uVar12 = 0xdf;
          iVar5 = 0;
          iVar2 = 0;
          iVar3 = 0;
          iVar8 = 0;
          goto LAB_000abd90;
        }
        local_70 = *(code **)(*(int *)(iVar13 + 4) + 0x70);
        if (local_70 == (code *)0x0) {
          uVar12 = 0xdf;
          uVar11 = 0x30c8;
          iVar5 = 0;
          iVar2 = 0;
          iVar3 = 0;
          iVar8 = 0;
          goto LAB_000abd90;
        }
        local_78 = -1;
      }
      else {
        FUN_00027a8c/*=Py_INCREF*/(iVar13);
        local_70 = (code *)0x0;
        local_78 = 0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_3c);
      local_3c = 0;
      goto LAB_000adee4;
    }
  }
  iVar1 = local_40;
  local_8c = local_40;
  FUN_00027104/*=Py_XDECREF*/(iVar9);
  local_40 = 0;
  local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015d30c/*=prtouch*/);
  if (local_40 == 0) {
    uVar11 = 0x3086;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_40,DAT_0015d6ac/*=print_msg*/);
  if (local_44 == 0) {
    uVar11 = 0x3088;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  puVar10 = DAT_0015ea94/*=PRES_TIME_CH%d_INFO*/;
  local_40 = 0;
  if (DAT_0015ea94/*=PRES_TIME_CH%d_INFO*/ == &_Py_NoneStruct) {
LAB_000ae1a8:
    local_40 = PyNumber_Remainder(puVar10,iVar1);
  }
  else {
    iVar2 = *(int *)(iVar1 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar2 + 0x54),0x10000000);
    if ((iVar5 != 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar2,&PyUnicode_Type), iVar5 == 0))
    goto LAB_000ae1a8;
    local_40 = PyUnicode_Format(puVar10,iVar1);
  }
  if (local_40 == 0) {
    uVar11 = 0x308b;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar5 = 0;
  iVar2 = PyTuple_New(1);
  iVar3 = local_40;
  if (iVar2 == 0) {
    uVar11 = 0x308d;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_40 = 0;
  *(int *)(iVar2 + 0xc) = iVar3;
  local_40 = PyDict_New();
  if (local_40 == 0) {
    uVar11 = 0x3092;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e194/*=pres_time*/);
  if (local_3c == 0) {
    uVar11 = 0x3094;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar8 = FUN_0002e468(local_3c,iVar1);
  if (iVar8 == 0) {
    uVar11 = 0x3096;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = PyNumber_Negative(local_7c);
  if (local_3c == 0) {
    uVar11 = 0x3099;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  iVar3 = FUN_0002a7b4(iVar8,0,0,&local_3c,0,0,0,0);
  if (iVar3 == 0) {
    uVar11 = 0x309b;
    uVar12 = 0xde;
    iVar5 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar8);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = FUN_00044eb8(iVar4,iVar3,&_Py_TrueStruct);
  if (local_3c == 0) {
    uVar11 = 0x309f;
    uVar12 = 0xde;
    iVar5 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = PyDict_SetItem(local_40,DAT_0015d69c/*=msg*/,local_3c);
  if (iVar3 < 0) {
    uVar11 = 0x30a2;
    uVar12 = 0xde;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  iVar5 = PyDict_SetItem(local_40,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
  if (iVar5 < 0) {
    iVar5 = 0;
    uVar11 = 0x30a4;
    uVar12 = 0xde;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  local_3c = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_44,iVar2,local_40);
  if (local_3c == 0) goto LAB_000af240;
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  iVar9 = iVar1;
  goto LAB_000ad358;
LAB_000adee4:
  if (local_70 == (code *)0x0) {
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar13 + 4),&PyList_Type);
    if (iVar5 == 0) {
      if (*(int *)(iVar13 + 8) <= local_78) goto LAB_000ae240;
      local_3c = *(int *)(iVar13 + local_78 * 4 + 0xc);
    }
    else {
      if (*(int *)(iVar13 + 8) <= local_78) goto LAB_000ae240;
      local_3c = *(int *)(*(int *)(iVar13 + 0xc) + local_78 * 4);
    }
    FUN_00027a8c/*=Py_INCREF*/();
    local_78 = local_78 + 1;
  }
  else {
    local_3c = (*local_70)(iVar13);
    if (local_3c == 0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_000ae240;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        uVar11 = 0x30e4;
        uVar12 = 0xdf;
        iVar5 = 0;
        iVar2 = 0;
        iVar3 = 0;
        iVar8 = 0;
        local_8c = iVar9;
        goto LAB_000abd90;
      }
      PyErr_Clear();
LAB_000ae240:
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      puVar10 = &_Py_NoneStruct;
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      goto LAB_000ae260;
    }
  }
  iVar1 = local_3c;
  local_8c = local_3c;
  FUN_00027104/*=Py_XDECREF*/(iVar9);
  local_3c = 0;
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015d30c/*=prtouch*/);
  if (local_3c == 0) {
    uVar11 = 0x30f4;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d6ac/*=print_msg*/);
  if (local_40 == 0) {
    uVar11 = 0x30f6;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  puVar10 = DAT_0015ea98/*=PRES_DATA_CH%d_INFO*/;
  local_3c = 0;
  if (DAT_0015ea98/*=PRES_DATA_CH%d_INFO*/ == &_Py_NoneStruct) {
LAB_000ae29c:
    local_3c = PyNumber_Remainder(puVar10,iVar1);
  }
  else {
    iVar2 = *(int *)(iVar1 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar2 + 0x54),0x10000000);
    if ((iVar5 != 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar2,&PyUnicode_Type), iVar5 == 0))
    goto LAB_000ae29c;
    local_3c = PyUnicode_Format(puVar10,iVar1);
  }
  if (local_3c == 0) {
    uVar11 = 0x30f9;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar5 = 0;
  iVar2 = PyTuple_New(1);
  iVar3 = local_3c;
  if (iVar2 == 0) {
    uVar11 = 0x30fb;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_3c = 0;
  *(int *)(iVar2 + 0xc) = iVar3;
  local_3c = PyDict_New();
  if (local_3c == 0) {
    uVar11 = 0x3100;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e198/*=pres_data*/);
  if (local_44 == 0) {
    uVar11 = 0x3102;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar3 = FUN_0002e468(local_44,iVar1);
  if (iVar3 == 0) {
    uVar11 = 0x3104;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  local_44 = PyNumber_Negative(local_7c);
  if (local_44 == 0) {
    uVar11 = 0x3107;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar8 = FUN_0002a7b4(iVar3,0,0,&local_44,0,0,0,0);
  if (iVar8 == 0) {
    uVar11 = 0x3109;
    uVar12 = 0xe0;
    iVar5 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  local_44 = FUN_00044eb8(iVar4,iVar8,&_Py_FalseStruct);
  if (local_44 == 0) {
    uVar11 = 0x310d;
    uVar12 = 0xe0;
    iVar5 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar8);
  iVar3 = PyDict_SetItem(local_3c,DAT_0015d69c/*=msg*/,local_44);
  if (iVar3 < 0) {
    uVar11 = 0x3110;
    uVar12 = 0xe0;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  iVar5 = PyDict_SetItem(local_3c,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
  if (iVar5 < 0) {
    iVar5 = 0;
    uVar11 = 0x3112;
    uVar12 = 0xe0;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  local_44 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_40,iVar2,local_3c);
  if (local_44 == 0) goto LAB_000af3e4;
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  iVar9 = iVar1;
  goto LAB_000adee4;
LAB_000af3e4:
  uVar11 = 0x3113;
  uVar12 = 0xe0;
  iVar5 = 0;
  iVar3 = 0;
  iVar8 = 0;
  local_44 = 0;
  goto LAB_000abd90;
LAB_000af240:
  uVar11 = 0x30a5;
  uVar12 = 0xde;
  iVar5 = 0;
  iVar3 = 0;
  iVar8 = 0;
  local_3c = 0;
  goto LAB_000abd90;
code_r0x000ad66c:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      uVar11 = 0x2f84;
      uVar12 = 0xda;
      iVar5 = 0;
      iVar3 = 0;
      iVar8 = 0;
      goto LAB_000abd90;
    }
    PyErr_Clear();
  }
LAB_000ad694:
  iVar5 = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e194/*=pres_time*/);
  if (local_40 == 0) {
    uVar11 = 0x2fa3;
    uVar12 = 0xda;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar2 = PyObject_SetItem(local_40,iVar1,local_3c);
  if (iVar2 < 0) {
    uVar11 = 0x2fa5;
    uVar12 = 0xda;
    iVar8 = 0;
    iVar3 = 0;
    iVar2 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015d30c/*=prtouch*/);
  if (local_3c == 0) {
    uVar11 = 0x2fb0;
    uVar12 = 0xdb;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_3c,DAT_0015d6ac/*=print_msg*/);
  if (local_40 == 0) {
    uVar11 = 0x2fb2;
    uVar12 = 0xdb;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  puVar10 = DAT_0015ea8c/*=PRES_TIME_CH%d_SRC_WAVE*/;
  local_3c = 0;
  if (DAT_0015ea8c/*=PRES_TIME_CH%d_SRC_WAVE*/ != &_Py_NoneStruct) {
    iVar2 = *(int *)(iVar1 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar2 + 0x54),0x10000000);
    if ((iVar5 == 0) || (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar2,&PyUnicode_Type), iVar5 != 0)) {
      local_3c = PyUnicode_Format(puVar10,iVar1);
      goto LAB_000ad7ac;
    }
  }
  local_3c = PyNumber_Remainder(puVar10,iVar1);
LAB_000ad7ac:
  if (local_3c == 0) {
    uVar11 = 0x2fb5;
    uVar12 = 0xdb;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
  }
  else {
    iVar2 = PyTuple_New(1);
    iVar5 = local_3c;
    if (iVar2 == 0) {
      uVar11 = 0x2fb7;
      uVar12 = 0xdb;
      iVar5 = 0;
      iVar3 = 0;
      iVar8 = 0;
    }
    else {
      local_3c = 0;
      *(int *)(iVar2 + 0xc) = iVar5;
      local_3c = PyDict_New();
      if (local_3c == 0) {
        uVar11 = 0x2fbc;
        uVar12 = 0xdb;
        iVar5 = 0;
        iVar3 = 0;
        iVar8 = 0;
      }
      else {
        iVar3 = PyList_New(0);
        if (iVar3 == 0) {
          uVar11 = 0x2fbe;
          uVar12 = 0xdb;
          iVar5 = 0;
          iVar8 = 0;
        }
        else {
          local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e194/*=pres_time*/);
          if (local_44 == 0) {
            uVar11 = 0x2fc0;
            uVar12 = 0xdb;
            iVar5 = 0;
            iVar8 = 0;
          }
          else {
            iVar8 = FUN_0002e468(local_44,iVar1);
            if (iVar8 == 0) {
              uVar11 = 0x2fc2;
              uVar12 = 0xdb;
              iVar5 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(local_44);
              local_44 = 0;
              local_44 = PyNumber_Negative(local_7c);
              if (local_44 != 0) {
                iVar5 = FUN_0002a7b4(iVar8,0,0,&local_44,0,0,0,0);
                if (iVar5 == 0) {
                  uVar11 = 0x2fc7;
                  uVar12 = 0xdb;
                  goto LAB_000abd90;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar8);
                FUN_00026bb0/*=Py_DECREF*/(local_44);
                uVar11 = *(undefined4 *)(iVar5 + 4);
                local_44 = 0;
                iVar8 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyList_Type);
                if ((iVar8 == 0) && (iVar8 = FUN_00027688/*=Py_IS_TYPE*/(uVar11,&PyTuple_Type), iVar8 == 0)) {
                  local_44 = PyObject_GetIter(iVar5);
                  if (local_44 == 0) {
                    uVar11 = 0x2fcf;
                    uVar12 = 0xdb;
                    iVar8 = 0;
                    goto LAB_000abd90;
                  }
                  local_64 = *(code **)(*(int *)(local_44 + 4) + 0x70);
                  if (local_64 == (code *)0x0) {
                    uVar11 = 0x2fd1;
                    uVar12 = 0xdb;
                    iVar8 = 0;
                    goto LAB_000abd90;
                  }
                  local_6c = (code *)0xffffffff;
                }
                else {
                  local_44 = iVar5;
                  FUN_00027a8c/*=Py_INCREF*/(iVar5);
                  local_6c = (code *)0x0;
                  local_64 = (code *)0x0;
                }
                FUN_00026bb0/*=Py_DECREF*/(iVar5);
                do {
                  iVar5 = local_44;
                  if (local_64 == (code *)0x0) {
                    iVar8 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_44 + 4),&PyList_Type);
                    if (iVar8 == 0) {
                      if (*(int *)(iVar5 + 8) <= (int)local_6c) goto LAB_000ada68;
                      iVar8 = *(int *)(iVar5 + (int)local_6c * 4 + 0xc);
                    }
                    else {
                      if (*(int *)(iVar5 + 8) <= (int)local_6c) goto LAB_000ada68;
                      iVar8 = *(int *)(*(int *)(iVar5 + 0xc) + (int)local_6c * 4);
                    }
                    FUN_00027a8c/*=Py_INCREF*/(iVar8);
                    local_6c = (code *)((int)local_6c + 1);
                  }
                  else {
                    iVar8 = (*local_64)(local_44);
                    if (iVar8 == 0) goto code_r0x000ada40;
                  }
                  FUN_00027104/*=Py_XDECREF*/(local_88);
                  iVar5 = PyTuple_New(2);
                  local_88 = iVar8;
                  if (iVar5 == 0) {
                    uVar11 = 0x2ff5;
                    uVar12 = 0xdb;
                    iVar8 = 0;
                    goto LAB_000abd90;
                  }
                  FUN_00027a8c/*=Py_INCREF*/(iVar8);
                  *(int *)(iVar5 + 0xc) = iVar8;
                  uVar11 = DAT_0015dbb0;
                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015dbb0);
                  *(undefined4 *)(iVar5 + 0x10) = uVar11;
                  iVar8 = FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc2c,iVar5,0);
                  if (iVar8 == 0) {
                    uVar12 = 0xdb;
                    uVar11 = 0x2ffd;
                    goto LAB_000abd90;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                  iVar5 = FUN_00027f04(iVar3,iVar8);
                  if (iVar5 != 0) {
                    uVar12 = 0xdb;
                    uVar11 = 0x3000;
                    iVar5 = 0;
                    goto LAB_000abd90;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(iVar8);
                } while( true );
              }
              uVar11 = 0x2fc5;
              uVar12 = 0xdb;
              iVar5 = 0;
            }
          }
        }
      }
    }
  }
  goto LAB_000abd90;
code_r0x000ada40:
  iVar5 = PyErr_Occurred();
  if (iVar5 != 0) {
    iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
    if (iVar5 == 0) {
      uVar11 = 0x2fed;
      uVar12 = 0xdb;
      iVar5 = 0;
      iVar8 = 0;
      goto LAB_000abd90;
    }
    PyErr_Clear();
  }
LAB_000ada68:
  iVar5 = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  local_44 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,iVar3);
  if (local_44 == 0) {
    uVar11 = 0x3004;
    uVar12 = 0xdb;
    iVar5 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  iVar3 = PyDict_SetItem(local_3c,DAT_0015d69c/*=msg*/,local_44);
  if (iVar3 < 0) {
    uVar11 = 0x3007;
    uVar12 = 0xdb;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  iVar3 = PyDict_SetItem(local_3c,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
  if (iVar3 < 0) {
    uVar11 = 0x3009;
    uVar12 = 0xdb;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  local_44 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_40,iVar2,local_3c);
  if (local_44 == 0) {
    uVar11 = 0x300a;
    uVar12 = 0xdb;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    local_44 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  local_44 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015d30c/*=prtouch*/);
  if (local_44 == 0) {
    uVar11 = 0x3018;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_3c = FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_44,DAT_0015d6ac/*=print_msg*/);
  if (local_3c == 0) {
    uVar11 = 0x301a;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  puVar10 = DAT_0015ea90/*=PRES_DATA_CH%d_FTR_WAVE*/;
  local_44 = 0;
  if (DAT_0015ea90/*=PRES_DATA_CH%d_FTR_WAVE*/ != &_Py_NoneStruct) {
    iVar2 = *(int *)(iVar1 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar2 + 0x54),0x10000000);
    if ((iVar5 == 0) || (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar2,&PyUnicode_Type), iVar5 != 0)) {
      local_44 = PyUnicode_Format(puVar10,iVar1);
      goto LAB_000adbdc;
    }
  }
  local_44 = PyNumber_Remainder(puVar10,iVar1);
LAB_000adbdc:
  if (local_44 == 0) {
    uVar11 = 0x301d;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar5 = 0;
  iVar2 = PyTuple_New(1);
  iVar3 = local_44;
  if (iVar2 == 0) {
    uVar11 = 0x301f;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_44 = 0;
  *(int *)(iVar2 + 0xc) = iVar3;
  local_44 = PyDict_New();
  if (local_44 == 0) {
    uVar11 = 0x3024;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  local_40 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(undefined4 *)(local_80 + 8),DAT_0015e198/*=pres_data*/);
  if (local_40 == 0) {
    uVar11 = 0x3026;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar3 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar3 = FUN_0002e468(local_40,iVar1);
  if (iVar3 == 0) {
    uVar11 = 0x3028;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  local_40 = PyNumber_Negative(local_7c);
  if (local_40 == 0) {
    uVar11 = 0x302b;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar8 = 0;
    goto LAB_000abd90;
  }
  iVar8 = FUN_0002a7b4(iVar3,0,0,&local_40,0,0,0,0);
  if (iVar8 == 0) {
    uVar11 = 0x302d;
    uVar12 = 0xdc;
    iVar5 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar3);
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  local_40 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,iVar8);
  if (local_40 == 0) {
    uVar11 = 0x3031;
    uVar12 = 0xdc;
    iVar5 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar8);
  iVar3 = PyDict_SetItem(local_44,DAT_0015d69c/*=msg*/,local_40);
  if (iVar3 < 0) {
    uVar11 = 0x3034;
    uVar12 = 0xdc;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  iVar5 = PyDict_SetItem(local_44,DAT_0015d6a8/*=force*/,&_Py_TrueStruct);
  if (iVar5 < 0) {
    iVar5 = 0;
    uVar11 = 0x3036;
    uVar12 = 0xdc;
    iVar8 = 0;
    iVar3 = 0;
    goto LAB_000abd90;
  }
  local_40 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_3c,iVar2,local_44);
  if (local_40 == 0) goto LAB_000af09c;
  FUN_00026bb0/*=Py_DECREF*/(local_3c);
  local_3c = 0;
  FUN_00026bb0/*=Py_DECREF*/(iVar2);
  FUN_00026bb0/*=Py_DECREF*/(local_44);
  local_44 = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_40);
  local_40 = 0;
  iVar9 = iVar1;
  goto LAB_000acf00;
LAB_000af09c:
  uVar11 = 0x3037;
  uVar12 = 0xdc;
  iVar5 = 0;
  iVar3 = 0;
  iVar8 = 0;
  local_40 = 0;
LAB_000abd90:
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar8);
  puVar10 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar13);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  FUN_00027104/*=Py_XDECREF*/(local_3c);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_READ_PRES",uVar11,uVar12,
               "klippy/extras/prtouch_v3_wrapper.py");
  iVar9 = local_8c;
LAB_000ae260:
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar9);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00026bb0/*=Py_DECREF*/(local_80);
  return puVar10;
}

