/* FUN_00026680 @ 00026680 (depth 1) */

void FUN_00026680(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)

{
  char *pcVar1;
  char *pcVar2;
  
  if (param_5 < param_3) {
    pcVar2 = "at least";
  }
  else {
    pcVar2 = "at most";
    param_3 = param_4;
  }
  if (param_2 != 0) {
    pcVar2 = "exactly";
  }
  if (param_3 == 1) {
    pcVar1 = "";
  }
  else {
    pcVar1 = "s";
  }
  PyErr_Format(PyExc_TypeError,"%.200s() takes %.8s %zd positional argument%.1s (%zd given)",param_1
               ,pcVar2,param_3,pcVar1,param_5,param_4);
  return;
}

