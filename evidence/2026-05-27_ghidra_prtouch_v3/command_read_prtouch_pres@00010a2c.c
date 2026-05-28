/* command_read_prtouch_pres @ 00010a2c */

/* WARNING: Unknown calling convention */

void command_read_prtouch_pres(uint32_t *args)

{
  uint32_t uVar1;
  undefined4 uVar2;
  uint8_t *puVar3;
  uint8_t *puVar4;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  int32_t *piVar9;
  uint32_t uVar10;
  uint32_t *puVar11;
  uint32_t uVar12;
  
  if (1 < args[1]) {
    uVar2 = ctr_lookup_encoder(
                              "resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s"
                              );
    command_sendf(uVar2,pr_pres.oid,pr_pres.tri_chxs,0x40,0,0,0,0,0,0,0);
    return;
  }
  uVar6 = args[3];
  uVar5 = args[2];
  uVar10 = uVar6 + args[4];
  if (0x3f < uVar10) {
    uVar10 = 0x40;
  }
  if (args[1] == 0) {
    iVar8 = uVar5 * 0x100 + 0x12598;
  }
  else {
    iVar8 = uVar5 * 0x100 + 0x12198;
  }
  uVar7 = 0;
  command_read_prtouch_pres::zip_tick.idx_data = 0;
  command_read_prtouch_pres::zip_tick.buf_data = command_read_prtouch_pres::zip_tick.out_data + 0x10
  ;
  command_read_prtouch_pres::zip_tick.lst_data = 0;
  command_read_prtouch_pres::zip_tick.idx_tile = 0;
  memset(command_read_prtouch_pres::zip_tick.out_data,0,0x50);
  command_read_prtouch_pres::zip_data.lst_data = 0;
  command_read_prtouch_pres::zip_data.idx_tile = 0;
  command_read_prtouch_pres::zip_data.idx_data = 0;
  command_read_prtouch_pres::zip_data.buf_data = command_read_prtouch_pres::zip_data.out_data + 0x10
  ;
  memset(command_read_prtouch_pres::zip_data.out_data,0,0x50);
  if ((int)uVar6 < (int)uVar10) {
    puVar11 = pr_pres.buf_pres.buf_tick[uVar5 - 1] + uVar6 + 0x3f;
    piVar9 = (int32_t *)(iVar8 + (uVar6 + 0x3fffffff) * 4);
    uVar12 = uVar6;
    do {
      puVar11 = puVar11 + 1;
      uVar1 = prtouch_write_zip(&command_read_prtouch_pres::zip_tick,*puVar11);
      piVar9 = piVar9 + 1;
      uVar7 = prtouch_write_zip(&command_read_prtouch_pres::zip_data,*piVar9);
      if (0x29 < (int)(uVar1 + uVar7)) break;
      uVar12 = uVar12 + 1;
    } while (uVar12 != uVar10);
    iVar8 = (uVar12 - uVar6) + 1;
  }
  else {
    uVar1 = 0;
    iVar8 = 1;
  }
  uVar2 = ctr_lookup_encoder(
                            "resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c idx=%c len=%c ticks=%.*s datas=%.*s"
                            );
  uVar12 = pr_pres.tri_chxs;
  uVar10 = pr_pres.oid;
  puVar3 = prtouch_read_zip(&command_read_prtouch_pres::zip_tick);
  puVar4 = prtouch_read_zip(&command_read_prtouch_pres::zip_data);
  command_sendf(uVar2,uVar10,uVar12,0x40,uVar5,uVar6,iVar8,uVar1,puVar3,uVar7,puVar4);
  return;
}

