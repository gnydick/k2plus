/* FUN_000aa7e4 @ 000aa7e4 (depth 2) */

undefined * FUN_000aa7e4(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined **ppuVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  ppuVar5 = &__DT_PLTGOT;
  iVar1 = FUN_00026ad8(param_2,DAT_0015e098,param_3,&__DT_PLTGOT,param_2,&__DT_PLTGOT,param_3);
  if (iVar1 == 0) {
    uVar9 = 0x48a1;
    iVar2 = 0;
    iVar3 = 0;
code_r0x000aa3a8:
    uVar10 = 0x19e;
    iVar7 = iVar3;
    iVar8 = iVar3;
    iVar4 = iVar3;
  }
  else {
    iVar2 = FUN_00026ad8(iVar1,DAT_0015e108);
    if (iVar2 == 0) {
      uVar9 = 0x48a3;
      iVar3 = 0;
      goto code_r0x000aa3a8;
    }
    FUN_00026bb0(iVar1);
    puVar6 = ppuVar5[0x93];
    iVar1 = FUN_00027688(*(undefined4 *)(iVar2 + 4),puVar6);
    if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
      iVar1 = 0;
      iVar3 = FUN_00030290(iVar2,DAT_0015dd04);
    }
    else {
      iVar7 = *(int *)(iVar2 + 8);
      FUN_00027a8c(iVar1);
      FUN_00027a8c(iVar7);
      FUN_00026bb0(iVar2);
      iVar3 = FUN_00030164(iVar7,iVar1,DAT_0015dd04);
      iVar2 = iVar7;
    }
    FUN_00027104(iVar1);
    if (iVar3 == 0) {
      uVar9 = 0x48b2;
      iVar1 = 0;
      goto code_r0x000aa3a8;
    }
    FUN_00026bb0(iVar2);
    iVar1 = FUN_000265b0(param_2,DAT_0015dd04,iVar3);
    if (iVar1 < 0) {
      uVar9 = 0x48b5;
      uVar10 = 0x19e;
      iVar2 = 0;
      iVar1 = 0;
      iVar7 = 0;
      iVar8 = 0;
      iVar4 = 0;
      goto code_r0x000aa3ac;
    }
    FUN_00026bb0(iVar3);
    iVar2 = FUN_00026ad8(param_2,DAT_0015e098);
    if (iVar2 == 0) {
      uVar9 = 0x48bf;
      iVar1 = 0;
      iVar3 = 0;
code_r0x000aa460:
      uVar10 = 0x19f;
      iVar7 = iVar3;
      iVar8 = iVar3;
      iVar4 = iVar3;
    }
    else {
      iVar1 = FUN_00026ad8(iVar2,DAT_0015e108);
      if (iVar1 == 0) {
        uVar9 = 0x48c1;
        iVar3 = 0;
        goto code_r0x000aa460;
      }
      FUN_00026bb0(iVar2);
      iVar2 = FUN_00027688(*(undefined4 *)(iVar1 + 4),puVar6);
      if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
        iVar2 = 0;
        iVar4 = FUN_00030290(iVar1,DAT_0015e10c);
      }
      else {
        iVar3 = *(int *)(iVar1 + 8);
        FUN_00027a8c(iVar2);
        FUN_00027a8c(iVar3);
        FUN_00026bb0(iVar1);
        iVar4 = FUN_00030164(iVar3,iVar2,DAT_0015e10c);
        iVar1 = iVar3;
      }
      FUN_00027104(iVar2);
      if (iVar4 == 0) {
        uVar9 = 0x48d0;
        iVar2 = 0;
        iVar3 = iVar4;
        goto code_r0x000aa460;
      }
      FUN_00026bb0(iVar1);
      iVar3 = FUN_00026ad8(param_2,DAT_0015ea44);
      if (iVar3 == 0) {
        uVar9 = 0x48dd;
        iVar1 = 0;
        iVar2 = 0;
        iVar7 = 0;
code_r0x000aa4ac:
        uVar10 = 0x1a0;
        iVar8 = 0;
      }
      else {
        iVar2 = FUN_00026ad8(iVar4,DAT_0015e110);
        if (iVar2 == 0) {
          uVar9 = 0x48df;
          iVar1 = 0;
          iVar7 = 0;
          goto code_r0x000aa4ac;
        }
        iVar7 = FUN_00026ad8(iVar2,DAT_0015d3ec);
        if (iVar7 == 0) {
          uVar9 = 0x48e1;
          iVar1 = 0;
          goto code_r0x000aa4ac;
        }
        FUN_00026bb0(iVar2);
        iVar2 = FUN_00026ad8(iVar7,DAT_0015ea48);
        if (iVar2 == 0) {
          uVar9 = 0x48e4;
          iVar1 = 0;
          goto code_r0x000aa4ac;
        }
        FUN_00026bb0(iVar7);
        iVar1 = FUN_00027688(*(undefined4 *)(iVar2 + 4),puVar6);
        if ((iVar1 == 0) || (iVar7 = *(int *)(iVar2 + 0xc), iVar7 == 0)) {
          iVar7 = 0;
          iVar1 = FUN_0004adcc(iVar2);
        }
        else {
          iVar8 = *(int *)(iVar2 + 8);
          FUN_00027a8c(iVar7);
          FUN_00027a8c(iVar8);
          FUN_00026bb0(iVar2);
          iVar1 = FUN_00030290(iVar8,iVar7);
          iVar2 = iVar8;
        }
        FUN_00027104(iVar7);
        if (iVar1 == 0) {
          uVar9 = 0x48f3;
          iVar7 = 0;
          goto code_r0x000aa4ac;
        }
        FUN_00026bb0(iVar2);
        iVar2 = PyNumber_Multiply(iVar3,iVar1);
        if (iVar2 == 0) {
          uVar9 = 0x48f6;
          iVar7 = 0;
          goto code_r0x000aa4ac;
        }
        FUN_00026bb0(iVar3);
        FUN_00026bb0(iVar1);
        iVar1 = FUN_000265b0(param_2,DAT_0015e134,iVar2);
        if (iVar1 < 0) {
          uVar9 = 0x48fa;
          uVar10 = 0x1a0;
code_r0x000aa510:
          iVar1 = 0;
          iVar3 = 0;
          iVar7 = 0;
          iVar8 = 0;
          goto code_r0x000aa3ac;
        }
        FUN_00026bb0(iVar2);
        iVar1 = FUN_00026ad8(iVar4,DAT_0015e110);
        if (iVar1 == 0) {
          uVar9 = 0x4904;
          iVar3 = 0;
          iVar2 = 0;
code_r0x000aa538:
          uVar10 = 0x1a1;
          iVar7 = iVar2;
          iVar8 = iVar2;
        }
        else {
          iVar3 = FUN_00026ad8(iVar1,DAT_0015d3ec);
          if (iVar3 == 0) {
            uVar9 = 0x4906;
            iVar2 = 0;
            goto code_r0x000aa538;
          }
          FUN_00026bb0(iVar1);
          iVar1 = FUN_00026ad8(iVar3,DAT_0015ea4c);
          if (iVar1 == 0) {
            uVar9 = 0x4909;
            iVar2 = 0;
            goto code_r0x000aa538;
          }
          FUN_00026bb0(iVar3);
          iVar2 = FUN_00027688(*(undefined4 *)(iVar1 + 4),puVar6);
          if ((iVar2 == 0) || (iVar3 = *(int *)(iVar1 + 0xc), iVar3 == 0)) {
            iVar3 = 0;
            iVar2 = FUN_0004adcc(iVar1);
          }
          else {
            iVar7 = *(int *)(iVar1 + 8);
            FUN_00027a8c(iVar3);
            FUN_00027a8c(iVar7);
            FUN_00026bb0(iVar1);
            iVar2 = FUN_00030290(iVar7,iVar3);
            iVar1 = iVar7;
          }
          FUN_00027104(iVar3);
          if (iVar2 == 0) {
            uVar9 = 0x4918;
            iVar3 = 0;
            goto code_r0x000aa538;
          }
          FUN_00026bb0(iVar1);
          iVar1 = FUN_000265b0(param_2,uRam0015ea50,iVar2);
          if (iVar1 < 0) {
            uVar9 = 0x491b;
            uVar10 = 0x1a1;
            goto code_r0x000aa510;
          }
          FUN_00026bb0(iVar2);
          iVar1 = FUN_00026ad8(param_2,DAT_0015dcfc);
          if (iVar1 == 0) {
            uVar9 = 0x4925;
            iVar3 = 0;
            iVar7 = 0;
            iVar8 = 0;
code_r0x000aa59c:
            iVar2 = 0;
            uVar10 = 0x1a2;
          }
          else {
            iVar3 = FUN_00026ad8(iVar1,DAT_0015e1ec);
            if (iVar3 == 0) {
              uVar9 = 0x4927;
              iVar7 = 0;
              iVar8 = 0;
              goto code_r0x000aa59c;
            }
            FUN_00026bb0(iVar1);
            iVar1 = FUN_00026ad8(param_2,DAT_0015e048);
            if (iVar1 == 0) {
              uVar9 = 0x492a;
              iVar7 = 0;
              iVar8 = 0;
              goto code_r0x000aa59c;
            }
            iVar7 = FUN_00026ad8(param_2,uRam0015ea50);
            if (iVar7 == 0) {
              uVar9 = 0x492c;
              iVar8 = 0;
              goto code_r0x000aa59c;
            }
            iVar8 = PyTuple_New(2);
            if (iVar8 == 0) {
              uVar9 = 0x492e;
              goto code_r0x000aa59c;
            }
            *(int *)(iVar8 + 0xc) = iVar1;
            *(int *)(iVar8 + 0x10) = iVar7;
            iVar1 = PyUnicode_Format(uRam0015ea54,iVar8);
            if (iVar1 == 0) {
              uVar9 = 0x4936;
              iVar1 = 0;
              iVar7 = 0;
              goto code_r0x000aa59c;
            }
            FUN_00026bb0(iVar8);
            iVar2 = FUN_00027688(*(undefined4 *)(iVar3 + 4),puVar6);
            if ((iVar2 == 0) || (iVar2 = *(int *)(iVar3 + 0xc), iVar2 == 0)) {
              iVar2 = 0;
              iVar7 = FUN_00030290(iVar3,iVar1);
            }
            else {
              iVar8 = *(int *)(iVar3 + 8);
              FUN_00027a8c(iVar2);
              FUN_00027a8c(iVar8);
              FUN_00026bb0(iVar3);
              iVar7 = FUN_00030164(iVar8,iVar2,iVar1);
              iVar3 = iVar8;
            }
            FUN_00027104(iVar2);
            FUN_00026bb0(iVar1);
            if (iVar7 == 0) {
              uVar9 = 0x4946;
              iVar1 = 0;
              iVar7 = 0;
              iVar8 = 0;
              goto code_r0x000aa59c;
            }
            FUN_00026bb0(iVar3);
            FUN_00026bb0(iVar7);
            iVar2 = FUN_00026ad8(param_2,DAT_0015dcfc);
            if (iVar2 == 0) {
              uVar9 = 0x4952;
              iVar3 = 0;
              iVar1 = 0;
code_r0x000aa620:
              uVar10 = 0x1a3;
              iVar7 = iVar1;
              iVar8 = iVar1;
            }
            else {
              iVar3 = FUN_00026ad8(iVar2,DAT_0015e1fc);
              if (iVar3 == 0) {
                uVar9 = 0x4954;
                iVar1 = 0;
                goto code_r0x000aa620;
              }
              FUN_00026bb0(iVar2);
              iVar2 = PyDict_New();
              if (iVar2 == 0) {
                uVar9 = 0x4957;
                iVar1 = 0;
                goto code_r0x000aa620;
              }
              iVar7 = FUN_00026ad8(param_2,DAT_0015e048);
              if (iVar7 == 0) {
                uVar9 = 0x4959;
                iVar1 = iVar7;
                goto code_r0x000aa620;
              }
              iVar1 = PyDict_SetItem(iVar2,DAT_0015e048,iVar7);
              if (iVar1 < 0) {
                iVar1 = 0;
                uVar9 = 0x495b;
                uVar10 = 0x1a3;
                iVar8 = 0;
              }
              else {
                FUN_00026bb0(iVar7);
                iVar7 = FUN_000269c4(iVar3,DAT_0015ce24,iVar2);
                if (iVar7 == 0) {
                  uVar9 = 0x495d;
                  iVar1 = iVar7;
                  goto code_r0x000aa620;
                }
                FUN_00026bb0(iVar3);
                FUN_00026bb0(iVar2);
                iVar1 = FUN_000265b0(param_2,DAT_0015e200,iVar7);
                if (iVar1 < 0) {
                  iVar2 = 0;
                  uVar9 = 0x4961;
                  uVar10 = 0x1a3;
                  iVar1 = 0;
                  iVar3 = iVar2;
                  iVar8 = 0;
                }
                else {
                  FUN_00026bb0(iVar7);
                  iVar7 = FUN_00026ad8(param_2,DAT_0015dcfc);
                  if (iVar7 == 0) {
                    uVar9 = 0x496b;
                    iVar2 = 0;
                    iVar1 = 0;
                  }
                  else {
                    iVar2 = FUN_00026ad8(iVar7,DAT_0015e1fc);
                    if (iVar2 == 0) {
                      iVar1 = 0;
                      uVar9 = 0x496d;
                    }
                    else {
                      FUN_00026bb0(iVar7);
                      iVar7 = PyDict_New();
                      if (iVar7 == 0) {
                        uVar9 = 0x4970;
                        iVar1 = 0;
                      }
                      else {
                        iVar3 = FUN_00026ad8(param_2,DAT_0015e048);
                        if (iVar3 != 0) {
                          iVar1 = PyDict_SetItem(iVar7,DAT_0015e048,iVar3);
                          if (iVar1 < 0) {
                            uVar9 = 0x4974;
                            uVar10 = 0x1a4;
                            iVar1 = 0;
                            iVar8 = 0;
                          }
                          else {
                            FUN_00026bb0(iVar3);
                            iVar3 = FUN_000269c4(iVar2,DAT_0015ce2c,iVar7);
                            if (iVar3 == 0) {
                              uVar9 = 0x4976;
                              iVar1 = iVar3;
                              goto code_r0x000aa6b4;
                            }
                            FUN_00026bb0(iVar2);
                            FUN_00026bb0(iVar7);
                            iVar1 = FUN_000265b0(param_2,DAT_0015e044,iVar3);
                            if (iVar1 < 0) {
                              uVar9 = 0x497a;
                              uVar10 = 0x1a4;
                              iVar2 = 0;
                              iVar1 = 0;
                              iVar7 = 0;
                              iVar8 = 0;
                            }
                            else {
                              FUN_00026bb0(iVar3);
                              iVar7 = FUN_00026ad8(param_2,DAT_0015dcfc);
                              if (iVar7 == 0) {
                                uVar9 = 0x4984;
                                iVar2 = 0;
                                iVar1 = 0;
                              }
                              else {
                                iVar2 = FUN_00026ad8(iVar7,DAT_0015e1d4);
                                if (iVar2 == 0) {
                                  uVar9 = 0x4986;
                                  iVar1 = 0;
                                }
                                else {
                                  FUN_00026bb0(iVar7);
                                  puVar6 = ppuVar5[0x93];
                                  iVar1 = FUN_00027688(*(undefined4 *)(iVar2 + 4),puVar6,ppuVar5,
                                                       puVar6,puVar6);
                                  if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
                                    iVar1 = 0;
                                    iVar3 = FUN_00030290(iVar2,DAT_0015e1d8);
                                  }
                                  else {
                                    iVar7 = *(int *)(iVar2 + 8);
                                    FUN_00027a8c(iVar1);
                                    FUN_00027a8c(iVar7);
                                    FUN_00026bb0(iVar2);
                                    iVar3 = FUN_00030164(iVar7,iVar1,DAT_0015e1d8);
                                    iVar2 = iVar7;
                                  }
                                  FUN_00027104(iVar1);
                                  if (iVar3 != 0) {
                                    FUN_00026bb0(iVar2);
                                    iVar1 = FUN_000265b0(param_2,DAT_0015e138,iVar3);
                                    if (-1 < iVar1) {
                                      FUN_00026bb0(iVar3);
                                      puVar6 = ppuVar5[0xa6];
                                      FUN_00027a8c(puVar6);
                                      goto code_r0x000aa2cc;
                                    }
                                    iVar1 = 0;
                                    uVar9 = 0x4998;
                                    uVar10 = 0x1a5;
                                    iVar2 = iVar1;
                                    iVar7 = iVar1;
                                    iVar8 = iVar1;
                                    goto code_r0x000aa3ac;
                                  }
                                  uVar9 = 0x4995;
                                  iVar7 = 0;
                                  iVar1 = iVar3;
                                }
                              }
                              uVar10 = 0x1a5;
                              iVar3 = iVar1;
                              iVar8 = iVar1;
                            }
                          }
                          goto code_r0x000aa3ac;
                        }
                        uVar9 = 0x4972;
                        iVar1 = iVar3;
                      }
                    }
                  }
code_r0x000aa6b4:
                  uVar10 = 0x1a4;
                  iVar3 = iVar1;
                  iVar8 = iVar1;
                }
              }
            }
          }
        }
      }
    }
  }
code_r0x000aa3ac:
  FUN_00027104(iVar3);
  puVar6 = (undefined *)0x0;
  FUN_00027104(iVar1);
  FUN_00027104(iVar2);
  FUN_00027104(iVar7);
  FUN_00027104(iVar8);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._build_config",uVar9,uVar10,
               "klippy/extras/prtouch_v3_wrapper.py");
code_r0x000aa2cc:
  FUN_00027104(iVar4);
  return puVar6;
}

