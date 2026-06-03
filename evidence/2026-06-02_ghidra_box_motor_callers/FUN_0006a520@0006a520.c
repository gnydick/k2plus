/* FUN_0006a520 @ 0006a520 (depth 0) */

undefined * FUN_0006a520(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined *puVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  
  if (*(int *)(DAT_001f84b4 + 0x14) == iRam001f9294 && *(int *)(DAT_001f84b4 + 0x10) == iRam001f9290
     ) {
    if (iRam001f9298 == 0) {
      iVar2 = FUN_0003a2cc(DAT_001f8654);
    }
    else {
      FUN_0003ba90();
      iVar2 = iRam001f9298;
    }
  }
  else {
    iVar2 = FUN_0003bdf4(DAT_001f8654,0x1f9290,0x1f9298,iRam001f9294,param_2,param_2,param_3);
  }
  if (iVar2 == 0) {
    uVar10 = 0x151c5;
    iVar1 = 0;
code_r0x0006a010:
    iVar3 = 0;
    uVar11 = 0xab0;
    iVar8 = iVar3;
    iVar4 = iVar3;
    iVar9 = iVar3;
    iVar5 = iVar3;
  }
  else {
    iVar1 = FUN_0003a2b4(iVar2,DAT_001f8f74);
    if (iVar1 == 0) {
      uVar10 = 0x151c7;
      goto code_r0x0006a010;
    }
    FUN_0003a434(iVar2);
    puVar6 = &PyMethod_Type;
    iVar2 = FUN_0003b514(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
    if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
      iVar2 = 0;
      iVar3 = FUN_0004b3f4(iVar1,uRam001f929c);
    }
    else {
      iVar8 = *(int *)(iVar1 + 8);
      FUN_0003ba90(iVar2);
      FUN_0003ba90(iVar8);
      FUN_0003a434(iVar1);
      iVar3 = FUN_0004b2c8(iVar8,iVar2,uRam001f929c);
      iVar1 = iVar8;
    }
    FUN_0003af90(iVar2);
    if (iVar3 == 0) {
      uVar10 = 0x151d6;
      iVar2 = 0;
      goto code_r0x0006a010;
    }
    FUN_0003a434(iVar1);
    FUN_0003a434(iVar3);
    iVar2 = FUN_0003a2b4(param_2,DAT_001f7618);
    if (iVar2 == 0) {
      uVar10 = 0x151e2;
      iVar3 = 0;
      iVar1 = 0;
      iVar8 = 0;
      iVar4 = 0;
code_r0x0006a0b4:
      uVar11 = 0xab1;
      iVar9 = iVar4;
      iVar5 = iVar4;
    }
    else {
      iVar8 = FUN_0003a2b4(iVar2,DAT_001f92a0);
      if (iVar8 == 0) {
        uVar10 = 0x151e4;
        iVar3 = 0;
        iVar1 = 0;
        iVar4 = 0;
        goto code_r0x0006a0b4;
      }
      FUN_0003a434(iVar2);
      iVar2 = FUN_0003b514(*(undefined4 *)(iVar8 + 4),puVar6);
      if ((iVar2 == 0) || (iVar2 = *(int *)(iVar8 + 0xc), iVar2 == 0)) {
        iVar2 = 0;
        iVar1 = FUN_0004b3f4(iVar8,DAT_001f92a4);
      }
      else {
        iVar3 = *(int *)(iVar8 + 8);
        FUN_0003ba90(iVar2);
        FUN_0003ba90(iVar3);
        FUN_0003a434(iVar8);
        iVar1 = FUN_0004b2c8(iVar3,iVar2,DAT_001f92a4);
        iVar8 = iVar3;
      }
      FUN_0003af90(iVar2);
      if (iVar1 == 0) {
        uVar10 = 0x151f3;
        iVar3 = 0;
        iVar2 = 0;
        iVar4 = 0;
        goto code_r0x0006a0b4;
      }
      FUN_0003a434(iVar8);
      iVar8 = FUN_0003a2b4(iVar1,DAT_001f92a8);
      if (iVar8 == 0) {
        uVar10 = 0x151f6;
        iVar3 = 0;
        iVar2 = 0;
        iVar4 = 0;
        goto code_r0x0006a0b4;
      }
      FUN_0003a434(iVar1);
      iVar2 = FUN_0003b514(*(undefined4 *)(iVar8 + 4),puVar6);
      if ((iVar2 == 0) || (iVar2 = *(int *)(iVar8 + 0xc), iVar2 == 0)) {
        iVar2 = 0;
        iVar3 = FUN_0004b3f4(iVar8,DAT_001f92ac);
      }
      else {
        iVar1 = *(int *)(iVar8 + 8);
        FUN_0003ba90(iVar2);
        FUN_0003ba90(iVar1);
        FUN_0003a434(iVar8);
        iVar3 = FUN_0004b2c8(iVar1,iVar2,DAT_001f92ac);
        iVar8 = iVar1;
      }
      FUN_0003af90(iVar2);
      if (iVar3 == 0) {
        uVar10 = 0x15205;
        iVar1 = 0;
        iVar2 = 0;
        iVar4 = 0;
        goto code_r0x0006a0b4;
      }
      FUN_0003a434(iVar8);
      iVar4 = FUN_0003e638(iVar3,DAT_001f7494,10,0);
      if (iVar4 == 0) {
        uVar10 = 0x15208;
        iVar1 = 0;
        iVar2 = 0;
        iVar8 = 0;
        goto code_r0x0006a0b4;
      }
      FUN_0003a434(iVar3);
      iVar8 = FUN_0003a2b4(param_2,DAT_001f8f30);
      if (iVar8 == 0) {
        uVar10 = 0x15215;
        iVar3 = 0;
        iVar1 = 0;
code_r0x0006a160:
        uVar11 = 0xab2;
        iVar2 = iVar1;
        iVar9 = iVar1;
        iVar5 = iVar1;
      }
      else {
        iVar3 = FUN_0003a2b4(iVar8,DAT_001f72d8);
        if (iVar3 == 0) {
          uVar10 = 0x15217;
          iVar1 = 0;
          goto code_r0x0006a160;
        }
        FUN_0003a434(iVar8);
        iVar5 = FUN_0003e638(iVar3,DAT_001f7494,10,0);
        if (iVar5 == 0) {
          uVar10 = 0x1521a;
          iVar8 = 0;
          iVar1 = iVar5;
          goto code_r0x0006a160;
        }
        FUN_0003a434(iVar3);
        iVar3 = FUN_0003a2b4(param_2,DAT_001f754c);
        if (iVar3 == 0) {
          uVar10 = 0x15227;
          iVar1 = 0;
code_r0x0006a1ac:
          iVar2 = 0;
          uVar11 = 0xab3;
          iVar8 = iVar2;
          iVar9 = iVar2;
        }
        else {
          iVar1 = FUN_0003a2b4(iVar3,DAT_001f8f48);
          if (iVar1 == 0) {
            uVar10 = 0x15229;
            goto code_r0x0006a1ac;
          }
          FUN_0003a434(iVar3);
          iVar2 = FUN_0003b514(*(undefined4 *)(iVar1 + 4),puVar6);
          if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
            iVar2 = 0;
            iVar3 = FUN_0004b3f4(iVar1,uRam001f92b0);
          }
          else {
            iVar8 = *(int *)(iVar1 + 8);
            FUN_0003ba90(iVar2);
            FUN_0003ba90(iVar8);
            FUN_0003a434(iVar1);
            iVar3 = FUN_0004b2c8(iVar8,iVar2,uRam001f92b0);
            iVar1 = iVar8;
          }
          FUN_0003af90(iVar2);
          if (iVar3 == 0) {
            uVar10 = 0x15238;
            iVar3 = 0;
            goto code_r0x0006a1ac;
          }
          FUN_0003a434(iVar1);
          FUN_0003a434(iVar3);
          iVar1 = FUN_0003a2b4(param_2,DAT_001f754c);
          if (iVar1 == 0) {
            uVar10 = 0x15244;
            iVar3 = 0;
            iVar2 = 0;
code_r0x0006a1f0:
            uVar11 = 0xab4;
            iVar8 = 0;
            iVar9 = 0;
          }
          else {
            iVar3 = FUN_0003a2b4(iVar1,DAT_001f8f48);
            if (iVar3 == 0) {
              uVar10 = 0x15246;
              iVar2 = 0;
              goto code_r0x0006a1f0;
            }
            FUN_0003a434(iVar1);
            iVar1 = FUN_0003a2b4(param_2,DAT_001f8f30);
            if (iVar1 == 0) {
              uVar10 = 0x15249;
              iVar2 = 0;
              goto code_r0x0006a1f0;
            }
            iVar2 = FUN_0003a2b4(iVar1,DAT_001f7288);
            if (iVar2 == 0) {
              uVar10 = 0x1524b;
              goto code_r0x0006a1f0;
            }
            FUN_0003a434(iVar1);
            iVar1 = PyTuple_New(3);
            if (iVar1 == 0) {
              uVar10 = 0x1524e;
              goto code_r0x0006a1f0;
            }
            FUN_0003ba90(iVar4);
            *(int *)(iVar1 + 0xc) = iVar4;
            FUN_0003ba90(iVar5);
            uVar10 = DAT_001f92b4;
            *(int *)(iVar1 + 0x10) = iVar5;
            *(int *)(iVar1 + 0x14) = iVar2;
            iVar2 = PyUnicode_Format(uVar10,iVar1);
            if (iVar2 == 0) {
              uVar10 = 0x15259;
              iVar2 = 0;
              goto code_r0x0006a1f0;
            }
            FUN_0003a434(iVar1);
            iVar1 = FUN_0003b514(*(undefined4 *)(iVar3 + 4),puVar6);
            if ((iVar1 == 0) || (iVar1 = *(int *)(iVar3 + 0xc), iVar1 == 0)) {
              iVar1 = 0;
              iVar8 = FUN_0004b3f4(iVar3,iVar2);
            }
            else {
              iVar9 = *(int *)(iVar3 + 8);
              FUN_0003ba90(iVar1);
              FUN_0003ba90(iVar9);
              FUN_0003a434(iVar3);
              iVar8 = FUN_0004b2c8(iVar9,iVar1,iVar2);
              iVar3 = iVar9;
            }
            FUN_0003af90(iVar1);
            FUN_0003a434(iVar2);
            if (iVar8 == 0) {
              uVar10 = 0x15269;
              iVar1 = 0;
              iVar2 = 0;
              goto code_r0x0006a1f0;
            }
            FUN_0003a434(iVar3);
            FUN_0003a434(iVar8);
            iVar3 = FUN_0003a2b4(param_2,DAT_001f754c);
            if (iVar3 == 0) {
              uVar10 = 0x15275;
              iVar1 = 0;
              iVar2 = 0;
              iVar9 = 0;
code_r0x0006a278:
              uVar11 = 0xab5;
              iVar8 = 0;
            }
            else {
              puVar7 = &DAT_001f9088;
              iVar2 = FUN_0003a2b4(iVar3,DAT_001f8f48);
              if (iVar2 == 0) {
                uVar10 = 0x15277;
                iVar1 = 0;
                iVar9 = 0;
                goto code_r0x0006a278;
              }
              FUN_0003a434(iVar3);
              iVar3 = PyNumber_TrueDivide(iVar5,DAT_001f7420);
              if (iVar3 == 0) {
                uVar10 = 0x1527a;
                iVar1 = 0;
                iVar9 = 0;
                goto code_r0x0006a278;
              }
              iVar1 = FUN_0003a2b4(param_2,puVar7[-0x56]);
              if (iVar1 == 0) {
                uVar10 = 0x1527c;
                iVar9 = 0;
                goto code_r0x0006a278;
              }
              iVar9 = FUN_0003a2b4(iVar1,DAT_001f7288);
              if (iVar9 == 0) {
                uVar10 = 0x1527e;
                goto code_r0x0006a278;
              }
              FUN_0003a434(iVar1);
              iVar1 = PyTuple_New(3);
              if (iVar1 == 0) {
                uVar10 = 0x15281;
                goto code_r0x0006a278;
              }
              FUN_0003ba90(iVar4);
              *(int *)(iVar1 + 0xc) = iVar4;
              *(int *)(iVar1 + 0x10) = iVar3;
              *(int *)(iVar1 + 0x14) = iVar9;
              iVar3 = PyUnicode_Format(puVar7[0x8b],iVar1);
              if (iVar3 == 0) {
                uVar10 = 0x1528c;
                iVar3 = 0;
                iVar9 = 0;
                goto code_r0x0006a278;
              }
              FUN_0003a434(iVar1);
              puVar6 = &PyMethod_Type;
              iVar1 = FUN_0003b514(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
              if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
                iVar1 = 0;
                iVar8 = FUN_0004b3f4(iVar2,iVar3);
              }
              else {
                iVar9 = *(int *)(iVar2 + 8);
                FUN_0003ba90(iVar1);
                FUN_0003ba90(iVar9);
                FUN_0003a434(iVar2);
                iVar8 = FUN_0004b2c8(iVar9,iVar1,iVar3);
                iVar2 = iVar9;
              }
              FUN_0003af90(iVar1);
              FUN_0003a434(iVar3);
              if (iVar8 == 0) {
                uVar10 = 0x1529c;
                iVar3 = 0;
                iVar1 = 0;
                iVar9 = 0;
                goto code_r0x0006a278;
              }
              FUN_0003a434(iVar2);
              FUN_0003a434(iVar8);
              iVar2 = FUN_0003a2b4(param_2,DAT_001f754c);
              if (iVar2 == 0) {
                uVar10 = 0x152a8;
                iVar1 = 0;
                iVar9 = 0;
code_r0x0006a308:
                iVar3 = 0;
                uVar11 = 0xab6;
                iVar8 = iVar3;
              }
              else {
                iVar9 = FUN_0003a2b4(iVar2,DAT_001f8f48);
                if (iVar9 == 0) {
                  uVar10 = 0x152aa;
                  iVar1 = 0;
                  goto code_r0x0006a308;
                }
                FUN_0003a434(iVar2);
                iVar2 = FUN_0003a2b4(param_2,DAT_001f8f30);
                if (iVar2 == 0) {
                  uVar10 = 0x152ad;
                  iVar1 = 0;
                  goto code_r0x0006a308;
                }
                iVar1 = FUN_0003a2b4(iVar2,DAT_001f7288);
                if (iVar1 == 0) {
                  uVar10 = 0x152af;
                  goto code_r0x0006a308;
                }
                FUN_0003a434(iVar2);
                iVar2 = PyTuple_New(3);
                if (iVar2 == 0) {
                  uVar10 = 0x152b2;
                  goto code_r0x0006a308;
                }
                FUN_0003ba90(iVar4);
                *(int *)(iVar2 + 0xc) = iVar4;
                FUN_0003ba90(iVar5);
                *(int *)(iVar2 + 0x14) = iVar1;
                *(int *)(iVar2 + 0x10) = iVar5;
                iVar1 = PyUnicode_Format(DAT_001f92b4,iVar2);
                if (iVar1 == 0) {
                  uVar10 = 0x152bd;
                  iVar1 = 0;
                  goto code_r0x0006a308;
                }
                FUN_0003a434(iVar2);
                iVar2 = FUN_0003b514(*(undefined4 *)(iVar9 + 4),puVar6);
                if ((iVar2 == 0) || (iVar2 = *(int *)(iVar9 + 0xc), iVar2 == 0)) {
                  iVar2 = 0;
                  iVar3 = FUN_0004b3f4(iVar9,iVar1);
                }
                else {
                  iVar8 = *(int *)(iVar9 + 8);
                  FUN_0003ba90(iVar2);
                  FUN_0003ba90(iVar8);
                  FUN_0003a434(iVar9);
                  iVar3 = FUN_0004b2c8(iVar8,iVar2,iVar1);
                  iVar9 = iVar8;
                }
                FUN_0003af90(iVar2);
                FUN_0003a434(iVar1);
                if (iVar3 == 0) {
                  uVar10 = 0x152cd;
                  iVar1 = 0;
                  iVar2 = 0;
                  goto code_r0x0006a308;
                }
                FUN_0003a434(iVar9);
                FUN_0003a434(iVar3);
                iVar9 = FUN_0003a2b4(param_2,DAT_001f754c);
                if (iVar9 == 0) {
                  uVar10 = 0x152d9;
                  iVar1 = 0;
code_r0x0006a390:
                  iVar3 = 0;
                  uVar11 = 0xab7;
                  iVar2 = iVar3;
                  iVar8 = iVar3;
                }
                else {
                  iVar1 = FUN_0003a2b4(iVar9,DAT_001f8f48);
                  if (iVar1 == 0) {
                    uVar10 = 0x152db;
                    goto code_r0x0006a390;
                  }
                  FUN_0003a434(iVar9);
                  iVar2 = FUN_0003b514(*(undefined4 *)(iVar1 + 4),puVar6);
                  if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
                    iVar2 = 0;
                    iVar3 = FUN_0004b3f4(iVar1,uRam001f8fa4);
                  }
                  else {
                    iVar8 = *(int *)(iVar1 + 8);
                    FUN_0003ba90(iVar2);
                    FUN_0003ba90(iVar8);
                    FUN_0003a434(iVar1);
                    iVar3 = FUN_0004b2c8(iVar8,iVar2,uRam001f8fa4);
                    iVar1 = iVar8;
                  }
                  FUN_0003af90(iVar2);
                  if (iVar3 == 0) {
                    uVar10 = 0x152ea;
                    iVar9 = 0;
                    goto code_r0x0006a390;
                  }
                  FUN_0003a434(iVar1);
                  FUN_0003a434(iVar3);
                  iVar1 = FUN_0003a2b4(param_2,DAT_001f754c);
                  if (iVar1 == 0) {
                    uVar10 = 0x152f6;
                    iVar9 = 0;
                  }
                  else {
                    iVar9 = FUN_0003a2b4(iVar1,DAT_001f8f48);
                    if (iVar9 == 0) {
                      uVar10 = 0x152f8;
                    }
                    else {
                      FUN_0003a434(iVar1);
                      iVar2 = FUN_0003b514(*(undefined4 *)(iVar9 + 4),puVar6);
                      if ((iVar2 == 0) || (iVar2 = *(int *)(iVar9 + 0xc), iVar2 == 0)) {
                        iVar2 = 0;
                        iVar1 = FUN_0004b3f4(iVar9,DAT_001f8f4c);
                      }
                      else {
                        iVar3 = *(int *)(iVar9 + 8);
                        FUN_0003ba90(iVar2);
                        FUN_0003ba90(iVar3);
                        FUN_0003a434(iVar9);
                        iVar1 = FUN_0004b2c8(iVar3,iVar2,DAT_001f8f4c);
                        iVar9 = iVar3;
                      }
                      FUN_0003af90(iVar2);
                      if (iVar1 != 0) {
                        FUN_0003a434(iVar9);
                        FUN_0003a434(iVar1);
                        puVar6 = &_Py_NoneStruct;
                        FUN_0003ba90(&_Py_NoneStruct);
                        goto code_r0x00069e94;
                      }
                      uVar10 = 0x15307;
                      iVar1 = 0;
                    }
                  }
                  iVar3 = 0;
                  uVar11 = 0xab8;
                  iVar2 = iVar3;
                  iVar8 = iVar3;
                }
              }
            }
          }
        }
      }
    }
  }
  puVar6 = (undefined *)0x0;
  FUN_0003af90(iVar3);
  FUN_0003af90(iVar2);
  FUN_0003af90(iVar1);
  FUN_0003af90(iVar8);
  FUN_0003af90(iVar9);
  FUN_0003cfc4("extras.box_wrapper.BoxAction.make_material_loose",uVar10,uVar11,
               "klippy/extras/box_wrapper.py");
code_r0x00069e94:
  FUN_0003af90(iVar4);
  FUN_0003af90(iVar5);
  return puVar6;
}

