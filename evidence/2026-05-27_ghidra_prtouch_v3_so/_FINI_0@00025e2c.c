/* _FINI_0 @ 00025e2c */

void _FINI_0(void)

{
  if (DAT_0015cbf0 == '\0') {
    __cxa_finalize(DAT_00155000);
    FUN_00025d70();
    DAT_0015cbf0 = 1;
    return;
  }
  return;
}

