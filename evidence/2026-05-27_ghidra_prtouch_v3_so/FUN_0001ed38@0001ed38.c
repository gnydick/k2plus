/* FUN_0001ed38 @ 0001ed38 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0001ed38(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  
  if (DAT_0015cbf8 != 0) {
    if (DAT_0015cbf8 != param_1) {
      PyErr_SetString(PyExc_RuntimeError,
                      "Module \'prtouch_v3_wrapper\' has already been imported. Re-initialisation is not supported."
                     );
      return -1;
    }
    return 0;
  }
  iVar1 = FUN_0001934c();
  iVar7 = 0;
  iVar2 = iVar7;
  iVar3 = iVar7;
  iVar4 = iVar7;
  iVar5 = iVar7;
  if (iVar1 < 0) {
    uVar8 = 0x146e0;
    uVar9 = 1;
LAB_00023df8:
    FUN_00027104(iVar4);
    FUN_00027104(iVar5);
    FUN_00027104(iVar2);
    FUN_00027104(iVar7);
    FUN_00027104(iVar3);
    FUN_00027104(0);
    if (DAT_0015cbf8 == 0) {
      iVar7 = PyErr_Occurred();
      if (iVar7 == 0) {
        PyErr_SetString(PyExc_ImportError,"init extras.prtouch_v3_wrapper");
      }
      goto LAB_00023e84;
    }
    if (DAT_0015da8c != 0) {
      FUN_00028ae4("init extras.prtouch_v3_wrapper",uVar8,uVar9,
                   "klippy/extras/prtouch_v3_wrapper.py");
    }
    iVar2 = DAT_0015cbf8;
    if (DAT_0015cbf8 == 0) goto LAB_00023e84;
    DAT_0015cbf8 = 0;
  }
  else {
    DAT_0015da90 = _PyType_GetFlags + -4;
    DAT_0015d10c = PyTuple_New(0);
    if (DAT_0015d10c == 0) {
      uVar8 = 0x146e4;
      uVar9 = 1;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    DAT_0015d108 = PyBytes_FromStringAndSize("",0);
    if (DAT_0015d108 == 0) {
      uVar8 = 0x146e5;
      uVar9 = 1;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyUnicode_FromStringAndSize("",0);
    if (iVar1 == 0) {
      uVar8 = 0x146e6;
      uVar9 = 1;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0001dd48();
    if (iVar1 < 0) {
      uVar8 = 0x146e8;
      uVar9 = 1;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0001dd84();
    if (iVar1 < 0) {
      uVar8 = 0x146f1;
      uVar9 = 1;
      goto LAB_00023df8;
    }
    DAT_0015cbf8 = param_1;
    FUN_00027a8c(param_1);
    DAT_0015da8c = PyModule_GetDict();
    if (DAT_0015da8c == 0) {
      uVar8 = 0x1470c;
      uVar9 = 1;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c();
    DAT_0015cbfc = PyImport_AddModule("builtins");
    if (DAT_0015cbfc == 0) {
      uVar8 = 0x1470e;
      uVar9 = 1;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c();
    DAT_0015da68 = PyImport_AddModule("cython_runtime");
    if (DAT_0015da68 == 0) {
      uVar8 = 0x14710;
      iVar7 = 0;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c();
    iVar2 = PyObject_SetAttrString(DAT_0015cbf8,"__builtins__",DAT_0015cbfc);
    if (iVar2 < 0) {
      uVar8 = 0x14712;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_0001e2cc();
    if (iVar2 < 0) {
      uVar8 = 0x14714;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    if ((__pyx_module_is_main_extras__prtouch_v3_wrapper != 0) &&
       (iVar2 = PyObject_SetAttr(DAT_0015cbf8,DAT_0015dca4,DAT_0015dca0), iVar2 < 0)) {
      uVar8 = 0x14719;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyImport_GetModuleDict();
    if (iVar2 == 0) {
      uVar8 = 0x1471d;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_GetItemString(iVar2,"extras.prtouch_v3_wrapper");
    if ((iVar3 == 0) &&
       (iVar2 = PyDict_SetItemString(iVar2,"extras.prtouch_v3_wrapper",DAT_0015cbf8), iVar2 < 0)) {
      uVar8 = 0x1471f;
      uVar9 = 1;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_00019150();
    if (iVar2 < 0) {
      uVar8 = 0x14724;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_00019410();
    if (iVar2 < 0) {
      uVar8 = 0x14726;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_00019258();
    if (iVar2 < 0) {
      uVar8 = 0x1472b;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_0001df3c();
    if (iVar2 < 0) {
      uVar8 = 0x14731;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = FUN_0001d4c0(DAT_0015dca8,0,0xffffffff);
    if (iVar4 == 0) {
      uVar8 = 0x1473b;
      uVar9 = 0xb;
      iVar7 = 0;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dca8,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x1473d;
      uVar9 = 0xb;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015dcb4 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015dcb0) {
      if (DAT_0015dcb8 == 0) {
        iVar4 = FUN_00026af0(DAT_0015dca8);
      }
      else {
        FUN_00027a8c();
        iVar4 = DAT_0015dcb8;
      }
    }
    else {
      iVar4 = FUN_000283f4(DAT_0015dca8,&DAT_0015dcb0,&DAT_0015dcb8);
    }
    if (iVar4 == 0) {
      uVar8 = 0x14747;
      uVar9 = 0xc;
      iVar7 = 0;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar5 = FUN_00026ad8(iVar4,DAT_0015dcbc);
    if (iVar5 == 0) {
      uVar8 = 0x14749;
      uVar9 = 0xc;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_000304e0(iVar5,DAT_0015dcc0);
    if (iVar2 == -1) {
      uVar8 = 0x1474c;
      uVar9 = 0xc;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dcc4,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x14756;
      uVar9 = 0xd;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcc4,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14758;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dcc8,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x1475a;
      uVar9 = 0xd;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcc8,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x1475c;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dccc,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x1475e;
      uVar9 = 0xd;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dccc,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14760;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dcd0,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x14762;
      iVar7 = 0;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcd0,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14764;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015daa4,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x14766;
      uVar9 = 0xd;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015daa4,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14768;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dcd4,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x1476a;
      uVar9 = 0xd;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcd4,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x1476c;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dcd8,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x1476e;
      uVar9 = 0xd;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcd8,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14770;
      uVar9 = 0xd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyList_New(6);
    if (iVar5 == 0) {
      uVar8 = 0x1477a;
      uVar9 = 0xe;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015dcdc);
    **(undefined4 **)(iVar5 + 0xc) = DAT_0015dcdc;
    FUN_00027a8c(DAT_0015dce0);
    uVar8 = DAT_0015dce4;
    *(undefined4 *)(*(int *)(iVar5 + 0xc) + 4) = DAT_0015dce0;
    FUN_00027a8c(uVar8);
    uVar8 = DAT_0015dce8;
    *(undefined4 *)(*(int *)(iVar5 + 0xc) + 8) = DAT_0015dce4;
    FUN_00027a8c(uVar8);
    uVar8 = DAT_0015d088;
    *(undefined4 *)(*(int *)(iVar5 + 0xc) + 0xc) = DAT_0015dce8;
    FUN_00027a8c(uVar8);
    uVar8 = DAT_0015dcec;
    *(undefined4 *)(*(int *)(iVar5 + 0xc) + 0x10) = DAT_0015d088;
    FUN_00027a8c(uVar8);
    uVar8 = DAT_0015cd2c;
    *(undefined4 *)(*(int *)(iVar5 + 0xc) + 0x14) = DAT_0015dcec;
    iVar4 = FUN_0001d4c0(uVar8,iVar5,1);
    if (iVar4 == 0) {
      uVar8 = 0x1478e;
      uVar9 = 0xe;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_000190e8(iVar4,DAT_0015dcdc);
    if (iVar5 == 0) {
      uVar8 = 0x14791;
      iVar7 = 0;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcdc,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14793;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_000190e8(iVar4,DAT_0015dce0);
    if (iVar5 == 0) {
      uVar8 = 0x14795;
      uVar9 = 0xe;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dce0,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14797;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_000190e8(iVar4,DAT_0015dce4);
    if (iVar5 == 0) {
      uVar8 = 0x14799;
      uVar9 = 0xe;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dce4,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x1479b;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_000190e8(iVar4,DAT_0015dce8);
    if (iVar5 == 0) {
      uVar8 = 0x1479d;
      uVar9 = 0xe;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dce8,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x1479f;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_000190e8(iVar4,DAT_0015d088);
    if (iVar5 == 0) {
      uVar8 = 0x147a1;
      uVar9 = 0xe;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015d088,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x147a3;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_000190e8(iVar4,DAT_0015dcec);
    if (iVar5 == 0) {
      uVar8 = 0x147a5;
      iVar7 = 0;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcec,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x147a7;
      uVar9 = 0xe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    FUN_00026bb0(iVar4);
    iVar4 = PyList_New(1);
    if (iVar4 == 0) {
      uVar8 = 0x147b2;
      uVar9 = 0xf;
      iVar7 = 0;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015d080);
    **(undefined4 **)(iVar4 + 0xc) = DAT_0015d080;
    iVar5 = FUN_0001d4c0(DAT_0015cd2c,iVar4,1);
    if (iVar5 == 0) {
      uVar8 = 0x147b7;
      uVar9 = 0xf;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_000190e8(iVar5,DAT_0015d080);
    if (iVar4 == 0) {
      uVar8 = 0x147ba;
      uVar9 = 0xf;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcf0,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x147bc;
      uVar9 = 0xf;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dcf4,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x147c7;
      uVar9 = 0x10;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dcf4,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x147c9;
      uVar9 = 0x10;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyList_New(1);
    if (iVar5 == 0) {
      uVar8 = 0x147d3;
      uVar9 = 0x11;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015dcf8);
    **(undefined4 **)(iVar5 + 0xc) = DAT_0015dcf8;
    iVar4 = FUN_0001d4c0(DAT_0015dcfc,iVar5,0xffffffff);
    if (iVar4 == 0) {
      uVar8 = 0x147d8;
      uVar9 = 0x11;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar2 = FUN_0001db6c(iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x147db;
      uVar9 = 0x11;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = PyList_New(1);
    if (iVar4 == 0) {
      uVar8 = 0x147e5;
      uVar9 = 0x12;
      iVar7 = 0;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015dcf8);
    **(undefined4 **)(iVar4 + 0xc) = DAT_0015dcf8;
    iVar5 = FUN_0001d4c0(DAT_0015dd00,iVar4,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x147ea;
      uVar9 = 0x12;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_0001db6c(iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x147ed;
      uVar9 = 0x12;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyList_New(1);
    if (iVar5 == 0) {
      uVar8 = 0x147f7;
      uVar9 = 0x13;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015dcf8);
    **(undefined4 **)(iVar5 + 0xc) = DAT_0015dcf8;
    iVar4 = FUN_0001d4c0(DAT_0015dd04,iVar5,0xffffffff);
    if (iVar4 == 0) {
      uVar8 = 0x147fc;
      uVar9 = 0x13;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar2 = FUN_0001db6c(iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x147ff;
      uVar9 = 0x13;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = PyList_New(1);
    if (iVar4 == 0) {
      uVar8 = 0x14809;
      uVar9 = 0x14;
      iVar7 = 0;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015dcf8);
    **(undefined4 **)(iVar4 + 0xc) = DAT_0015dcf8;
    iVar5 = FUN_0001d4c0(DAT_0015d3ec,iVar4,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x1480e;
      uVar9 = 0x14;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_0001db6c(iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14811;
      uVar9 = 0x14;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyList_New(1);
    if (iVar5 == 0) {
      uVar8 = 0x1481b;
      iVar7 = 0;
      uVar9 = 0x15;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015dcf8);
    **(undefined4 **)(iVar5 + 0xc) = DAT_0015dcf8;
    iVar4 = FUN_0001d4c0(DAT_0015d47c,iVar5,0xffffffff);
    if (iVar4 == 0) {
      uVar8 = 84000;
      uVar9 = 0x15;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar2 = FUN_0001db6c(iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x14823;
      uVar9 = 0x15;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = PyList_New(1);
    if (iVar4 == 0) {
      uVar8 = 0x1482d;
      uVar9 = 0x16;
      iVar7 = 0;
      iVar3 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00027a8c(DAT_0015dcf8);
    **(undefined4 **)(iVar4 + 0xc) = DAT_0015dcf8;
    iVar5 = FUN_0001d4c0(DAT_0015d620,iVar4,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x14832;
      uVar9 = 0x16;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_0001db6c(iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14835;
      uVar9 = 0x16;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001d4c0(DAT_0015dd08,0,0xffffffff);
    if (iVar5 == 0) {
      uVar8 = 0x1483f;
      uVar9 = 0x17;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd0c,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14841;
      uVar9 = 0x17;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd10,DAT_0015dbdc);
    if (iVar2 < 0) {
      uVar8 = 0x1484b;
      uVar9 = 0x19;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x14854;
      uVar9 = 0x1b;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd14);
    if (iVar2 < 0) {
      uVar8 = 0x14856;
      uVar9 = 0x1b;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd1c);
    if (iVar2 < 0) {
      uVar8 = 0x14857;
      uVar9 = 0x1b;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x14858;
      uVar9 = 0x1b;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x1485a;
      uVar9 = 0x1b;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd24,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x1485c;
      uVar9 = 0x1b;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x14866;
      uVar9 = 0x1c;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd28);
    if (iVar2 < 0) {
      uVar8 = 0x14868;
      uVar9 = 0x1c;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd2c);
    if (iVar2 < 0) {
      uVar8 = 0x14869;
      uVar9 = 0x1c;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x1486a;
      uVar9 = 0x1c;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x1486c;
      uVar9 = 0x1c;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd30,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x1486e;
      uVar9 = 0x1c;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x14878;
      uVar9 = 0x1d;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd34);
    if (iVar2 < 0) {
      uVar8 = 0x1487a;
      uVar9 = 0x1d;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd38);
    if (iVar2 < 0) {
      uVar8 = 0x1487b;
      uVar9 = 0x1d;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x1487c;
      uVar9 = 0x1d;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x1487e;
      uVar9 = 0x1d;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd3c,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14880;
      uVar9 = 0x1d;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x1488a;
      uVar9 = 0x1e;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd40);
    if (iVar2 < 0) {
      uVar8 = 0x1488c;
      uVar9 = 0x1e;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd44);
    if (iVar2 < 0) {
      uVar8 = 0x1488d;
      uVar9 = 0x1e;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x1488e;
      iVar7 = 0;
      uVar9 = 0x1e;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x14890;
      uVar9 = 0x1e;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd48,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x14892;
      uVar9 = 0x1e;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x1489c;
      uVar9 = 0x1f;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd4c);
    if (iVar2 < 0) {
      uVar8 = 0x1489e;
      uVar9 = 0x1f;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd50);
    if (iVar2 < 0) {
      uVar8 = 0x1489f;
      uVar9 = 0x1f;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x148a0;
      uVar9 = 0x1f;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x148a2;
      uVar9 = 0x1f;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd54,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x148a4;
      uVar9 = 0x1f;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x148ae;
      uVar9 = 0x20;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd58);
    if (iVar2 < 0) {
      uVar8 = 0x148b0;
      uVar9 = 0x20;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd5c);
    if (iVar2 < 0) {
      uVar8 = 0x148b1;
      uVar9 = 0x20;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x148b2;
      uVar9 = 0x20;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x148b4;
      uVar9 = 0x20;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd60,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x148b6;
      uVar9 = 0x20;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x148c0;
      uVar9 = 0x21;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd64);
    if (iVar2 < 0) {
      uVar8 = 0x148c2;
      uVar9 = 0x21;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd68);
    if (iVar2 < 0) {
      uVar8 = 0x148c3;
      uVar9 = 0x21;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x148c4;
      uVar9 = 0x21;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x148c6;
      uVar9 = 0x21;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd6c,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x148c8;
      uVar9 = 0x21;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = PyDict_New();
    if (iVar5 == 0) {
      uVar8 = 0x148d2;
      uVar9 = 0x22;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd18,DAT_0015dd70);
    if (iVar2 < 0) {
      uVar8 = 0x148d4;
      uVar9 = 0x22;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015d69c,DAT_0015dd74);
    if (iVar2 < 0) {
      uVar8 = 0x148d5;
      uVar9 = 0x22;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyList_New(0);
    if (iVar4 == 0) {
      uVar8 = 0x148d6;
      uVar9 = 0x22;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(iVar5,DAT_0015dd20,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x148d8;
      uVar9 = 0x22;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd78,iVar5);
    if (iVar2 < 0) {
      uVar8 = 0x148da;
      uVar9 = 0x22;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001e010(0,DAT_0015d10c,DAT_0015dd7c,DAT_0015dd7c,DAT_0015dc60);
    if (iVar5 == 0) {
      uVar8 = 0x148e4;
      uVar9 = 0x24;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyDict_New();
    if (iVar4 == 0) {
      uVar8 = 0x148ee;
      uVar9 = 0x25;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015dd84 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015dd80) {
      if (DAT_0015dd88 == 0) {
        iVar2 = FUN_00026af0(DAT_0015dd8c);
      }
      else {
        FUN_00027a8c();
        iVar2 = DAT_0015dd88;
      }
    }
    else {
      iVar2 = FUN_000283f4(DAT_0015dd8c,&DAT_0015dd80,&DAT_0015dd88);
    }
    if (iVar2 == 0) {
      uVar8 = 0x148f0;
      uVar9 = 0x25;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar4,DAT_0015d310,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x148f2;
      uVar9 = 0x25;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155934,DAT_0015dd90,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d320);
    if (iVar2 == 0) {
      uVar8 = 0x148f4;
      uVar9 = 0x25;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar2,iVar4);
    FUN_00026bb0(iVar4);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d31c,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d31c,iVar2,*(undefined4 *)(DAT_0015d31c + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x148f8;
      uVar9 = 0x25;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155944,DAT_0015dd94,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d340);
    if (iVar2 == 0) {
      uVar8 = 0x14902;
      uVar9 = 0x5d;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d33c,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d33c,iVar2,*(undefined4 *)(DAT_0015d33c + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14904;
      uVar9 = 0x5d;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155954,DAT_0015dd98,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d360);
    if (iVar2 == 0) {
      uVar8 = 0x1490e;
      uVar9 = 0x6e;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d35c,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d35c,iVar2,*(undefined4 *)(DAT_0015d35c + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14910;
      uVar9 = 0x6e;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155964,DAT_0015dd9c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d3a8);
    if (iVar2 == 0) {
      uVar8 = 0x1491a;
      uVar9 = 0x85;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d3a4,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d3a4,iVar2,*(undefined4 *)(DAT_0015d3a4 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x1491c;
      uVar9 = 0x85;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015dda0,DAT_0015dda4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015dda0,DAT_0015dda4,*(undefined4 *)(DAT_0015dda0 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14926;
      uVar9 = 0xce;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_New();
    if (iVar2 == 0) {
      uVar8 = 0x1492f;
      uVar9 = 0xcf;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015ddac &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015dda8) {
      if (DAT_0015ddb0 == 0) {
        iVar4 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar4 = DAT_0015ddb0;
      }
    }
    else {
      iVar4 = FUN_000283f4(DAT_0015ddb4,&DAT_0015dda8);
    }
    if (iVar4 == 0) {
      uVar8 = 0x14931;
      uVar9 = 0xcf;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar2,DAT_0015d3ac,iVar4);
    if (iVar3 < 0) {
      uVar8 = 0x14933;
      uVar9 = 0xcf;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_0002d54c(&DAT_00155974,DAT_0015ddb8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d3b4);
    if (iVar4 == 0) {
      uVar8 = 0x14935;
      uVar9 = 0xcf;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar4,iVar2);
    FUN_00026bb0(iVar2);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015d3b0,iVar4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d3b0,iVar4,*(undefined4 *)(DAT_0015d3b0 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14939;
      uVar9 = 0xcf;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015ddbc,DAT_0015ddc0);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015ddbc,DAT_0015ddc0,*(undefined4 *)(DAT_0015ddbc + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14943;
      uVar9 = 0xe3;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = FUN_0002d54c(&DAT_00155984,DAT_0015ddc4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d3d8);
    if (iVar4 == 0) {
      uVar8 = 0x1494c;
      uVar9 = 0xe4;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015d3d4,iVar4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d3d4,iVar4,*(undefined4 *)(DAT_0015d3d4 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x1494e;
      uVar9 = 0xe4;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015ddc8,DAT_0015ddcc);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015ddc8,DAT_0015ddcc,*(undefined4 *)(DAT_0015ddc8 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14958;
      uVar9 = 0x123;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyDict_New();
    if (iVar4 == 0) {
      uVar8 = 0x14961;
      uVar9 = 0x124;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015ddd4 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015ddd0) {
      if (DAT_0015ddd8 == 0) {
        iVar2 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar2 = DAT_0015ddd8;
      }
    }
    else {
      iVar2 = FUN_000283f4(DAT_0015ddb4,&DAT_0015ddd0,&DAT_0015ddd8);
    }
    if (iVar2 == 0) {
      uVar8 = 0x14963;
      uVar9 = 0x124;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar4,DAT_0015d3ac,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x14965;
      uVar9 = 0x124;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155994,DAT_0015dddc,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d3e4);
    if (iVar2 == 0) {
      uVar8 = 0x14967;
      uVar9 = 0x124;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar2,iVar4);
    FUN_00026bb0(iVar4);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d3e0,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d3e0,iVar2,*(undefined4 *)(DAT_0015d3e0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x1496b;
      uVar9 = 0x124;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0001e168(&PyType_Type,DAT_0015dd7c,DAT_0015d10c,iVar5);
    if (iVar2 == 0) {
      uVar8 = 0x14975;
      uVar9 = 0x24;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(DAT_0015da8c,DAT_0015dd7c,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x14977;
      uVar9 = 0x24;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001e010(0,DAT_0015d10c,DAT_0015dde0,DAT_0015dde0,DAT_0015dc60);
    if (iVar5 == 0) {
      uVar8 = 0x14982;
      uVar9 = 0x12f;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_New();
    if (iVar2 == 0) {
      uVar8 = 0x1498c;
      uVar9 = 0x130;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015ddec &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015dde8) {
      if (DAT_0015ddf0 == 0) {
        iVar4 = FUN_00026af0(DAT_0015dd8c);
      }
      else {
        FUN_00027a8c();
        iVar4 = DAT_0015ddf0;
      }
    }
    else {
      iVar4 = FUN_000283f4(DAT_0015dd8c,&DAT_0015dde8);
    }
    if (iVar4 == 0) {
      uVar8 = 0x1498e;
      uVar9 = 0x130;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar2,DAT_0015d310,iVar4);
    if (iVar3 < 0) {
      uVar8 = 0x14990;
      uVar9 = 0x130;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_0002d54c(&DAT_001559a4,DAT_0015ddf4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d3e8);
    if (iVar4 == 0) {
      uVar8 = 0x14992;
      uVar9 = 0x130;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar4,iVar2);
    FUN_00026bb0(iVar2);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015d31c,iVar4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d31c,iVar4,*(undefined4 *)(DAT_0015d31c + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14996;
      uVar9 = 0x130;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_0002d54c(&DAT_001559b4,DAT_0015ddf8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d3f4);
    if (iVar4 == 0) {
      uVar8 = 0x149a0;
      uVar9 = 0x143;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015d3f0,iVar4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d3f0,iVar4,*(undefined4 *)(DAT_0015d3f0 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x149a2;
      uVar9 = 0x143;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_0002d54c(&DAT_001559c4,DAT_0015ddfc,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d410);
    if (iVar4 == 0) {
      uVar8 = 0x149ac;
      uVar9 = 0x155;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015d40c,iVar4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d40c,iVar4,*(undefined4 *)(DAT_0015d40c + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x149ae;
      uVar9 = 0x155;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_0001e168(&PyType_Type,DAT_0015dde0,DAT_0015d10c,iVar5);
    if (iVar4 == 0) {
      uVar8 = 0x149b8;
      uVar9 = 0x12f;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_SetItem(DAT_0015da8c,DAT_0015dde0,iVar4);
    if (iVar2 < 0) {
      uVar8 = 0x149ba;
      uVar9 = 0x12f;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    FUN_00026bb0(iVar5);
    iVar5 = FUN_0001e010(0,DAT_0015d10c,DAT_0015de00,DAT_0015de00,DAT_0015dc60);
    if (iVar5 == 0) {
      uVar8 = 0x149c5;
      uVar9 = 0x16c;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyDict_New();
    if (iVar4 == 0) {
      uVar8 = 0x149cf;
      uVar9 = 0x16d;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015de0c &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015de08) {
      if (DAT_0015de10 == 0) {
        iVar2 = FUN_00026af0(DAT_0015dd8c);
      }
      else {
        FUN_00027a8c();
        iVar2 = DAT_0015de10;
      }
    }
    else {
      iVar2 = FUN_000283f4(DAT_0015dd8c,&DAT_0015de08);
    }
    if (iVar2 == 0) {
      uVar8 = 0x149d1;
      uVar9 = 0x16d;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar4,DAT_0015d310,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x149d3;
      uVar9 = 0x16d;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_001559d4,DAT_0015de14,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d418);
    if (iVar2 == 0) {
      uVar8 = 0x149d5;
      uVar9 = 0x16d;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar2,iVar4);
    FUN_00026bb0(iVar4);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d31c,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d31c,iVar2,*(undefined4 *)(DAT_0015d31c + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x149d9;
      uVar9 = 0x16d;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_001559e4,DAT_0015de18,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d420);
    if (iVar2 == 0) {
      uVar8 = 0x149e3;
      uVar9 = 0x19d;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d33c,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d33c,iVar2,*(undefined4 *)(DAT_0015d33c + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x149e5;
      uVar9 = 0x19d;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_001559f4,DAT_0015de1c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d444);
    if (iVar2 == 0) {
      uVar8 = 0x149ef;
      uVar9 = 0x1a9;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d35c,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d35c,iVar2,*(undefined4 *)(DAT_0015d35c + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x149f1;
      uVar9 = 0x1a9;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015de20,DAT_0015de24);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015de20,DAT_0015de24,*(undefined4 *)(DAT_0015de20 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x149fb;
      uVar9 = 0x1d0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_New();
    if (iVar2 == 0) {
      uVar8 = 0x14a04;
      uVar9 = 0x1d1;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015de2c &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015de28) {
      if (DAT_0015de30 == 0) {
        iVar4 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar4 = DAT_0015de30;
      }
    }
    else {
      iVar4 = FUN_000283f4(DAT_0015ddb4,&DAT_0015de28);
    }
    if (iVar4 == 0) {
      uVar8 = 0x14a06;
      uVar9 = 0x1d1;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar2,DAT_0015d3ac,iVar4);
    if (iVar3 < 0) {
      uVar8 = 0x14a08;
      uVar9 = 0x1d1;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_0002d54c(&DAT_00155a04,DAT_0015de34,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d468);
    if (iVar4 == 0) {
      uVar8 = 0x14a0a;
      uVar9 = 0x1d1;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar4,iVar2);
    FUN_00026bb0(iVar2);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015d464,iVar4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d464,iVar4,*(undefined4 *)(DAT_0015d464 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14a0e;
      uVar9 = 0x1d1;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015de38,DAT_0015de3c);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015de38,DAT_0015de3c,*(undefined4 *)(DAT_0015de38 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14a18;
      uVar9 = 0x1e3;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyDict_New();
    if (iVar4 == 0) {
      uVar8 = 0x14a21;
      uVar9 = 0x1e4;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015de44 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015de40) {
      if (DAT_0015de48 == 0) {
        iVar2 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar2 = DAT_0015de48;
      }
    }
    else {
      iVar2 = FUN_000283f4(DAT_0015ddb4,&DAT_0015de40,&DAT_0015de48);
    }
    if (iVar2 == 0) {
      uVar8 = 0x14a23;
      uVar9 = 0x1e4;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar4,DAT_0015d3ac,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x14a25;
      uVar9 = 0x1e4;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155a14,DAT_0015de4c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d474);
    if (iVar2 == 0) {
      uVar8 = 0x14a27;
      uVar9 = 0x1e4;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar2,iVar4);
    FUN_00026bb0(iVar4);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d470,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d470,iVar2,*(undefined4 *)(DAT_0015d470 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14a2b;
      uVar9 = 0x1e4;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015de50,DAT_0015de54);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015de50,DAT_0015de54,*(undefined4 *)(DAT_0015de50 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14a35;
      uVar9 = 0x1fd;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyDict_New();
    if (iVar2 == 0) {
      uVar8 = 0x14a3e;
      uVar9 = 0x1fe;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015de5c &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015de58) {
      if (DAT_0015de60 == 0) {
        iVar4 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar4 = DAT_0015de60;
      }
    }
    else {
      iVar4 = FUN_000283f4(DAT_0015ddb4,&DAT_0015de58);
    }
    if (iVar4 == 0) {
      uVar8 = 0x14a40;
      uVar9 = 0x1fe;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar2,DAT_0015d3ac,iVar4);
    if (iVar3 < 0) {
      uVar8 = 0x14a42;
      uVar9 = 0x1fe;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar4 = FUN_0002d54c(&DAT_00155a24,DAT_0015de64,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d4f0);
    if (iVar4 == 0) {
      uVar8 = 0x14a44;
      uVar9 = 0x1fe;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar4,iVar2);
    FUN_00026bb0(iVar2);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015d4ec,iVar4);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d4ec,iVar4,*(undefined4 *)(DAT_0015d4ec + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14a48;
      uVar9 = 0x1fe;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar4);
    iVar2 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar2 == 0) {
      iVar2 = PyObject_SetItem(iVar5,DAT_0015de68,DAT_0015de6c);
    }
    else {
      iVar2 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015de68,DAT_0015de6c,*(undefined4 *)(DAT_0015de68 + 0xc));
    }
    if (iVar2 < 0) {
      uVar8 = 0x14a52;
      uVar9 = 0x2d0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar4 = PyDict_New();
    if (iVar4 == 0) {
      uVar8 = 0x14a5b;
      uVar9 = 0x2d1;
      iVar7 = 0;
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015de74 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015de70) {
      if (DAT_0015de78 == 0) {
        iVar2 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar2 = DAT_0015de78;
      }
    }
    else {
      iVar2 = FUN_000283f4(DAT_0015ddb4,&DAT_0015de70,&DAT_0015de78);
    }
    if (iVar2 == 0) {
      uVar8 = 0x14a5d;
      uVar9 = 0x2d1;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(iVar4,DAT_0015d3ac,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x14a5f;
      uVar9 = 0x2d1;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0002d54c(&DAT_00155a34,DAT_0015de7c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d504);
    if (iVar2 == 0) {
      uVar8 = 0x14a61;
      uVar9 = 0x2d1;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar2,iVar4);
    FUN_00026bb0(iVar4);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar5 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar5,DAT_0015d500,iVar2);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar5,DAT_0015d500,iVar2,*(undefined4 *)(DAT_0015d500 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14a65;
      uVar9 = 0x2d1;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    iVar2 = FUN_0001e168(&PyType_Type,DAT_0015de00,DAT_0015d10c,iVar5);
    if (iVar2 == 0) {
      uVar8 = 0x14a6f;
      uVar9 = 0x16c;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(DAT_0015da8c,DAT_0015de00,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x14a71;
      uVar9 = 0x16c;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar2);
    FUN_00026bb0(iVar5);
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015de84 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015de80) {
      if (DAT_0015de88 == 0) {
        iVar5 = FUN_00026af0(DAT_0015de8c);
      }
      else {
        FUN_00027a8c();
        iVar5 = DAT_0015de88;
      }
    }
    else {
      iVar5 = FUN_000283f4(DAT_0015de8c,&DAT_0015de80,&DAT_0015de88);
    }
    if (iVar5 == 0) {
      uVar8 = 0x14a7c;
      uVar9 = 0x2e0;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      iVar2 = 0;
      goto LAB_00023df8;
    }
    iVar2 = PyTuple_New(1);
    if (iVar2 == 0) {
      uVar8 = 0x14a7e;
      uVar9 = 0x2e0;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    *(int *)(iVar2 + 0xc) = iVar5;
    iVar5 = FUN_0001d6f4(0,iVar2);
    if (iVar5 == 0) {
      uVar8 = 0x14a83;
      uVar9 = 0x2e0;
      iVar7 = 0;
      iVar3 = 0;
      iVar4 = 0;
      goto LAB_00023df8;
    }
    iVar4 = FUN_0001e010(iVar5,iVar2,DAT_0015de90,DAT_0015de90,DAT_0015dc60);
    if (iVar4 == 0) {
      uVar8 = 0x14a85;
      uVar9 = 0x2e0;
      iVar7 = 0;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_New();
    if (iVar1 == 0) {
      uVar8 = 0x14a8f;
      uVar9 = 0x2e1;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015de9c &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015de98) {
      if (DAT_0015dea0 == 0) {
        iVar3 = FUN_00026af0(DAT_0015dd8c);
      }
      else {
        FUN_00027a8c();
        iVar3 = DAT_0015dea0;
      }
    }
    else {
      iVar3 = FUN_000283f4(DAT_0015dd8c,&DAT_0015de98,&DAT_0015dea0);
    }
    if (iVar3 == 0) {
      uVar9 = 0x2e1;
      uVar8 = 0x14a91;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar1,DAT_0015d310,iVar3);
    if (iVar6 < 0) {
      uVar9 = 0x2e1;
      uVar8 = 0x14a93;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155a44,DAT_0015dea4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d514);
    if (iVar3 == 0) {
      uVar9 = 0x2e1;
      uVar8 = 0x14a95;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar3,iVar1);
    FUN_00026bb0(iVar1);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d31c,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d31c,iVar3,*(undefined4 *)(DAT_0015d31c + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14a99;
      uVar9 = 0x2e1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155a54,DAT_0015dea8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d51c);
    if (iVar3 == 0) {
      uVar8 = 0x14aa3;
      uVar9 = 0x375;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d33c,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d33c,iVar3,*(undefined4 *)(DAT_0015d33c + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14aa5;
      uVar9 = 0x375;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155a64,DAT_0015deac,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d520);
    if (iVar3 == 0) {
      uVar8 = 0x14aaf;
      uVar9 = 0x38a;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d0a0,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d0a0,iVar3,*(undefined4 *)(DAT_0015d0a0 + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14ab1;
      uVar9 = 0x38a;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155a74,DAT_0015deb0,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d530);
    if (iVar3 == 0) {
      uVar8 = 0x14abb;
      uVar9 = 0x38e;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d0ac,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d0ac,iVar3,*(undefined4 *)(DAT_0015d0ac + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14abd;
      uVar9 = 0x38e;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155a84,DAT_0015deb4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d53c);
    if (iVar3 == 0) {
      uVar8 = 0x14ac7;
      uVar9 = 0x3ae;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d0bc,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d0bc,iVar3,*(undefined4 *)(DAT_0015d0bc + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14ac9;
      uVar9 = 0x3ae;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155a94,DAT_0015deb8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d540);
    if (iVar3 == 0) {
      uVar8 = 0x14ad3;
      uVar9 = 0x3be;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d0c4,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d0c4,iVar3,*(undefined4 *)(DAT_0015d0c4 + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14ad5;
      uVar9 = 0x3be;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155aa4,DAT_0015debc,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d54c);
    if (iVar3 == 0) {
      uVar8 = 0x14adf;
      uVar9 = 0x3c8;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d548,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d548,iVar3,*(undefined4 *)(DAT_0015d548 + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14ae1;
      uVar9 = 0x3c8;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155ab4,DAT_0015dec0,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d550);
    if (iVar3 == 0) {
      uVar8 = 0x14aeb;
      uVar9 = 0x3cc;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d0cc,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d0cc,iVar3,*(undefined4 *)(DAT_0015d0cc + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14aed;
      uVar9 = 0x3cc;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155ac4,DAT_0015dec4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d554);
    if (iVar3 == 0) {
      uVar8 = 0x14af7;
      uVar9 = 0x3d2;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d0d4,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d0d4,iVar3,*(undefined4 *)(DAT_0015d0d4 + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14af9;
      uVar9 = 0x3d2;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155ad4,DAT_0015dec8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d570);
    if (iVar3 == 0) {
      uVar8 = 0x14b03;
      uVar9 = 0x3dc;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d56c,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d56c,iVar3,*(undefined4 *)(DAT_0015d56c + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x3dc;
      uVar8 = 0x14b05;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155ae4,DAT_0015decc,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d608);
    if (iVar3 == 0) {
      uVar8 = 0x14b0f;
      uVar9 = 0x3f2;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d604,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d604,iVar3,*(undefined4 *)(DAT_0015d604 + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x3f2;
      uVar8 = 0x14b11;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155af4,DAT_0015ded0,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d610);
    if (iVar3 == 0) {
      uVar8 = 0x14b1b;
      uVar9 = 0x470;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d134,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d134,iVar3,*(undefined4 *)(DAT_0015d134 + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x470;
      uVar8 = 0x14b1d;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = PyDict_New();
    if (iVar3 == 0) {
      uVar8 = 0x14b27;
      uVar9 = 0x48b;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_SetItem(iVar3,DAT_0015d614,&PyBool_Type);
    if (iVar1 < 0) {
      uVar8 = 0x14b29;
      uVar9 = 0x48b;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0002d54c(&DAT_00155b04,DAT_0015ded4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d61c);
    if (iVar1 == 0) {
      uVar9 = 0x48b;
      uVar8 = 0x14b2a;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar1,iVar3);
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d618,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d618,iVar1,*(undefined4 *)(DAT_0015d618 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14b2e;
      uVar9 = 0x48b;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155b14,DAT_0015ded8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d628);
    if (iVar1 == 0) {
      uVar9 = 0x49c;
      uVar8 = 0x14b38;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d624,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d624,iVar1,*(undefined4 *)(DAT_0015d624 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14b3a;
      uVar9 = 0x49c;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155b24,DAT_0015dedc,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d634);
    if (iVar1 == 0) {
      uVar8 = 0x14b44;
      uVar9 = 0x4a2;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d630,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d630,iVar1,*(undefined4 *)(DAT_0015d630 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14b46;
      uVar9 = 0x4a2;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155b34,DAT_0015dee0,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d63c);
    if (iVar1 == 0) {
      uVar8 = 0x14b50;
      uVar9 = 0x4b0;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d638,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d638,iVar1,*(undefined4 *)(DAT_0015d638 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14b52;
      uVar9 = 0x4b0;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = PyDict_New();
    iVar3 = 0;
    if (iVar1 == 0) {
      uVar8 = 0x14b5c;
      uVar9 = 0x4b5;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar1,DAT_0015d640,&PyBool_Type);
    if (iVar6 < 0) {
      uVar8 = 0x14b5e;
      uVar9 = 0x4b5;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_0002d54c(&DAT_00155b44,DAT_0015dee4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d660);
    if (iVar3 == 0) {
      uVar9 = 0x4b5;
      uVar8 = 0x14b5f;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00027c78(iVar3,DAT_0015d664);
    FUN_0001d6e8(iVar3,iVar1);
    FUN_00026bb0(iVar1);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d65c,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d65c,iVar3,*(undefined4 *)(DAT_0015d65c + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x4b5;
      uVar8 = 0x14b64;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155b54,DAT_0015dee8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d670);
    if (iVar3 == 0) {
      uVar8 = 0x14b6e;
      uVar9 = 0x4c4;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d66c,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d66c,iVar3,*(undefined4 *)(DAT_0015d66c + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x4c4;
      uVar8 = 0x14b70;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155b64,DAT_0015deec,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d67c);
    if (iVar3 == 0) {
      uVar8 = 0x14b7a;
      uVar9 = 0x4c9;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d678,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d678,iVar3,*(undefined4 *)(DAT_0015d678 + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x4c9;
      uVar8 = 0x14b7c;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155b74,DAT_0015def0,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d68c);
    if (iVar3 == 0) {
      uVar8 = 0x14b86;
      uVar9 = 0x4d2;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    FUN_00027c78(iVar3,DAT_0015d690);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d688,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d688,iVar3,*(undefined4 *)(DAT_0015d688 + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x4d2;
      uVar8 = 0x14b89;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155b84,DAT_0015def4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d698);
    if (iVar3 == 0) {
      uVar8 = 0x14b93;
      uVar9 = 0x4d8;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d694,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d694,iVar3,*(undefined4 *)(DAT_0015d694 + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x4d8;
      uVar8 = 0x14b95;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155b94,DAT_0015def8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d6b0);
    if (iVar3 == 0) {
      uVar8 = 0x14b9f;
      uVar9 = 0x4e0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    FUN_00027c78(iVar3,DAT_0015d6b4);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d6ac,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d6ac,iVar3,*(undefined4 *)(DAT_0015d6ac + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x4e0;
      uVar8 = 0x14ba2;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = PyDict_New();
    if (iVar3 == 0) {
      uVar8 = 0x14bac;
      uVar9 = 0x4ed;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_SetItem(iVar3,DAT_0015d6b8,&PyBool_Type);
    if (iVar1 < 0) {
      uVar8 = 0x14bae;
      uVar9 = 0x4ed;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_SetItem(iVar3,DAT_0015d6a0,DAT_0015defc);
    if (iVar1 < 0) {
      uVar8 = 0x14baf;
      uVar9 = 0x4ed;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_SetItem(iVar3,DAT_0015d6bc,DAT_0015df00);
    if (iVar1 < 0) {
      uVar8 = 0x14bb0;
      uVar9 = 0x4ed;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_SetItem(iVar3,DAT_0015d44c,DAT_0015df04);
    if (iVar1 < 0) {
      uVar8 = 0x14bb1;
      uVar9 = 0x4ed;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0002d54c(&DAT_00155ba4,DAT_0015df08,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d6c4);
    if (iVar1 == 0) {
      uVar8 = 0x14bb2;
      uVar9 = 0x4ed;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar6 = FUN_0001e128();
    if (iVar6 == 0) {
      uVar9 = 0x4ed;
      uVar8 = 0x14bb4;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyList_New(0);
    if (iVar6 == 0) {
      uVar9 = 0x4ed;
      uVar8 = 0x14bb5;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    **(int **)(iVar1 + 0x3c) = iVar6;
    *(code **)(iVar1 + 0x54) = FUN_00028c2c;
    FUN_0001d6e8(iVar1,iVar3);
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d6c0,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d6c0,iVar1,*(undefined4 *)(DAT_0015d6c0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14bbd;
      uVar9 = 0x4ed;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155bb4,DAT_0015df0c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d6cc);
    if (iVar1 == 0) {
      uVar8 = 0x14bc7;
      uVar9 = 0x4f8;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d6c8,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d6c8,iVar1,*(undefined4 *)(DAT_0015d6c8 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14bc9;
      uVar9 = 0x4f8;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155bc4,DAT_0015df10,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d6d8);
    if (iVar1 == 0) {
      uVar8 = 0x14bd3;
      uVar9 = 0x503;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00027c78(iVar1,DAT_0015d6dc);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d6d4,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d6d4,iVar1,*(undefined4 *)(DAT_0015d6d4 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14bd6;
      uVar9 = 0x503;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155bd4,DAT_0015df14,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d6e8);
    if (iVar1 == 0) {
      uVar8 = 0x14be0;
      uVar9 = 0x50f;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d6e4,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d6e4,iVar1,*(undefined4 *)(DAT_0015d6e4 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14be2;
      uVar9 = 0x50f;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155be4,DAT_0015df18,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d6f0);
    if (iVar1 == 0) {
      uVar8 = 0x14bec;
      uVar9 = 0x51b;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d6ec,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d6ec,iVar1,*(undefined4 *)(DAT_0015d6ec + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14bee;
      uVar9 = 0x51b;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155bf4,DAT_0015df1c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d70c);
    if (iVar1 == 0) {
      uVar8 = 0x14bf8;
      uVar9 = 0x528;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00027c78(iVar1,DAT_0015d710);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d708,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d708,iVar1,*(undefined4 *)(DAT_0015d708 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14bfb;
      uVar9 = 0x528;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015df20,DAT_0015df24);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015df20,DAT_0015df24,*(undefined4 *)(DAT_0015df20 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c05;
      uVar9 = 0x54b;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_New();
    if (iVar1 == 0) {
      uVar8 = 0x14c0e;
      uVar9 = 0x54c;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015df2c &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015df28) {
      if (DAT_0015df30 == 0) {
        iVar3 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar3 = DAT_0015df30;
      }
    }
    else {
      iVar3 = FUN_000283f4(DAT_0015ddb4,&DAT_0015df28,&DAT_0015df30);
    }
    if (iVar3 == 0) {
      uVar9 = 0x54c;
      uVar8 = 0x14c10;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar1,DAT_0015d3ac,iVar3);
    if (iVar6 < 0) {
      uVar9 = 0x54c;
      uVar8 = 0x14c12;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155c04,DAT_0015df34,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d728);
    if (iVar3 == 0) {
      uVar9 = 0x54c;
      uVar8 = 0x14c14;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar3,iVar1);
    FUN_00026bb0(iVar1);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d724,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d724,iVar3,*(undefined4 *)(DAT_0015d724 + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x54c;
      uVar8 = 0x14c18;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015df38,DAT_0015df3c);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015df38,DAT_0015df3c,*(undefined4 *)(DAT_0015df38 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c22;
      uVar9 = 0x560;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_New();
    if (iVar3 == 0) {
      uVar9 = 0x561;
      uVar8 = 0x14c2b;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015df44 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015df40) {
      if (DAT_0015df48 == 0) {
        iVar1 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar1 = DAT_0015df48;
      }
    }
    else {
      iVar1 = FUN_000283f4(DAT_0015ddb4,&DAT_0015df40,&DAT_0015df48);
    }
    if (iVar1 == 0) {
      uVar9 = 0x561;
      uVar8 = 0x14c2d;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar3,DAT_0015d3ac,iVar1);
    if (iVar6 < 0) {
      uVar9 = 0x561;
      uVar8 = 0x14c2f;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155c14,DAT_0015df4c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d738);
    if (iVar1 == 0) {
      uVar9 = 0x561;
      uVar8 = 0x14c31;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar1,iVar3);
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d734,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d734,iVar1,*(undefined4 *)(DAT_0015d734 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c35;
      uVar9 = 0x561;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015df50,DAT_0015df54);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015df50,DAT_0015df54,*(undefined4 *)(DAT_0015df50 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c3f;
      uVar9 = 0x57b;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_New();
    if (iVar1 == 0) {
      uVar8 = 0x14c48;
      uVar9 = 0x57c;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015df5c &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015df58) {
      if (DAT_0015df60 == 0) {
        iVar3 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar3 = DAT_0015df60;
      }
    }
    else {
      iVar3 = FUN_000283f4(DAT_0015ddb4,&DAT_0015df58,&DAT_0015df60);
    }
    if (iVar3 == 0) {
      uVar9 = 0x57c;
      uVar8 = 0x14c4a;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar1,DAT_0015d3ac,iVar3);
    if (iVar6 < 0) {
      uVar9 = 0x57c;
      uVar8 = 0x14c4c;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155c24,DAT_0015df64,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d780);
    if (iVar3 == 0) {
      uVar9 = 0x57c;
      uVar8 = 0x14c4e;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar3,iVar1);
    FUN_00026bb0(iVar1);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d77c,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d77c,iVar3,*(undefined4 *)(DAT_0015d77c + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x57c;
      uVar8 = 0x14c52;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015df68,DAT_0015df6c);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015df68,DAT_0015df6c,*(undefined4 *)(DAT_0015df68 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c5c;
      uVar9 = 0x5c2;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_New();
    if (iVar3 == 0) {
      uVar8 = 0x14c65;
      uVar9 = 0x5c3;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015df74 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015df70) {
      if (DAT_0015df78 == 0) {
        iVar1 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar1 = DAT_0015df78;
      }
    }
    else {
      iVar1 = FUN_000283f4(DAT_0015ddb4,&DAT_0015df70,&DAT_0015df78);
    }
    if (iVar1 == 0) {
      uVar8 = 0x14c67;
      uVar9 = 0x5c3;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar3,DAT_0015d3ac,iVar1);
    if (iVar6 < 0) {
      uVar8 = 0x14c69;
      uVar9 = 0x5c3;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155c34,DAT_0015df7c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d7a0);
    if (iVar1 == 0) {
      uVar8 = 0x14c6b;
      uVar9 = 0x5c3;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar1,iVar3);
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d79c,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d79c,iVar1,*(undefined4 *)(DAT_0015d79c + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c6f;
      uVar9 = 0x5c3;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155c44,DAT_0015df80,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d7b0);
    if (iVar1 == 0) {
      uVar9 = 0x5d1;
      uVar8 = 0x14c79;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d7ac,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d7ac,iVar1,*(undefined4 *)(DAT_0015d7ac + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c7b;
      uVar9 = 0x5d1;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155c54,DAT_0015df84,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d7b8);
    if (iVar1 == 0) {
      uVar8 = 0x14c85;
      uVar9 = 0x5d6;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d7b4,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d7b4,iVar1,*(undefined4 *)(DAT_0015d7b4 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c87;
      uVar9 = 0x5d6;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015df88,DAT_0015df8c);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015df88,DAT_0015df8c,*(undefined4 *)(DAT_0015df88 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c91;
      uVar9 = 0x5d9;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0002d54c(&DAT_00155c64,DAT_0015df90,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d7e4);
    if (iVar1 == 0) {
      uVar9 = 0x5da;
      uVar8 = 0x14c9a;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d7e0,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d7e0,iVar1,*(undefined4 *)(DAT_0015d7e0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14c9c;
      uVar9 = 0x5da;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015df94,DAT_0015df98);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015df94,DAT_0015df98,*(undefined4 *)(DAT_0015df94 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14ca6;
      uVar9 = 0x620;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0002d54c(&DAT_00155c74,DAT_0015df9c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d80c);
    if (iVar1 == 0) {
      uVar9 = 0x621;
      uVar8 = 0x14caf;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d808,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d808,iVar1,*(undefined4 *)(DAT_0015d808 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14cb1;
      uVar9 = 0x621;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015dfa0,DAT_0015dfa4);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015dfa0,DAT_0015dfa4,*(undefined4 *)(DAT_0015dfa0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14cbb;
      uVar9 = 0x690;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_New();
    if (iVar1 == 0) {
      uVar8 = 0x14cc4;
      uVar9 = 0x691;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015dfac &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015dfa8) {
      if (DAT_0015dfb0 == 0) {
        iVar3 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar3 = DAT_0015dfb0;
      }
    }
    else {
      iVar3 = FUN_000283f4(DAT_0015ddb4,&DAT_0015dfa8,&DAT_0015dfb0);
    }
    if (iVar3 == 0) {
      uVar9 = 0x691;
      uVar8 = 0x14cc6;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar1,DAT_0015d3ac,iVar3);
    if (iVar6 < 0) {
      uVar9 = 0x691;
      uVar8 = 0x14cc8;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155c84,DAT_0015dfb4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d824);
    if (iVar3 == 0) {
      uVar9 = 0x691;
      uVar8 = 0x14cca;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar3,iVar1);
    FUN_00026bb0(iVar1);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d820,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d820,iVar3,*(undefined4 *)(DAT_0015d820 + 0xc));
    }
    if (iVar1 < 0) {
      uVar9 = 0x691;
      uVar8 = 0x14cce;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015dfb8,DAT_0015dfbc);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015dfb8,DAT_0015dfbc,*(undefined4 *)(DAT_0015dfb8 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14cd8;
      uVar9 = 0x6be;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_New();
    if (iVar3 == 0) {
      uVar8 = 0x14ce1;
      uVar9 = 0x6bf;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015dfc4 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015dfc0) {
      if (DAT_0015dfc8 == 0) {
        iVar1 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar1 = DAT_0015dfc8;
      }
    }
    else {
      iVar1 = FUN_000283f4(DAT_0015ddb4,&DAT_0015dfc0,&DAT_0015dfc8);
    }
    if (iVar1 == 0) {
      uVar8 = 0x14ce3;
      uVar9 = 0x6bf;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar3,DAT_0015d3ac,iVar1);
    if (iVar6 < 0) {
      uVar8 = 0x14ce5;
      uVar9 = 0x6bf;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155c94,DAT_0015dfcc,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d89c);
    if (iVar1 == 0) {
      uVar8 = 0x14ce7;
      uVar9 = 0x6bf;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar1,iVar3);
    FUN_00026bb0(iVar3);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d898,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d898,iVar1,*(undefined4 *)(DAT_0015d898 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14ceb;
      uVar9 = 0x6bf;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015dfd0,DAT_0015dfd4);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015dfd0,DAT_0015dfd4,*(undefined4 *)(DAT_0015dfd0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14cf5;
      uVar9 = 0x7c5;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0002d54c(&DAT_00155ca4,DAT_0015dfd8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d8a4);
    if (iVar1 == 0) {
      uVar9 = 0x7c6;
      uVar8 = 0x14cfe;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d8a0,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d8a0,iVar1,*(undefined4 *)(DAT_0015d8a0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d00;
      uVar9 = 0x7c6;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155cb4,DAT_0015dfdc,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d8ac);
    if (iVar1 == 0) {
      uVar8 = 0x14d0a;
      uVar9 = 0x7ce;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d8a8,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d8a8,iVar1,*(undefined4 *)(DAT_0015d8a8 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d0c;
      uVar9 = 0x7ce;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015dfe0,DAT_0015dfe4);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015dfe0,DAT_0015dfe4,*(undefined4 *)(DAT_0015dfe0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d16;
      uVar9 = 0x7d8;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = FUN_0002d54c(&DAT_00155cc4,DAT_0015dfe8,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d8b4);
    if (iVar1 == 0) {
      uVar9 = 0x7d9;
      uVar8 = 0x14d1f;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d8b0,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d8b0,iVar1,*(undefined4 *)(DAT_0015d8b0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d21;
      uVar9 = 0x7d9;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155cd4,DAT_0015dfec,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d8d4);
    if (iVar1 == 0) {
      uVar8 = 0x14d2b;
      uVar9 = 0x7df;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d8d0,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d8d0,iVar1,*(undefined4 *)(DAT_0015d8d0 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d2d;
      uVar9 = 0x7df;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155ce4,DAT_0015dff0,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d8ec);
    if (iVar1 == 0) {
      uVar8 = 0x14d37;
      uVar9 = 0x7fc;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d078,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d078,iVar1,*(undefined4 *)(DAT_0015d078 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d39;
      uVar9 = 0x7fc;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar1 = FUN_0002d54c(&DAT_00155cf4,DAT_0015dff4,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d8fc);
    if (iVar1 == 0) {
      uVar8 = 0x14d43;
      uVar9 = 0x812;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015d070,iVar1);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d070,iVar1,*(undefined4 *)(DAT_0015d070 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d45;
      uVar9 = 0x812;
      iVar3 = 0;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar1);
    iVar3 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar3 == 0) {
      iVar3 = PyObject_SetItem(iVar4,DAT_0015dff8,DAT_0015df3c);
    }
    else {
      iVar3 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015dff8,DAT_0015df3c,*(undefined4 *)(DAT_0015dff8 + 0xc));
    }
    if (iVar3 < 0) {
      uVar8 = 0x14d4f;
      uVar9 = 0x82c;
      iVar3 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_New();
    if (iVar1 == 0) {
      uVar8 = 0x14d58;
      uVar9 = 0x82d;
      iVar3 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e004 &&
        *(int *)(DAT_0015da8c + 0x10) == DAT_0015e000) {
      if (DAT_0015e008 == 0) {
        iVar3 = FUN_00026af0(DAT_0015ddb4);
      }
      else {
        FUN_00027a8c();
        iVar3 = DAT_0015e008;
      }
    }
    else {
      iVar3 = FUN_000283f4(DAT_0015ddb4,&DAT_0015e000,&DAT_0015e008);
    }
    if (iVar3 == 0) {
      uVar9 = 0x82d;
      uVar8 = 0x14d5a;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    iVar6 = PyDict_SetItem(iVar1,DAT_0015d3ac,iVar3);
    if (iVar6 < 0) {
      uVar9 = 0x82d;
      uVar8 = 0x14d5c;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0002d54c(&DAT_00155d04,DAT_0015e00c,0,DAT_0015dc60,DAT_0015da8c,DAT_0015d944);
    if (iVar3 == 0) {
      uVar9 = 0x82d;
      uVar8 = 0x14d5e;
      iVar7 = iVar1;
      goto LAB_00023df8;
    }
    FUN_0001d6e8(iVar3,iVar1);
    FUN_00026bb0(iVar1);
    iVar1 = FUN_00027688(*(undefined4 *)(iVar4 + 4),&PyDict_Type);
    if (iVar1 == 0) {
      iVar1 = PyObject_SetItem(iVar4,DAT_0015d940,iVar3);
    }
    else {
      iVar1 = _PyDict_SetItem_KnownHash
                        (iVar4,DAT_0015d940,iVar3,*(undefined4 *)(DAT_0015d940 + 0xc));
    }
    if (iVar1 < 0) {
      uVar8 = 0x14d62;
      uVar9 = 0x82d;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    iVar3 = FUN_0001e168(iVar5,DAT_0015de90,iVar2,iVar4);
    if (iVar3 == 0) {
      uVar8 = 0x14d6c;
      uVar9 = 0x2e0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar1 = PyDict_SetItem(DAT_0015da8c,DAT_0015de90,iVar3);
    if (iVar1 < 0) {
      uVar8 = 0x14d6e;
      uVar9 = 0x2e0;
      goto LAB_00023df8;
    }
    FUN_00026bb0(iVar3);
    FUN_00026bb0(iVar4);
    FUN_00026bb0(iVar5);
    FUN_00026bb0(iVar2);
    iVar2 = PyDict_New();
    if (iVar2 == 0) {
      uVar8 = 0x14d79;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      iVar7 = 0;
      goto LAB_00023df8;
    }
    iVar3 = PyDict_SetItem(DAT_0015da8c,DAT_0015e010,iVar2);
    if (iVar3 < 0) {
      uVar8 = 0x14d7b;
      uVar9 = 1;
      iVar3 = 0;
      iVar4 = 0;
      iVar5 = 0;
      goto LAB_00023df8;
    }
  }
  FUN_00026bb0(iVar2);
LAB_00023e84:
  return -(uint)(DAT_0015cbf8 == 0);
}

