/* command_read_prtouch_step @ 00011118 */

/* WARNING: Unknown calling convention */

void command_read_prtouch_step(uint32_t *args)

{
  uint32_t uVar1;
  undefined4 uVar2;
  uint8_t *puVar3;
  uint8_t *puVar4;
  uint32_t uVar5;
  uint32_t *puVar6;
  int iVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  
  uVar9 = args[1];
  uVar5 = 0;
  uVar8 = uVar9 + args[2];
  if (0x3f < uVar8) {
    uVar8 = 0x40;
  }
  command_read_prtouch_step::zip_tick.idx_data = 0;
  command_read_prtouch_step::zip_tick.buf_data = command_read_prtouch_step::zip_tick.out_data + 0x10
  ;
  command_read_prtouch_step::zip_tick.lst_data = 0;
  command_read_prtouch_step::zip_tick.idx_tile = 0;
  memset(command_read_prtouch_step::zip_tick.out_data,0,0x50);
  command_read_prtouch_step::zip_data.buf_data = command_read_prtouch_step::zip_data.out_data + 0x10
  ;
  command_read_prtouch_step::zip_data.lst_data = 0;
  command_read_prtouch_step::zip_data.idx_tile = 0;
  command_read_prtouch_step::zip_data.idx_data = 0;
  memset(command_read_prtouch_step::zip_data.out_data,0,0x50);
  if ((int)uVar9 < (int)uVar8) {
    puVar6 = pr_step.buf_step.buf_tick + uVar9;
    uVar10 = uVar9;
    do {
      uVar1 = prtouch_write_zip(&command_read_prtouch_step::zip_tick,*puVar6);
      uVar5 = prtouch_write_zip(&command_read_prtouch_step::zip_data,puVar6[0x40]);
      if (0x29 < (int)(uVar1 + uVar5)) break;
      uVar10 = uVar10 + 1;
      puVar6 = puVar6 + 1;
    } while (uVar10 != uVar8);
    iVar7 = (uVar10 - uVar9) + 1;
  }
  else {
    uVar1 = 0;
    iVar7 = 1;
  }
  uVar2 = ctr_lookup_encoder(
                            "resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c ticks=%.*s datas=%.*s"
                            );
  uVar8 = pr_step.oid;
  puVar3 = prtouch_read_zip(&command_read_prtouch_step::zip_tick);
  puVar4 = prtouch_read_zip(&command_read_prtouch_step::zip_data);
  command_sendf(uVar2,uVar8,0x40,uVar9,iVar7,uVar1,puVar3,uVar5,puVar4);
  return;
}

