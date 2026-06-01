/* FUN_00026788 @ 00026788 */

undefined4 FUN_00026788(int param_1,undefined4 param_2,int param_3,int param_4)

{
  int iVar1;
  char *pcVar2;
  undefined4 uVar3;
  code *UNRECOVERED_JUMPTABLE_00;
  
  UNRECOVERED_JUMPTABLE_00 = *(code **)(*(int *)(param_1 + 8) + 4);
  switch(*(uint *)(*(int *)(param_1 + 8) + 8) & 0xf) {
  case 1:
    if ((param_4 == 0) || (iVar1 = PyDict_Size(), iVar1 == 0)) {
LAB_000267f0:
                    /* WARNING: Could not recover jumptable at 0x000267fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar3 = (*UNRECOVERED_JUMPTABLE_00)(param_2,param_3);
      return uVar3;
    }
    goto LAB_0002680c;
  case 2:
    break;
  case 3:
                    /* WARNING: Could not recover jumptable at 0x00026844. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar3 = (*UNRECOVERED_JUMPTABLE_00)(param_2,param_3,param_4);
    return uVar3;
  case 4:
    if ((param_4 == 0) || (iVar1 = PyDict_Size(), iVar1 == 0)) {
      if (*(int *)(param_3 + 8) != 0) {
        uVar3 = **(undefined4 **)(param_1 + 8);
        pcVar2 = "%.200s() takes no arguments (%zd given)";
LAB_00026878:
        PyErr_Format(PyExc_TypeError,pcVar2,uVar3);
        return 0;
      }
      param_3 = 0;
      goto LAB_000267f0;
    }
    goto LAB_0002680c;
  case 5:
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
    if ((param_4 == 0) || (iVar1 = PyDict_Size(), iVar1 == 0)) {
      if (*(int *)(param_3 + 8) != 1) {
        uVar3 = **(undefined4 **)(param_1 + 8);
        pcVar2 = "%.200s() takes exactly one argument (%zd given)";
        goto LAB_00026878;
      }
      param_3 = *(int *)(param_3 + 0xc);
      goto LAB_000267f0;
    }
LAB_0002680c:
    PyErr_Format(PyExc_TypeError,"%.200s() takes no keyword arguments",
                 **(undefined4 **)(param_1 + 8));
    return 0;
  }
  PyErr_SetString(PyExc_SystemError,
                  "Bad call flags in __Pyx_CyFunction_Call. METH_OLDARGS is no longer supported!");
  return 0;
}

