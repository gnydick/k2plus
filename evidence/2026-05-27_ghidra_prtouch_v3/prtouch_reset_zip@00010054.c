/* prtouch_reset_zip @ 00010054 */

/* WARNING: Unknown calling convention */

void prtouch_reset_zip(syst_zip *zip)

{
  zip->idx_data = 0;
  zip->buf_data = zip->out_data + 0x10;
  zip->lst_data = 0;
  zip->idx_tile = 0;
  memset(zip->out_data,0,0x50);
  return;
}

