/* FUN_00026728 @ 00026728 */

void FUN_00026728(undefined4 param_1)

{
  PyErr_Format(PyExc_NameError,
               "free variable \'%s\' referenced before assignment in enclosing scope",param_1);
  return;
}

