/* FUN_00019410 @ 00019410 */

int FUN_00019410(void)

{
  int iVar1;
  
  DAT_0015cc7c = PyTuple_Pack(1,DAT_0015cc78/*=pres_use_hx711*/);
  if (((((((DAT_0015cc7c != 0) && (DAT_0015cc84 = PyTuple_Pack(1,DAT_0015cc80/*=pres_cfg_regs*/), DAT_0015cc84 != 0))
         && (DAT_0015cc8c = PyTuple_Pack(1,DAT_0015cc88/*=pres_acq_tkms*/), DAT_0015cc8c != 0)) &&
        ((((((((((DAT_0015cc94 = PyTuple_Pack(1,DAT_0015cc90/*=pres_tri_hold*/), DAT_0015cc94 != 0 &&
                 (DAT_0015cca4 = PyTuple_Pack(3,DAT_0015cca0,DAT_0015cc9c,DAT_0015cc98),
                 DAT_0015cca4 != 0)) &&
                ((DAT_0015ccb4 = PyTuple_Pack(3,DAT_0015ccb0,DAT_0015ccac,DAT_0015cca8),
                 DAT_0015ccb4 != 0 &&
                 ((DAT_0015ccbc = PyTuple_Pack(1,DAT_0015ccb8/*=pres_tri_fter*/), DAT_0015ccbc != 0 &&
                  (DAT_0015cccc = PyTuple_Pack(3,DAT_0015ccc8,DAT_0015ccc4,DAT_0015ccc0),
                  DAT_0015cccc != 0)))))) &&
               (DAT_0015ccd4 = PyTuple_Pack(1,DAT_0015ccd0/*=pres_cal_fter*/), DAT_0015ccd4 != 0)) &&
              ((((DAT_0015ccd8 = PyTuple_Pack(3,DAT_0015ccc8,DAT_0015ccc4,DAT_0015cc98),
                 DAT_0015ccd8 != 0 &&
                 (DAT_0015cce0 = PyTuple_Pack(1,DAT_0015ccdc/*=pres_ded_tkms*/), DAT_0015cce0 != 0)) &&
                (DAT_0015cce8 = PyTuple_Pack(1,DAT_0015cce4/*=pres_chk_hold*/), DAT_0015cce8 != 0)) &&
               ((DAT_0015ccf0 = PyTuple_Pack(1,DAT_0015ccec/*=TEST_PRES_AMPLITUDE_CNT*/), DAT_0015ccf0 != 0 &&
                (DAT_0015ccf8 = PyTuple_Pack(1,DAT_0015ccf4/*=TEST_PRES_AMPLITUDE_THRESHLD*/), DAT_0015ccf8 != 0)))))) &&
             ((((DAT_0015cd00 = PyTuple_Pack(1,DAT_0015ccfc/*=TEST_PRES_AMPLITUDE_SCALE*/), DAT_0015cd00 != 0 &&
                ((DAT_0015cd08 = PyTuple_Pack(1,DAT_0015cd04/*=TEST_PRES_AMPLITUDE_READ_CNT*/), DAT_0015cd08 != 0 &&
                 (DAT_0015cd14 = PyTuple_Pack(2,DAT_0015cd10/*=start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tft...*/,DAT_0015cd0c/*=ack_prtouch oid=%c err=%c expar0=%u expar1=%u*/), DAT_0015cd14 != 0)))) &&
               (DAT_0015cd1c = PyTuple_Pack(2,DAT_0015cd18/*=stop_prtouch_pres oid=%c sta_swap=%c*/,DAT_0015cd0c/*=ack_prtouch oid=%c err=%c expar0=%u expar1=%u*/), DAT_0015cd1c != 0)) &&
              ((((((DAT_0015cd28 = PyTuple_Pack(2,DAT_0015cd24/*=read_prtouch_pres oid=%c is_src=%c ch=%c idx=%c len=%c*/,DAT_0015cd20/*=resault_prtouch_pres oid=%c tri_chxs=%c buf_len=%c ch=%c ...*/), DAT_0015cd28 != 0 &&
                   (DAT_0015cd34 = PyTuple_Pack(2,DAT_0015cd30/*=[*/,DAT_0015cd2c), DAT_0015cd34 != 0)) &&
                  (DAT_0015cd3c = PyTuple_Pack(2,DAT_0015cd38/*=]*/,DAT_0015cd2c), DAT_0015cd3c != 0)) &&
                 ((DAT_0015cd40 = PySlice_New(&_Py_NoneStruct,DAT_0015ccc8,&_Py_NoneStruct),
                  DAT_0015cd40 != 0 &&
                  (DAT_0015cd48 = PyTuple_Pack(1,DAT_0015cd44/*=C*/), DAT_0015cd48 != 0)))) &&
                (DAT_0015cd4c = PySlice_New(DAT_0015ccc4,&_Py_NoneStruct), DAT_0015cd4c != 0)) &&
               (((DAT_0015cd54 = PyTuple_Pack(1,DAT_0015cd50/*=TEST_PRES_AMPLITUDE*/), DAT_0015cd54 != 0 &&
                 (DAT_0015cd5c = PyTuple_Pack(1,DAT_0015cd58/*=TEST_PRES_AMPLITUDE TIMEOUT*/), DAT_0015cd5c != 0)) &&
                ((DAT_0015cd64 = PyTuple_Pack(1,DAT_0015cd60/*=speed*/), DAT_0015cd64 != 0 &&
                 (((DAT_0015cd6c = PyTuple_Pack(1,DAT_0015cd68/*=step_stp_base*/), DAT_0015cd6c != 0 &&
                   (DAT_0015cd74 = PyTuple_Pack(1,DAT_0015cd70/*=step_acq_tkms*/), DAT_0015cd74 != 0)) &&
                  (DAT_0015cd7c = PyTuple_Pack(2,DAT_0015cd78/*=start_prtouch_step oid=%c aqc_tick=%u*/,DAT_0015cd0c/*=ack_prtouch oid=%c err=%c expar0=%u expar1=%u*/), DAT_0015cd7c != 0))))))
               )))))) &&
            ((DAT_0015cd84 = PyTuple_Pack(2,DAT_0015cd80/*=stop_prtouch_step oid=%c*/,DAT_0015cd0c/*=ack_prtouch oid=%c err=%c expar0=%u expar1=%u*/), DAT_0015cd84 != 0 &&
             (DAT_0015cd90 = PyTuple_Pack(2,DAT_0015cd8c/*=read_prtouch_step oid=%c idx=%c len=%c*/,DAT_0015cd88/*=resault_prtouch_step oid=%c buf_len=%c idx=%c len=%c tick...*/), DAT_0015cd90 != 0)))) &&
           ((DAT_0015cd9c = PyTuple_Pack(2,DAT_0015cd98/*=cont_prtouch_step oid=%c*/,DAT_0015cd94/*=resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i*/), DAT_0015cd9c != 0 &&
            (((DAT_0015cda4 = PyTuple_Pack(1,DAT_0015cda0/*=STEP_TIME*/), DAT_0015cda4 != 0 &&
              (DAT_0015cdac = PyTuple_Pack(1,DAT_0015cda8/*=STEP_DATA*/), DAT_0015cdac != 0)) &&
             ((DAT_0015cdb4 = PyTuple_Pack(1,DAT_0015cdb0/*=apax_run_limt*/), DAT_0015cdb4 != 0 &&
              (((DAT_0015cdbc = PyTuple_Pack(1,DAT_0015cdb8/*=apax_apa_limt*/), DAT_0015cdbc != 0 &&
                (DAT_0015cdc4 = PyTuple_Pack(1,DAT_0015cdc0/*=apax_run_cont*/), DAT_0015cdc4 != 0)) &&
               (DAT_0015cdcc = PyTuple_Pack(1,DAT_0015cdc8/*=apax_pos_star*/), DAT_0015cdcc != 0)))))))))) &&
          ((((DAT_0015cdd4 = PyTuple_Pack(1,DAT_0015cdd0/*=apax_run_frdo*/), DAT_0015cdd4 != 0 &&
             (DAT_0015cddc = PyTuple_Pack(1,DAT_0015cdd8/*=apax_max_pavl*/), DAT_0015cddc != 0)) &&
            (DAT_0015cde4 = PyTuple_Pack(1,DAT_0015cde0/*=apax_ned_hold*/), DAT_0015cde4 != 0)) &&
           ((((DAT_0015cdec = PyTuple_Pack(1,DAT_0015cde8/*=apax_oft_rest*/), DAT_0015cdec != 0 &&
              (DAT_0015cdf4 = PyTuple_Pack(1,DAT_0015cdf0/*=apax_stp_base*/), DAT_0015cdf4 != 0)) &&
             ((DAT_0015cdfc = PyTuple_Pack(1,DAT_0015cdf8/*=apax_spx_cont*/), DAT_0015cdfc != 0 &&
              ((((DAT_0015ce08 = PyTuple_Pack(2,DAT_0015ce04/*=apax_sys_pavl*/,DAT_0015ce00), DAT_0015ce08 != 0 &&
                 (DAT_0015ce10 = PyTuple_Pack(1,DAT_0015ce0c/*=apax_cal_fter*/), DAT_0015ce10 != 0)) &&
                (DAT_0015ce14 = PyTuple_Pack(2,DAT_0015ccc4,DAT_0015cc98), DAT_0015ce14 != 0)) &&
               ((DAT_0015ce1c = PyTuple_Pack(1,DAT_0015ce18/*=apax_acq_tkms*/), DAT_0015ce1c != 0 &&
                (DAT_0015ce24 = PyTuple_Pack(2,DAT_0015ce20/*=start_prtouch_apax oid=%c cfg_regs=%c acq_tick=%u*/,DAT_0015cd0c/*=ack_prtouch oid=%c err=%c expar0=%u expar1=%u*/), DAT_0015ce24 != 0))))))))
            && ((DAT_0015ce2c = PyTuple_Pack(2,DAT_0015ce28/*=stop_prtouch_apax oid=%c*/,DAT_0015cd0c/*=ack_prtouch oid=%c err=%c expar0=%u expar1=%u*/), DAT_0015ce2c != 0 &&
                ((DAT_0015ce34 = PySlice_New(&_Py_NoneStruct,DAT_0015ce30), DAT_0015ce34 != 0 &&
                 (DAT_0015ce3c = PyTuple_Pack(2,DAT_0015ce38/*=RUN*/,DAT_0015ccc4), DAT_0015ce3c != 0)))))))
           ))) && (((((DAT_0015ce44 = PyTuple_Pack(1,DAT_0015ce40/*=RUN_TYPE*/), DAT_0015ce44 != 0 &&
                      (((DAT_0015ce4c = PyTuple_Pack(1,DAT_0015ce48/*=NOZ_DLEN*/), DAT_0015ce4c != 0 &&
                        (DAT_0015ce54 = PyTuple_Pack(1,DAT_0015ce50/*=FIL_DLEN*/), DAT_0015ce54 != 0)) &&
                       (DAT_0015ce5c = PyTuple_Pack(1,DAT_0015ce58/*=IDX_FILA*/), DAT_0015ce5c != 0)))) &&
                     ((((DAT_0015ce68 = PyTuple_Pack(2,DAT_0015ce64/*=ERROR*/,DAT_0015ce60/*=The target temperature of the nozzle is lower than the te...*/), DAT_0015ce68 != 0
                        && (DAT_0015ce70 = PyTuple_Pack(2,DAT_0015ce64/*=ERROR*/,DAT_0015ce6c/*=Run G28 to zero out their kinematic_position, or run SET_...*/),
                           DAT_0015ce70 != 0)) &&
                       (DAT_0015ce74 = PySlice_New(&_Py_NoneStruct,DAT_0015cca0), DAT_0015ce74 != 0)
                       ) && ((DAT_0015ce7c = PyTuple_Pack(2,DAT_0015ce64/*=ERROR*/,DAT_0015ce78/*=Run Error!! No filament extrusion was detected, or the co...*/),
                             DAT_0015ce7c != 0 &&
                             (DAT_0015ce84 = PyTuple_Pack(1,DAT_0015ce80/*=IS_SAVE*/), DAT_0015ce84 != 0))))))
                    && ((DAT_0015ce8c = PyTuple_Pack(1,DAT_0015ce88/*=RUN_CONT*/), DAT_0015ce8c != 0 &&
                        (((DAT_0015ce94 = PyTuple_Pack(2,DAT_0015ce90/*=horizontal_move_z*/,DAT_0015ccc8),
                          DAT_0015ce94 != 0 &&
                          (DAT_0015ce9c = PyTuple_Pack(1,DAT_0015ce98/*=z_offset*/), DAT_0015ce9c != 0)) &&
                         (DAT_0015cea4 = PyTuple_Pack(1,DAT_0015cea0/*=enable_bedmesh_offset*/), DAT_0015cea4 != 0)))))) &&
                   ((DAT_0015ceac = PyTuple_Pack(1,DAT_0015cea8/*=enable_accu_g28*/), DAT_0015ceac != 0 &&
                    (DAT_0015ceb4 = PyTuple_Pack(1,DAT_0015ceb0/*=prth_msg_show*/), DAT_0015ceb4 != 0)))))))) &&
       (((((DAT_0015cebc = PyTuple_Pack(1,DAT_0015ceb8/*=prth_dbg_ippt*/), DAT_0015cebc != 0 &&
           (((DAT_0015cec4 = PyTuple_Pack(1,DAT_0015cec0/*=prth_tri_zacc*/), DAT_0015cec4 != 0 &&
             (DAT_0015ced0 = PyTuple_Pack(2,DAT_0015cecc/*=max_z_accel*/,DAT_0015cec8), DAT_0015ced0 != 0)) &&
            ((DAT_0015ced8 = PyTuple_Pack(1,DAT_0015ced4/*=prth_tmp_comp*/), DAT_0015ced8 != 0 &&
             ((((DAT_0015cee8 = PyTuple_Pack(4,DAT_0015cee0,DAT_0015cedc,DAT_0015cc98,DAT_0015cee4),
                DAT_0015cee8 != 0 &&
                (DAT_0015cef0 = PyTuple_Pack(1,DAT_0015ceec/*=prth_nag_zend*/), DAT_0015cef0 != 0)) &&
               (DAT_0015cef8 = PyTuple_Pack(1,DAT_0015cef4/*=prth_nag_zspd*/), DAT_0015cef8 != 0)) &&
              ((DAT_0015cf00 = PyTuple_Pack(1,DAT_0015cefc/*=prth_nag_zpos*/), DAT_0015cf00 != 0 &&
               (DAT_0015cf08 = PyTuple_Pack(1,DAT_0015cf04/*=prth_min_fans*/), DAT_0015cf08 != 0)))))))))) &&
          (((DAT_0015cf10 = PyTuple_Pack(1,DAT_0015cf0c/*=prth_gas_calr*/), DAT_0015cf10 != 0 &&
            ((DAT_0015cf18 = PyTuple_Pack(1,DAT_0015cf14/*=prth_err_trys*/), DAT_0015cf18 != 0 &&
             (DAT_0015cf20 = PyTuple_Pack(1,DAT_0015cf1c/*=prth_err_rhld*/), DAT_0015cf20 != 0)))) &&
           ((((DAT_0015cf28 = PyTuple_Pack(1,DAT_0015cf24/*=prth_err_dead*/), DAT_0015cf28 != 0 &&
              (((DAT_0015cf30 = PyTuple_Pack(1,DAT_0015cf2c/*=prth_err_vari*/), DAT_0015cf30 != 0 &&
                (DAT_0015cf38 = PyTuple_Pack(1,DAT_0015cf34/*=prth_max_chps*/), DAT_0015cf38 != 0)) &&
               (DAT_0015cf40 = PyTuple_Pack(1,DAT_0015cf3c/*=prth_g28_ahig*/), DAT_0015cf40 != 0)))) &&
             (((DAT_0015cf48 = PyTuple_Pack(1,DAT_0015cf44/*=prth_g28_prec*/), DAT_0015cf48 != 0 &&
               (DAT_0015cf50 = PyTuple_Pack(1,DAT_0015cf4c/*=accu_g28_retry_times*/), DAT_0015cf50 != 0)) &&
              (DAT_0015cf58 = PyTuple_Pack(1,DAT_0015cf54/*=g28_retry_times*/), DAT_0015cf58 != 0)))) &&
            (((DAT_0015cf60 = PyTuple_Pack(1,DAT_0015cf5c/*=g28_retry_zthr*/), DAT_0015cf60 != 0 &&
              (DAT_0015cf68 = PyTuple_Pack(1,DAT_0015cf64/*=g28_retry_okthr*/), DAT_0015cf68 != 0)) &&
             (((DAT_0015cf70 = PyTuple_Pack(1,DAT_0015cf6c/*=prth_clr_brush_pos*/), DAT_0015cf70 != 0 &&
               (((DAT_0015cf78 = PyTuple_Pack(1,DAT_0015cf74/*=prth_clr_probe_pos*/), DAT_0015cf78 != 0 &&
                 (DAT_0015cf80 = PyTuple_Pack(1,DAT_0015cf7c/*=prth_clr_pose*/), DAT_0015cf80 != 0)) &&
                (DAT_0015cf88 = PyTuple_Pack(1,DAT_0015cf84/*=prth_clr_tnoz*/), DAT_0015cf88 != 0)))) &&
              (((DAT_0015cf90 = PyTuple_Pack(1,DAT_0015cf8c/*=prth_clr_zpre*/), DAT_0015cf90 != 0 &&
                (DAT_0015cf98 = PyTuple_Pack(1,DAT_0015cf94/*=prth_clr_rhld*/), DAT_0015cf98 != 0)) &&
               (DAT_0015cfa0 = PyTuple_Pack(1,DAT_0015cf9c/*=prtouch_clr_sped*/), DAT_0015cfa0 != 0)))))))))))) &&
         (((((DAT_0015cfa8 = PyTuple_Pack(1,DAT_0015cfa4/*=prtouch_clr_cnt*/), DAT_0015cfa8 != 0 &&
             (DAT_0015cfb0 = PyTuple_Pack(1,DAT_0015cfac/*=horizontal_move_z_quick*/), DAT_0015cfb0 != 0)) &&
            ((DAT_0015cfb8 = PyTuple_Pack(1,DAT_0015cfb4/*=regional_prtouch_switch*/), DAT_0015cfb8 != 0 &&
             (((((((DAT_0015cfc0 = PyTuple_Pack(1,DAT_0015cfbc/*=high_low_temp_leveling*/), DAT_0015cfc0 != 0 &&
                   (DAT_0015cfc8 = PyTuple_Pack(1,DAT_0015cfc4/*=quick_lift_speed*/), DAT_0015cfc8 != 0)) &&
                  (DAT_0015cfd0 = PyTuple_Pack(1,DAT_0015cfcc/*=temp_non_linaer_a*/), DAT_0015cfd0 != 0)) &&
                 ((DAT_0015cfd8 = PyTuple_Pack(1,DAT_0015cfd4/*=temp_non_linaer_b*/), DAT_0015cfd8 != 0 &&
                  (DAT_0015cfe0 = PyTuple_Pack(1,DAT_0015cfdc/*=temp_non_linaer_c*/), DAT_0015cfe0 != 0)))) &&
                (DAT_0015cfe8 = PyTuple_Pack(1,DAT_0015cfe4/*=enable_not_linear_comp*/), DAT_0015cfe8 != 0)) &&
               ((DAT_0015cff0 = PyTuple_Pack(1,DAT_0015cfec/*=cumulative_heating_time*/), DAT_0015cff0 != 0 &&
                (DAT_0015cff8 = PyTuple_Pack(1,DAT_0015cff4/*=temp_non_linaer_a_list*/), DAT_0015cff8 != 0)))) &&
              (DAT_0015d000 = PyTuple_Pack(1,DAT_0015cffc/*=temp_non_linaer_b_list*/), DAT_0015d000 != 0)))))) &&
           ((((DAT_0015d008 = PyTuple_Pack(1,DAT_0015d004/*=temp_non_linaer_c_list*/), DAT_0015d008 != 0 &&
              (DAT_0015d010 = PyTuple_Pack(1,DAT_0015d00c/*=slot_height_range*/), DAT_0015d010 != 0)) &&
             (DAT_0015d01c = PyTuple_Pack(2,DAT_0015d018,DAT_0015d014), DAT_0015d01c != 0)) &&
            ((DAT_0015d024 = PyTuple_Pack(1,DAT_0015d020/*=platform_det_retry*/), DAT_0015d024 != 0 &&
             (DAT_0015d02c = PyTuple_Pack(1,DAT_0015d028/*=slot_depth*/), DAT_0015d02c != 0)))))) &&
          (((DAT_0015d034 = PyTuple_Pack(1,DAT_0015d030/*=slot_left_pos*/), DAT_0015d034 != 0 &&
            ((((DAT_0015d03c = PyTuple_Pack(1,DAT_0015d038/*=slot_mid_pos*/), DAT_0015d03c != 0 &&
               (DAT_0015d044 = PyTuple_Pack(1,DAT_0015d040/*=elevated_chamber_temp*/), DAT_0015d044 != 0)) &&
              ((DAT_0015d04c = PyTuple_Pack(1,DAT_0015d048/*=chamber_temp_comp_status*/), DAT_0015d04c != 0 &&
               (((DAT_0015d054 = PyTuple_Pack(1,DAT_0015d050/*=chamber_temp_max*/), DAT_0015d054 != 0 &&
                 (DAT_0015d05c = PyTuple_Pack(1,DAT_0015d058/*=chamber_comp_value*/), DAT_0015d05c != 0)) &&
                (DAT_0015d064 = PyTuple_Pack(1,DAT_0015d060/*=regional_prtouch_percentage*/), DAT_0015d064 != 0)))))) &&
             ((DAT_0015d06c = PyTuple_Pack(1,DAT_0015d068/*=need_steady_regional*/), DAT_0015d06c != 0 &&
              (DAT_0015d074 = PyTuple_Pack(1,DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/), DAT_0015d074 != 0)))))) &&
           (DAT_0015d07c = PyTuple_Pack(1,DAT_0015d078/*=bed_mesh_fall_comp_axis*/), DAT_0015d07c != 0)))))) &&
        ((((DAT_0015d084 = PyTuple_Pack(2,DAT_0015d080/*=probe*/,&_Py_NoneStruct), DAT_0015d084 != 0 &&
           (DAT_0015d08c = PyTuple_Pack(2,DAT_0015d088/*=virtual_sdcard*/,&_Py_NoneStruct), DAT_0015d08c != 0)) &&
          ((DAT_0015d094 = PyTuple_Pack(2,DAT_0015d090/*=BED_MESH_CALIBRATE*/,&_Py_NoneStruct), DAT_0015d094 != 0 &&
           ((((DAT_0015d09c = PyTuple_Pack(2,DAT_0015d098/*=BED_MESH_PROFILE*/,&_Py_NoneStruct), DAT_0015d09c != 0 &&
              (DAT_0015d0a8 = PyTuple_Pack(2,DAT_0015d0a4/*=DEBUG*/,DAT_0015d0a0/*=_handle_homing_move_begin*/), DAT_0015d0a8 != 0)) &&
             (DAT_0015d0b0 = PyTuple_Pack(2,DAT_0015d0a4/*=DEBUG*/,DAT_0015d0ac/*=_handle_homing_move_end*/), DAT_0015d0b0 != 0)) &&
            ((DAT_0015d0b8 = PySlice_New(&_Py_NoneStruct,DAT_0015d0b4,&_Py_NoneStruct),
             DAT_0015d0b8 != 0 &&
             (DAT_0015d0c0 = PyTuple_Pack(2,DAT_0015d0a4/*=DEBUG*/,DAT_0015d0bc/*=_handle_home_rails_begin*/), DAT_0015d0c0 != 0)))))))) &&
         ((DAT_0015d0c8 = PyTuple_Pack(2,DAT_0015d0a4/*=DEBUG*/,DAT_0015d0c4/*=_handle_home_rails_end*/), DAT_0015d0c8 != 0 &&
          ((DAT_0015d0d0 = PyTuple_Pack(2,DAT_0015d0a4/*=DEBUG*/,DAT_0015d0cc/*=multi_probe_begin*/), DAT_0015d0d0 != 0 &&
           (DAT_0015d0d8 = PyTuple_Pack(2,DAT_0015d0a4/*=DEBUG*/,DAT_0015d0d4/*=probe_prepare*/), DAT_0015d0d8 != 0)))))))))) &&
      ((((iVar1 = PyTuple_Pack(0xb,DAT_0015d0e4/*=src_matx*/,DAT_0015d0e0/*=row_lent*/,DAT_0015d0dc/*=col_lent*/,DAT_0015d104/*=ext_matx*/,DAT_0015d100/*=til_lent*/,
                               DAT_0015d0fc/*=linear_fitting*/,DAT_0015d0f8/*=row_indx*/,DAT_0015d0f4/*=col_indx*/,DAT_0015d0f0/*=line*/,DAT_0015d0ec/*=v*/,
                               DAT_0015d0e8/*=l*/), iVar1 != 0 &&
         (((DAT_0015d118 = PyCode_New(3,0,0xb,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                      DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d110/*=exten_matx*/,0x3f3,
                                      DAT_0015d108), DAT_0015d118 != 0 &&
           (DAT_0015d120 = PySlice_New(DAT_0015ccc4,DAT_0015d11c,&_Py_NoneStruct), DAT_0015d120 != 0
           )) && (DAT_0015d128 = PyTuple_Pack(1,DAT_0015d124/*=G29_RE_CHECK*/), DAT_0015d128 != 0)))) &&
        (((DAT_0015d130 = PySlice_New(&_Py_NoneStruct,DAT_0015d12c,&_Py_NoneStruct),
          DAT_0015d130 != 0 &&
          (DAT_0015d138 = PyTuple_Pack(2,DAT_0015d0a4/*=DEBUG*/,DAT_0015d134/*=multi_probe_end*/), DAT_0015d138 != 0)) &&
         (DAT_0015d140 = PyTuple_Pack(2,DAT_0015d13c/*=default*/,&_Py_NoneStruct), DAT_0015d140 != 0)))) &&
       (((DAT_0015d144 = PySlice_New(DAT_0015d0b4,&_Py_NoneStruct,&_Py_NoneStruct),
         DAT_0015d144 != 0 && (DAT_0015d14c = PyTuple_Pack(1,DAT_0015d148/*=G28_RE_CHECK*/), DAT_0015d14c != 0)) &&
        (((((DAT_0015d154 = PyTuple_Pack(1,DAT_0015d150/*=A*/), DAT_0015d154 != 0 &&
            (((DAT_0015d15c = PyTuple_Pack(1,DAT_0015d158/*=B*/), DAT_0015d15c != 0 &&
              (DAT_0015d164 = PyTuple_Pack(1,DAT_0015d160/*=COMP_Z*/), DAT_0015d164 != 0)) &&
             (DAT_0015d168 = PyTuple_Pack(1,DAT_0015ce38/*=RUN*/), DAT_0015d168 != 0)))) &&
           (((DAT_0015d170 = PyTuple_Pack(1,DAT_0015d16c/*=XY*/), DAT_0015d170 != 0 &&
             (DAT_0015d178 = PyTuple_Pack(1,DAT_0015d174/*=Z*/), DAT_0015d178 != 0)) &&
            (DAT_0015d180 = PyTuple_Pack(2,DAT_0015d17c/*=RDIST*/,DAT_0015ccc8), DAT_0015d180 != 0)))) &&
          (((((DAT_0015d188 = PyTuple_Pack(1,DAT_0015d184/*=max_accel*/), DAT_0015d188 != 0 &&
              (DAT_0015d190 = PyTuple_Pack(1,DAT_0015d18c/*=max_accel_to_decel*/), DAT_0015d190 != 0)) &&
             ((DAT_0015d198 = PyTuple_Pack(1,DAT_0015d194/*=max_velocity*/), DAT_0015d198 != 0 &&
              ((((DAT_0015d1a0 = PyTuple_Pack(1,DAT_0015d19c/*=square_corner_velocity*/), DAT_0015d1a0 != 0 &&
                 (DAT_0015d1a8 = PyTuple_Pack(1,DAT_0015d1a4/*=max_z_velocity*/), DAT_0015d1a8 != 0)) &&
                (DAT_0015d1b0 = PyTuple_Pack(1,DAT_0015d1ac/*=COUNT*/), DAT_0015d1b0 != 0)) &&
               ((DAT_0015d1bc = PyTuple_Pack(2,DAT_0015d1b8,DAT_0015d1b4), DAT_0015d1bc != 0 &&
                (DAT_0015d1c8 = PyTuple_Pack(2,DAT_0015d1c4/*=NOZZLE_CLEAR*/,DAT_0015d1c0/*=FINISH NOZZLE_CLEAR*/), DAT_0015d1c8 != 0))))))))
            && ((DAT_0015d1cc = PyTuple_Pack(3,&_Py_NoneStruct,&_Py_NoneStruct), DAT_0015d1cc != 0
                && ((DAT_0015d1d4 = PyTuple_Pack(1,DAT_0015d1d0/*=STA*/), DAT_0015d1d4 != 0 &&
                    (DAT_0015d1dc = PyTuple_Pack(1,DAT_0015d1d8/*=DIS*/), DAT_0015d1dc != 0)))))) &&
           (((((DAT_0015d1e4 = PyTuple_Pack(1,DAT_0015d1e0/*=SPD*/), DAT_0015d1e4 != 0 &&
               (((DAT_0015d1ec = PyTuple_Pack(1,DAT_0015d1e8/*=RDO*/), DAT_0015d1ec != 0 &&
                 (iVar1 = PyTuple_Pack(0xd,DAT_0015d1f4/*=printtime*/,DAT_0015d1f0/*=start_pos*/,DAT_0015d080/*=probe*/,DAT_0015d218/*=ck_g28xy*/,
                                       DAT_0015d214/*=rail_z*/,DAT_0015d210/*=position_min*/,DAT_0015d20c/*=position_max*/,DAT_0015d208/*=now_pos*/,
                                       DAT_0015d204/*=old_hold*/,DAT_0015d200/*=hmove*/,DAT_0015d1fc/*=end_pos*/,DAT_0015d1f8/*=r*/,
                                       DAT_0015d0ec/*=v*/), iVar1 != 0)) &&
                (DAT_0015d220 = PyCode_New(1,0,0xd,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                           DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d21c/*=syn_probe*/,0x699
                                           ,DAT_0015d108), DAT_0015d220 != 0)))) &&
              (((DAT_0015d228 = PyTuple_Pack(1,DAT_0015d224/*=GCODE_FILE*/), DAT_0015d228 != 0 &&
                (iVar1 = PyTuple_Pack(2,DAT_0015d230/*=add_pos*/,DAT_0015d22c/*=cal_pos*/), iVar1 != 0)) &&
               (DAT_0015d238 = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d234/*=cal_bst_probe_z*/,0x6df,
                                          DAT_0015d108), DAT_0015d238 != 0)))) &&
             ((DAT_0015d23c = PyTuple_Pack(2,&_Py_NoneStruct), DAT_0015d23c != 0 &&
              (iVar1 = PyTuple_Pack(10,DAT_0015d248/*=pos_x*/,DAT_0015d244/*=pos_y*/,DAT_0015d240/*=prozs*/,DAT_0015d264/*=idx_tri*/,
                                    DAT_0015d260/*=tri_pos*/,DAT_0015d25c/*=gcode_cmd*/,DAT_0015d258/*=probe_z*/,DAT_0015d254/*=can_brk*/,DAT_0015d250/*=up_pos*/
                                    ,DAT_0015d24c/*=bst_z*/), iVar1 != 0)))) &&
            (((DAT_0015d26c = PyCode_New(2,0,10,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d268/*=probe_abnormal_retry*/,0x6e2,
                                         DAT_0015d108), DAT_0015d26c != 0 &&
              (((iVar1 = PyTuple_Pack(0x17,DAT_0015d278/*=gcode_file*/,DAT_0015d274/*=vs*/,DAT_0015d270/*=f*/,DAT_0015d2bc/*=min_range*/,
                                      DAT_0015d2b8/*=max_range*/,DAT_0015d0f0/*=line*/,DAT_0015d2b4/*=e*/,DAT_0015d2b0/*=check_min_range*/,
                                      DAT_0015d2ac/*=check_max_range*/,DAT_0015d0e4/*=src_matx*/,DAT_0015d2a8/*=pos_pots*/,DAT_0015d2a4/*=pos_matx*/,
                                      DAT_0015d2a0/*=x_row*/,DAT_0015d29c/*=y_col*/,DAT_0015d298/*=start_x*/,DAT_0015d294/*=start_y*/,
                                      DAT_0015d290/*=end_x*/,DAT_0015d28c/*=end_y*/,DAT_0015d288/*=re_cnt*/,DAT_0015d284/*=pb_cnt*/,
                                      DAT_0015d280/*=i*/,DAT_0015d0ec/*=v*/,DAT_0015d27c/*=idx*/), iVar1 != 0 &&
                (DAT_0015d2c4 = PyCode_New(1,0,0x17,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1
                                           ,DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d2c0/*=get_regional_cal_data*/,
                                           0x6fb,DAT_0015d108), DAT_0015d2c4 != 0)) &&
               (DAT_0015d2cc = PyTuple_Pack(2,DAT_0015d2c8/*=PROFILE*/,DAT_0015d13c/*=default*/), DAT_0015d2cc != 0)))) &&
             ((DAT_0015d2d4 = PyTuple_Pack(1,DAT_0015d2d0/*=??????: ????????????????????????????????????S???, ???????...*/), DAT_0015d2d4 != 0 &&
              (DAT_0015d2dc = PyTuple_Pack(1,DAT_0015d2d8/*=G29_PROBE*/), DAT_0015d2dc != 0)))))))))) &&
         (DAT_0015d2e4 = PyTuple_Pack(1,DAT_0015d2e0/*=NEXT_HOMEZ_UNACCU*/), DAT_0015d2e4 != 0)))))))) &&
     (((((((((DAT_0015d2ec = PyTuple_Pack(1,DAT_0015d2e8/*=HEATING_TIME*/), DAT_0015d2ec != 0 &&
             (DAT_0015d2f0 = PySlice_New(&_Py_NoneStruct,&_Py_NoneStruct), DAT_0015d2f0 != 0)) &&
            ((DAT_0015d2f8 = PyTuple_Pack(1,DAT_0015d2f4/*=EXT_TEMP*/), DAT_0015d2f8 != 0 &&
             (((((DAT_0015d300 = PyTuple_Pack(1,DAT_0015d2fc/*=BED_TEMP*/), DAT_0015d300 != 0 &&
                 (DAT_0015d308 = PyTuple_Pack(1,DAT_0015d304/*=MOTOR_ENABLE*/), DAT_0015d308 != 0)) &&
                (iVar1 = PyTuple_Pack(5,DAT_0015d314/*=self*/,DAT_0015d310/*=config*/,DAT_0015d30c/*=prtouch*/,DAT_0015d280/*=i*/,
                                      DAT_0015d318/*=x*/), iVar1 != 0)) &&
               ((DAT_0015d320 = PyCode_New(3,0,5,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                           DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d31c/*=__init__*/,0x25,
                                           DAT_0015d108), DAT_0015d320 != 0 &&
                (iVar1 = PyTuple_Pack(8,DAT_0015d314/*=self*/,DAT_0015d324/*=swap_par*/,DAT_0015d27c/*=idx*/,DAT_0015d338/*=adc*/,
                                      DAT_0015d334/*=adc_par*/,DAT_0015d330/*=csx*/,DAT_0015d32c/*=clk_par*/,DAT_0015d328/*=sdo_par*/),
                iVar1 != 0)))) &&
              (DAT_0015d340 = PyCode_New(1,0,8,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d33c/*=_build_config*/,0x5d,
                                         DAT_0015d108), DAT_0015d340 != 0)))))) &&
           ((iVar1 = PyTuple_Pack(8,DAT_0015d314/*=self*/,DAT_0015d348/*=params*/,DAT_0015d344/*=ch*/,DAT_0015d358/*=cnt*/,DAT_0015d354/*=info_fun*/
                                  ,DAT_0015d280/*=i*/,DAT_0015d350/*=diff*/,DAT_0015d34c/*=d*/), iVar1 != 0 &&
            (DAT_0015d360 = PyCode_New(2,0,8,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d35c/*=_handle_resault*/,0x6e,
                                       DAT_0015d108), DAT_0015d360 != 0)))) &&
          (iVar1 = PyTuple_Pack(0x16,DAT_0015d314/*=self*/,DAT_0015d348/*=params*/,DAT_0015d364/*=buf_len*/,DAT_0015d3a0/*=tri_chxs*/,
                                DAT_0015d280/*=i*/,DAT_0015d27c/*=idx*/,DAT_0015d39c/*=j*/,DAT_0015d398/*=p_abs*/,DAT_0015d394/*=min_data*/,
                                DAT_0015d390/*=min_val*/,DAT_0015d38c/*=bst_times*/,DAT_0015d388/*=tri_time*/,DAT_0015d384/*=bst_indx*/,DAT_0015d380/*=d_min*/,
                                DAT_0015d37c/*=d_max*/,DAT_0015d378/*=angle*/,DAT_0015d374/*=sin_angle*/,DAT_0015d370/*=cos_angle*/,DAT_0015d36c/*=t*/,
                                DAT_0015d318/*=x*/,DAT_0015d368/*=p*/,DAT_0015d34c/*=d*/), iVar1 != 0)) &&
         ((((DAT_0015d3a8 = PyCode_New(1,0,0x16,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d3a4/*=get_bst_time*/,0x85,
                                       DAT_0015d108), DAT_0015d3a8 != 0 &&
            (iVar1 = PyTuple_Pack(7,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d358/*=cnt*/,DAT_0015d354/*=info_fun*/,DAT_0015d280/*=i*/
                                  ,DAT_0015d27c/*=idx*/,DAT_0015d36c/*=t*/), iVar1 != 0)) &&
           (DAT_0015d3b4 = PyCode_New(2,0,7,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                      DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d3b0/*=cmd_READ_PRES*/,0xcf,
                                      DAT_0015d108), DAT_0015d3b4 != 0)) &&
          (((iVar1 = PyTuple_Pack(10,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d3b8/*=base_dir*/,DAT_0015d3d0/*=test_pres_amplitude_path*/,
                                  DAT_0015d3cc/*=time_out*/,DAT_0015d280/*=i*/,DAT_0015d3c8/*=scale*/,DAT_0015d3c4/*=data_str*/,DAT_0015d3c0/*=err*/,
                                  DAT_0015d3bc/*=data*/), iVar1 != 0 &&
            (DAT_0015d3d8 = PyCode_New(2,0,10,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d3d4/*=cmd_TEST_PRES_AMPLITUDE*/,0xe4,
                                       DAT_0015d108), DAT_0015d3d8 != 0)) &&
           ((iVar1 = PyTuple_Pack(6,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d384/*=bst_indx*/,DAT_0015d3dc/*=bst_time*/,DAT_0015d388/*=tri_time*/
                                  ,DAT_0015d364/*=buf_len*/), iVar1 != 0 &&
            ((DAT_0015d3e4 = PyCode_New(2,0,6,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d3e0/*=cmd_TEST_PRES*/,0x124,
                                        DAT_0015d108), DAT_0015d3e4 != 0 &&
             (iVar1 = PyTuple_Pack(3,DAT_0015d314/*=self*/,DAT_0015d310/*=config*/,DAT_0015d30c/*=prtouch*/), iVar1 != 0))))))))))
        && ((DAT_0015d3e8 = PyCode_New(3,0,3,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d31c/*=__init__*/,0x130,
                                       DAT_0015d108), DAT_0015d3e8 != 0 &&
            ((((iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d3ec/*=stepper*/), iVar1 != 0 &&
               (DAT_0015d3f4 = PyCode_New(1,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d3f0/*=build_config*/,0x143,
                                          DAT_0015d108), DAT_0015d3f4 != 0)) &&
              (iVar1 = PyTuple_Pack(0xc,DAT_0015d314/*=self*/,DAT_0015d3f8/*=pres_bst_time*/,DAT_0015d348/*=params*/,DAT_0015d364/*=buf_len*/,
                                    DAT_0015d27c/*=idx*/,DAT_0015d408/*=step_time*/,DAT_0015d404/*=step_data*/,DAT_0015d384/*=bst_indx*/,DAT_0015d400/*=bst_zpos*/
                                    ,DAT_0015d3fc/*=bst_zoft*/,DAT_0015d34c/*=d*/,DAT_0015d36c/*=t*/), iVar1 != 0)) &&
             ((DAT_0015d410 = PyCode_New(2,0,0xc,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d40c/*=get_bst_zoft*/,0x155,
                                         DAT_0015d108), DAT_0015d410 != 0 &&
              (iVar1 = PyTuple_Pack(4,DAT_0015d314/*=self*/,DAT_0015d310/*=config*/,DAT_0015d30c/*=prtouch*/,DAT_0015d414/*=_*/),
              iVar1 != 0)))))))) &&
       ((((((DAT_0015d418 = PyCode_New(3,0,4,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d31c/*=__init__*/,0x16d,
                                       DAT_0015d108), DAT_0015d418 != 0 &&
            ((iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d41c/*=p_extruder*/), iVar1 != 0 &&
             (DAT_0015d420 = PyCode_New(1,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d33c/*=_build_config*/,0x19d,
                                        DAT_0015d108), DAT_0015d420 != 0)))) &&
           (iVar1 = PyTuple_Pack(0xe,DAT_0015d314/*=self*/,DAT_0015d348/*=params*/,DAT_0015d424/*=sen_idx*/,DAT_0015d440/*=len_data*/,
                                 DAT_0015d43c/*=tmp_time*/,DAT_0015d438/*=tmp_data*/,DAT_0015d434/*=tmp_espd*/,DAT_0015d280/*=i*/,DAT_0015d430/*=v_abs*/,
                                 DAT_0015d0ec/*=v*/,DAT_0015d42c/*=max_cnt*/,DAT_0015d34c/*=d*/,DAT_0015d39c/*=j*/,DAT_0015d428/*=a*/),
           iVar1 != 0)) &&
          ((((((DAT_0015d444 = PyCode_New(2,0,0xe,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d35c/*=_handle_resault*/,0x1a9,
                                          DAT_0015d108), DAT_0015d444 != 0 &&
               (iVar1 = PyTuple_Pack(0xc,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d448/*=is_run*/,DAT_0015d344/*=ch*/,
                                     DAT_0015d390/*=min_val*/,DAT_0015d460/*=max_val*/,DAT_0015d45c/*=avg_val*/,DAT_0015d458/*=sum_val*/,
                                     DAT_0015d454/*=len_cnt*/,DAT_0015d450/*=sta*/,DAT_0015d44c/*=vals*/,DAT_0015d414/*=_*/),
               iVar1 != 0)) &&
              (DAT_0015d468 = PyCode_New(2,0,0xc,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d464/*=cmd_PRES_CHECK*/,0x1d1,
                                         DAT_0015d108), DAT_0015d468 != 0)) &&
             ((iVar1 = PyTuple_Pack(5,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d448/*=is_run*/,DAT_0015d280/*=i*/,
                                    DAT_0015d46c/*=file_path*/), iVar1 != 0 &&
              (DAT_0015d474 = PyCode_New(2,0,5,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d470/*=cmd_WAVE_APAX*/,0x1e4,
                                         DAT_0015d108), DAT_0015d474 != 0)))) &&
            ((iVar1 = PyTuple_Pack(0x2c,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d478/*=run_type*/,DAT_0015d4e8/*=noz_dlen*/,
                                   DAT_0015d4e4/*=fil_dlen*/,DAT_0015d4e0/*=idx_fila*/,DAT_0015d41c/*=p_extruder*/,DAT_0015d4dc/*=noz_temp*/,DAT_0015d4d8/*=old_pose*/,
                                   DAT_0015d4d4/*=max_e_spd*/,DAT_0015d4d0/*=min_e_spd*/,DAT_0015d280/*=i*/,DAT_0015d4cc/*=ck_g28l*/,DAT_0015d4c8/*=run_max_len*/,
                                   DAT_0015d4c4/*=run_min_len*/,DAT_0015d4c0/*=run_cnt*/,DAT_0015d4bc/*=e_max_len*/,DAT_0015d4b8/*=e_min_len*/,DAT_0015d39c/*=j*/,
                                   DAT_0015d4b4/*=fifo_cnt*/,DAT_0015d4b0/*=pa_up_vals*/,DAT_0015d4ac/*=pa_down_vals*/,DAT_0015d4a8/*=ch_time*/,DAT_0015d4a4/*=ch_espd*/,
                                   DAT_0015d4a0/*=ch_data*/,DAT_0015d398/*=p_abs*/,DAT_0015d49c/*=fifo_time*/,DAT_0015d498/*=fifo_espd*/,DAT_0015d494/*=fifo_data*/,
                                   DAT_0015d36c/*=t*/,DAT_0015d2b4/*=e*/,DAT_0015d34c/*=d*/,DAT_0015d490/*=espd_min_indx*/,DAT_0015d48c/*=fifo_espd_temp*/,
                                   DAT_0015d488/*=fifo_data_cut*/,DAT_0015d378/*=angle*/,DAT_0015d374/*=sin_angle*/,DAT_0015d370/*=cos_angle*/,DAT_0015d484/*=data_min_indx*/,
                                   DAT_0015d480/*=data_max_indx*/,DAT_0015d47c/*=configfile*/,DAT_0015d368/*=p*/,DAT_0015d27c/*=idx*/,DAT_0015d0ec/*=v*/)
             , iVar1 != 0 &&
             ((DAT_0015d4f0 = PyCode_New(2,0,0x2c,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d4ec/*=cmd_AUTO_APAX*/,0x1fe,
                                         DAT_0015d108), DAT_0015d4f0 != 0 &&
              (iVar1 = PyTuple_Pack(7,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d478/*=run_type*/,DAT_0015d4fc/*=run_cont*/,
                                    DAT_0015d4f8/*=cut_cont*/,DAT_0015d4f4/*=pas*/,DAT_0015d280/*=i*/), iVar1 != 0)))))) &&
           (DAT_0015d504 = PyCode_New(2,0,7,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                      DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d500/*=cmd_TEST_APAX*/,0x2d1,
                                      DAT_0015d108), DAT_0015d504 != 0)))) &&
         ((((iVar1 = PyTuple_Pack(8,DAT_0015d314/*=self*/,DAT_0015d310/*=config*/,DAT_0015d508/*=phelper*/,DAT_0015d510/*=pin_params*/,DAT_0015d50c/*=cal_fun*/
                                  ,DAT_0015d368/*=p*/,DAT_0015d0f0/*=line*/,DAT_0015d318/*=x*/), iVar1 != 0 &&
            (DAT_0015d514 = PyCode_New(2,0,8,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d31c/*=__init__*/,0x2e1,
                                       DAT_0015d108), DAT_0015d514 != 0)) &&
           (iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d518/*=n*/), iVar1 != 0)) &&
          ((((((DAT_0015d51c = PyCode_New(1,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d33c/*=_build_config*/,0x375,
                                          DAT_0015d108), DAT_0015d51c != 0 &&
               (iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d200/*=hmove*/), iVar1 != 0)) &&
              ((DAT_0015d520 = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d0a0/*=_handle_homing_move_begin*/,0x38a,
                                          DAT_0015d108), DAT_0015d520 != 0 &&
               ((iVar1 = PyTuple_Pack(0xe,DAT_0015d314/*=self*/,DAT_0015d200/*=hmove*/,DAT_0015d524/*=pos*/,DAT_0015d214/*=rail_z*/,
                                      DAT_0015d210/*=position_min*/,DAT_0015d20c/*=position_max*/,DAT_0015d240/*=prozs*/,DAT_0015d52c/*=bst_cnt*/,
                                      DAT_0015d280/*=i*/,DAT_0015d25c/*=gcode_cmd*/,DAT_0015d528/*=avg*/,DAT_0015d254/*=can_brk*/,
                                      DAT_0015d1f8/*=r*/,DAT_0015d39c/*=j*/), iVar1 != 0 &&
                (DAT_0015d530 = PyCode_New(2,0,0xe,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                           DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d0ac/*=_handle_homing_move_end*/,0x38e
                                           ,DAT_0015d108), DAT_0015d530 != 0)))))) &&
             ((iVar1 = PyTuple_Pack(4,DAT_0015d314/*=self*/,DAT_0015d538/*=homing_state*/,DAT_0015d534/*=rails*/,DAT_0015d1f8/*=r*/),
              iVar1 != 0 &&
              (((DAT_0015d53c = PyCode_New(3,0,4,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                           DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d0bc/*=_handle_home_rails_begin*/,0x3ae
                                           ,DAT_0015d108), DAT_0015d53c != 0 &&
                (iVar1 = PyTuple_Pack(4,DAT_0015d314/*=self*/,DAT_0015d538/*=homing_state*/,DAT_0015d534/*=rails*/,DAT_0015d1f8/*=r*/),
                iVar1 != 0)) &&
               (DAT_0015d540 = PyCode_New(3,0,4,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d0c4/*=_handle_home_rails_end*/,0x3be,
                                          DAT_0015d108), DAT_0015d540 != 0)))))) &&
            ((iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d544/*=print_time*/), iVar1 != 0 &&
             (DAT_0015d54c = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d548/*=_handle_motor_off*/,0x3c8,
                                        DAT_0015d108), DAT_0015d54c != 0)))) &&
           ((iVar1 = PyTuple_Pack(1,DAT_0015d314/*=self*/), iVar1 != 0 &&
            ((DAT_0015d550 = PyCode_New(1,0,1,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d0cc/*=multi_probe_begin*/,0x3cc,
                                        DAT_0015d108), DAT_0015d550 != 0 &&
             (iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d200/*=hmove*/), iVar1 != 0)))))))))) &&
        (((DAT_0015d554 = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                     DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d0d4/*=probe_prepare*/,0x3d2,
                                     DAT_0015d108), DAT_0015d554 != 0 &&
          (((((iVar1 = PyTuple_Pack(0xc,DAT_0015d314/*=self*/,DAT_0015d200/*=hmove*/,DAT_0015d558/*=pres_bst_indx*/,DAT_0015d3f8/*=pres_bst_time*/,
                                    DAT_0015d388/*=tri_time*/,DAT_0015d364/*=buf_len*/,DAT_0015d208/*=now_pos*/,DAT_0015d568/*=step_bst_indx*/,DAT_0015d564/*=step_bst_time*/
                                    ,DAT_0015d560/*=tri_pose*/,DAT_0015d55c/*=bst_pose*/,DAT_0015d3fc/*=bst_zoft*/), iVar1 != 0 &&
              (DAT_0015d570 = PyCode_New(2,0,0xc,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d56c/*=probe_finish*/,0x3dc,
                                         DAT_0015d108), DAT_0015d570 != 0)) &&
             (iVar1 = PyTuple_Pack(0x3b,DAT_0015d314/*=self*/,DAT_0015d0e4/*=src_matx*/,DAT_0015d110/*=exten_matx*/,DAT_0015d110/*=exten_matx*/,
                                   DAT_0015d600/*=src_str*/,DAT_0015d5fc/*=time_str*/,DAT_0015d2a4/*=pos_matx*/,DAT_0015d204/*=old_hold*/,DAT_0015d5f8/*=try_idx*/,
                                   DAT_0015d104/*=ext_matx*/,DAT_0015d5f4/*=ext_str*/,DAT_0015d5f0/*=ftr_matx*/,DAT_0015d280/*=i*/,DAT_0015d5ec/*=row*/,
                                   DAT_0015d39c/*=j*/,DAT_0015d5e8/*=col*/,DAT_0015d5e4/*=tmp_matx*/,DAT_0015d5e0/*=ftr_str*/,DAT_0015d5dc/*=dif_matx*/,
                                   DAT_0015d5d8/*=dif_str*/,DAT_0015d5d4/*=cld_list*/,DAT_0015d5d0/*=std_list*/,DAT_0015d5cc/*=std_mean*/,DAT_0015d5c8/*=variance*/,
                                   DAT_0015d5c4/*=up_err*/,DAT_0015d5c0/*=down_err*/,DAT_0015d5bc/*=err_points*/,DAT_0015d5b8/*=err_str*/,DAT_0015d5b4/*=old_mesh*/,
                                   DAT_0015d5b0/*=pt*/,DAT_0015d5ac/*=probe_pos*/,DAT_0015d240/*=prozs*/,DAT_0015d52c/*=bst_cnt*/,DAT_0015d524/*=pos*/,
                                   DAT_0015d25c/*=gcode_cmd*/,DAT_0015d258/*=probe_z*/,DAT_0015d254/*=can_brk*/,DAT_0015d5a8/*=bst_zps*/,DAT_0015d24c/*=bst_z*/,
                                   DAT_0015d5a4/*=aft_str*/,DAT_0015d5a0/*=gas_cal*/,DAT_0015d59c/*=out_matx*/,DAT_0015d318/*=x*/,DAT_0015d598/*=gas_str*/,
                                   DAT_0015d0f0/*=line*/,DAT_0015d0e8/*=l*/,DAT_0015d0ec/*=v*/,DAT_0015d594/*=m*/,DAT_0015d518/*=n*/,
                                   DAT_0015d590/*=line_src*/,DAT_0015d58c/*=line_ftr*/,DAT_0015d588/*=s*/,DAT_0015d584/*=o*/,DAT_0015d580/*=y*/,
                                   DAT_0015d574/*=genexpr*/,DAT_0015d574/*=genexpr*/,DAT_0015d57c/*=xyv*/,DAT_0015d27c/*=idx*/,DAT_0015d578/*=line_out*/)
             , iVar1 != 0)) &&
            ((DAT_0015d608 = PyCode_New(2,0,0x3b,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d604/*=probe_outlier_check*/,0x3f2,
                                        DAT_0015d108), DAT_0015d608 != 0 &&
             (iVar1 = PyTuple_Pack(3,DAT_0015d314/*=self*/,DAT_0015d0e4/*=src_matx*/,DAT_0015d60c/*=ent_src_matx*/), iVar1 != 0)))) &&
           ((DAT_0015d610 = PyCode_New(1,0,3,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d134/*=multi_probe_end*/,0x470,
                                       DAT_0015d108), DAT_0015d610 != 0 &&
            ((iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d614/*=is_set*/), iVar1 != 0 &&
             (DAT_0015d61c = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d618/*=disturb_ctl*/,0x48b,
                                        DAT_0015d108), DAT_0015d61c != 0)))))))) &&
         ((((((iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d620/*=reactor*/), iVar1 != 0 &&
              ((((((DAT_0015d628 = PyCode_New(1,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1
                                              ,DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d624/*=register_chamber_temp_comp*/,
                                              0x49c,DAT_0015d108), DAT_0015d628 != 0 &&
                   (iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d62c/*=eventtime*/), iVar1 != 0)) &&
                  (DAT_0015d634 = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                             DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d630/*=_handle_check_chamber_temp_comp*/,
                                             0x4a2,DAT_0015d108), DAT_0015d634 != 0)) &&
                 (((iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d62c/*=eventtime*/), iVar1 != 0 &&
                   (DAT_0015d63c = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1
                                              ,DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d638/*=get_status*/,
                                              0x4b0,DAT_0015d108), DAT_0015d63c != 0)) &&
                  ((iVar1 = PyTuple_Pack(0xb,DAT_0015d314/*=self*/,DAT_0015d3bc/*=data*/,DAT_0015d640/*=signed*/,DAT_0015d658/*=data_len*/,
                                         DAT_0015d654/*=ptr_bufs*/,DAT_0015d650/*=idx_data*/,DAT_0015d64c/*=datas*/,DAT_0015d280/*=i*/,
                                         DAT_0015d648/*=oft_tile*/,DAT_0015d644/*=v_len*/,DAT_0015d34c/*=d*/), iVar1 != 0 &&
                   ((DAT_0015d660 = PyCode_New(3,0,0xb,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,
                                               iVar1,DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,
                                               DAT_0015d65c/*=unzip_data*/,0x4b5,DAT_0015d108), DAT_0015d660 != 0
                    && (DAT_0015d664 = PyTuple_Pack(1,&_Py_TrueStruct), DAT_0015d664 != 0)))))))) &&
                (iVar1 = PyTuple_Pack(3,DAT_0015d314/*=self*/,DAT_0015d4dc/*=noz_temp*/,DAT_0015d668/*=noz_comp*/), iVar1 != 0)) &&
               (((DAT_0015d670 = PyCode_New(2,0,3,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                            DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d66c/*=get_temperature_compensate*/,
                                            0x4c4,DAT_0015d108), DAT_0015d670 != 0 &&
                 (iVar1 = PyTuple_Pack(4,DAT_0015d314/*=self*/,DAT_0015d4dc/*=noz_temp*/,DAT_0015d674/*=start_temp*/,DAT_0015d668/*=noz_comp*/),
                 iVar1 != 0)) &&
                (DAT_0015d67c = PyCode_New(3,0,4,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                           DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d678/*=get_temp_compensate*/,0x4c9
                                           ,DAT_0015d108), DAT_0015d67c != 0)))))) &&
             (((iVar1 = PyTuple_Pack(3,DAT_0015d314/*=self*/,DAT_0015d684/*=cmd_line*/,DAT_0015d680/*=showlog*/), iVar1 != 0 &&
               (DAT_0015d68c = PyCode_New(3,0,3,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d688/*=run_script_from_command*/,0x4d2,
                                          DAT_0015d108), DAT_0015d68c != 0)) &&
              (((DAT_0015d690 = PyTuple_Pack(1,&_Py_TrueStruct), DAT_0015d690 != 0 &&
                ((iVar1 = PyTuple_Pack(4,DAT_0015d314/*=self*/,DAT_0015d694/*=delay_s*/,DAT_0015d620/*=reactor*/,DAT_0015d62c/*=eventtime*/),
                 iVar1 != 0 &&
                 (DAT_0015d698 = PyCode_New(2,0,4,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                            DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d694/*=delay_s*/,
                                            0x4d8,DAT_0015d108), DAT_0015d698 != 0)))) &&
               (iVar1 = PyTuple_Pack(5,DAT_0015d314/*=self*/,DAT_0015d6a0/*=title*/,DAT_0015d69c/*=msg*/,DAT_0015d6a8/*=force*/,
                                     DAT_0015d6a4/*=ss*/), iVar1 != 0)))))) &&
            (((((DAT_0015d6b0 = PyCode_New(4,0,5,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                           DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d6ac/*=print_msg*/,0x4e0
                                           ,DAT_0015d108), DAT_0015d6b0 != 0 &&
                (DAT_0015d6b4 = PyTuple_Pack(1,&_Py_FalseStruct), DAT_0015d6b4 != 0)) &&
               (iVar1 = PyTuple_Pack(5,DAT_0015d314/*=self*/,DAT_0015d6b8/*=ck*/,DAT_0015d6a0/*=title*/,DAT_0015d6bc/*=err_code*/,
                                     DAT_0015d44c/*=vals*/), iVar1 != 0)) &&
              ((DAT_0015d6c4 = PyCode_New(5,0,5,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d6c0/*=check_reise*/,0x4ed,
                                          DAT_0015d108), DAT_0015d6c4 != 0 &&
               (iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d348/*=params*/), iVar1 != 0)))) &&
             (DAT_0015d6cc = PyCode_New(1,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d6c8/*=wait_moves*/,0x4f8,
                                        DAT_0015d108), DAT_0015d6cc != 0)))) &&
           ((((iVar1 = PyTuple_Pack(8,DAT_0015d314/*=self*/,DAT_0015d524/*=pos*/,DAT_0015cd60/*=speed*/,DAT_0015d6d0/*=wait*/,
                                    DAT_0015d680/*=showlog*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d518/*=n*/,DAT_0015d0ec/*=v*/), iVar1 != 0
              && (DAT_0015d6d8 = PyCode_New(5,0,8,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                            DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d6d4/*=gcode_move*/,
                                            0x503,DAT_0015d108), DAT_0015d6d8 != 0)) &&
             ((DAT_0015d6dc = PyTuple_Pack(2,&_Py_TrueStruct), DAT_0015d6dc != 0 &&
              (((iVar1 = PyTuple_Pack(4,DAT_0015d314/*=self*/,DAT_0015d318/*=x*/,DAT_0015d580/*=y*/,DAT_0015d6e0/*=z*/),
                iVar1 != 0 &&
                (DAT_0015d6e8 = PyCode_New(3,0,4,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                           DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d6e4/*=calc_z*/,0x50f
                                           ,DAT_0015d108), DAT_0015d6e8 != 0)) &&
               (iVar1 = PyTuple_Pack(1,DAT_0015d314/*=self*/), iVar1 != 0)))))) &&
            ((DAT_0015d6f0 = PyCode_New(1,0,1,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d6ec/*=get_z_now_comp*/,0x51b,
                                        DAT_0015d108), DAT_0015d6f0 != 0 &&
             (iVar1 = PyTuple_Pack(0xf,DAT_0015d314/*=self*/,DAT_0015d6f8/*=max_try*/,DAT_0015d6f4/*=nps*/,DAT_0015d704/*=last_msg*/,
                                   DAT_0015d700/*=Retry*/,DAT_0015d6fc/*=loop*/,DAT_0015d240/*=prozs*/,DAT_0015d27c/*=idx*/,DAT_0015d524/*=pos*/,
                                   DAT_0015d25c/*=gcode_cmd*/,DAT_0015d258/*=probe_z*/,DAT_0015d5a8/*=bst_zps*/,DAT_0015d24c/*=bst_z*/,DAT_0015d280/*=i*/,
                                   DAT_0015d0ec/*=v*/), iVar1 != 0)))))) &&
          ((DAT_0015d70c = PyCode_New(2,0,0xf,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                      DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d708/*=prec_get_zeor_z*/,0x528,
                                      DAT_0015d108), DAT_0015d70c != 0 &&
           (((DAT_0015d710 = PyTuple_Pack(1,DAT_0015ccc8), DAT_0015d710 != 0 &&
             (iVar1 = PyTuple_Pack(6,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d714/*=not_linear_a*/,DAT_0015d720/*=not_linear_b*/,
                                   DAT_0015d71c/*=not_linear_c*/,DAT_0015d718/*=comp_z*/), iVar1 != 0)) &&
            ((DAT_0015d728 = PyCode_New(2,0,6,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d724/*=cmd_SET_TEMP_NOT_LINEAR*/,0x54c,
                                        DAT_0015d108), DAT_0015d728 != 0 &&
             (((iVar1 = PyTuple_Pack(5,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d72c/*=run*/,DAT_0015d46c/*=file_path*/,
                                     DAT_0015d730/*=profile_str*/), iVar1 != 0 &&
               (DAT_0015d738 = PyCode_New(2,0,5,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                          DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d734/*=cmd_TEST_BED_MESH_CAL*/,0x561,
                                          DAT_0015d108), DAT_0015d738 != 0)) &&
              (iVar1 = PyTuple_Pack(0x18,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d73c/*=loopcnt*/,DAT_0015d778/*=move_xy_flag*/,
                                    DAT_0015d774/*=move_z_flag*/,DAT_0015d770/*=RETRACT_DIST*/,DAT_0015d76c/*=home_pos*/,DAT_0015d46c/*=file_path*/,DAT_0015d730/*=profile_str*/
                                    ,DAT_0015d768/*=save_file*/,DAT_0015d764/*=cfg_printer*/,DAT_0015d358/*=cnt*/,DAT_0015d25c/*=gcode_cmd*/,
                                    DAT_0015d760/*=max_value*/,DAT_0015d75c/*=min_value*/,DAT_0015d758/*=range_value*/,DAT_0015d754/*=avg_value*/,DAT_0015d750/*=median*/
                                    ,DAT_0015d74c/*=sigma*/,DAT_0015d748/*=positions*/,DAT_0015d5fc/*=time_str*/,DAT_0015d744/*=write_srt*/,
                                    DAT_0015d740/*=z_data_str*/,DAT_0015d368/*=p*/), iVar1 != 0)))))))))))))))) &&
      ((((DAT_0015d780 = PyCode_New(2,0,0x18,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                    DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d77c/*=cmd_TEST_REPROBE*/,0x57c,
                                    DAT_0015d108), DAT_0015d780 != 0 &&
         (iVar1 = PyTuple_Pack(8,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d784/*=parms*/,DAT_0015d798/*=pres_ver*/,DAT_0015d794/*=sta0*/,
                               DAT_0015d790/*=step_ver*/,DAT_0015d78c/*=sta1*/,DAT_0015d788/*=res*/), iVar1 != 0)) &&
        ((DAT_0015d7a0 = PyCode_New(2,0,8,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                    DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d79c/*=cmd_TEST_SWAP*/,0x5c3,
                                    DAT_0015d108), DAT_0015d7a0 != 0 &&
         (((iVar1 = PyTuple_Pack(3,DAT_0015d314/*=self*/,DAT_0015d7a8/*=web_request*/,DAT_0015d7a4/*=response*/), iVar1 != 0 &&
           (DAT_0015d7b0 = PyCode_New(2,0,3,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                      DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d7ac/*=platform_board_state_get*/,0x5d1,
                                      DAT_0015d108), DAT_0015d7b0 != 0)) &&
          ((iVar1 = PyTuple_Pack(1,DAT_0015d314/*=self*/), iVar1 != 0 &&
           ((((DAT_0015d7b8 = PyCode_New(1,0,1,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d7b4/*=get_suspended_det_status*/,0x5d6,
                                         DAT_0015d108), DAT_0015d7b8 != 0 &&
              (iVar1 = PyTuple_Pack(0xf,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d7bc/*=left_pos*/,DAT_0015d7dc/*=bak_mesh_z*/,
                                    DAT_0015d7d8/*=idxs*/,DAT_0015d7d4/*=prozs_bed*/,DAT_0015d7d0/*=prozs_bed_idxs*/,DAT_0015d7cc/*=prozs_slot*/,DAT_0015d7c8/*=prozs_slot_idxs*/
                                    ,DAT_0015d25c/*=gcode_cmd*/,DAT_0015d27c/*=idx*/,DAT_0015d524/*=pos*/,DAT_0015d258/*=probe_z*/,
                                    DAT_0015d7c4/*=bed_z_mid*/,DAT_0015d7c0/*=slot_z_mid*/), iVar1 != 0)) &&
             (DAT_0015d7e4 = PyCode_New(2,0,0xf,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d7e0/*=cmd_PRTOUCH_PLATFORM_DET*/,0x5da,
                                        DAT_0015d108), DAT_0015d7e4 != 0)) &&
            ((iVar1 = PyTuple_Pack(0x16,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d7e8/*=min_temp*/,DAT_0015d804/*=max_temp*/,
                                   DAT_0015d1ac/*=COUNT*/,DAT_0015d800/*=random_float*/,DAT_0015d7bc/*=left_pos*/,DAT_0015d218/*=ck_g28xy*/,DAT_0015d7dc/*=bak_mesh_z*/,
                                   DAT_0015d240/*=prozs*/,DAT_0015d25c/*=gcode_cmd*/,DAT_0015d204/*=old_hold*/,DAT_0015d27c/*=idx*/,DAT_0015d524/*=pos*/,
                                   DAT_0015d258/*=probe_z*/,DAT_0015d7fc/*=clr_pos*/,DAT_0015d7f8/*=clr_dis*/,DAT_0015d280/*=i*/,DAT_0015d7f4/*=des_xy*/,
                                   DAT_0015d7f0/*=des_z*/,DAT_0015d7ec/*=YStep*/,DAT_0015d0ec/*=v*/), iVar1 != 0 &&
             (DAT_0015d80c = PyCode_New(2,0,0x16,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d808/*=cmd_NOZZLE_CLEAR*/,0x621,
                                        DAT_0015d108), DAT_0015d80c != 0)))))))))))) &&
       (((iVar1 = PyTuple_Pack(8,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d810/*=run_sta*/,DAT_0015d81c/*=run_dis*/,DAT_0015d818/*=run_spd*/,
                               DAT_0015d814/*=run_rdo*/,DAT_0015d21c/*=syn_probe*/,DAT_0015d21c/*=syn_probe*/), iVar1 != 0 &&
         ((((DAT_0015d824 = PyCode_New(2,0,8,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d820/*=cmd_SAFE_MOVE_Z*/,0x691,
                                       DAT_0015d108), DAT_0015d824 != 0 &&
            (iVar1 = PyTuple_Pack(0x3d,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d278/*=gcode_file*/,DAT_0015d894/*=start_time*/,
                                  DAT_0015d620/*=reactor*/,DAT_0015d62c/*=eventtime*/,DAT_0015d890/*=chamber_temp_list*/,DAT_0015d764/*=cfg_printer*/,DAT_0015d080/*=probe*/,
                                  DAT_0015d508/*=phelper*/,DAT_0015d88c/*=exist_points*/,DAT_0015d888/*=config_points*/,DAT_0015d0e4/*=src_matx*/,DAT_0015d2a8/*=pos_pots*/,
                                  DAT_0015d234/*=cal_bst_probe_z*/,DAT_0015d234/*=cal_bst_probe_z*/,DAT_0015d268/*=probe_abnormal_retry*/,DAT_0015d268/*=probe_abnormal_retry*/,DAT_0015d2c0/*=get_regional_cal_data*/,
                                  DAT_0015d2c0/*=get_regional_cal_data*/,DAT_0015cfb4/*=regional_prtouch_switch*/,DAT_0015d884/*=x_cnt*/,DAT_0015d880/*=y_cnt*/,DAT_0015d298/*=start_x*/,
                                  DAT_0015d294/*=start_y*/,DAT_0015d290/*=end_x*/,DAT_0015d28c/*=end_y*/,DAT_0015d288/*=re_cnt*/,DAT_0015d87c/*=reg_pos_matx*/,
                                  DAT_0015d5b4/*=old_mesh*/,DAT_0015d580/*=y*/,DAT_0015d318/*=x*/,DAT_0015d878/*=y_range*/,DAT_0015d874/*=reg_src_matx*/,
                                  DAT_0015d870/*=value*/,DAT_0015d86c/*=func*/,DAT_0015d868/*=profile_name*/,DAT_0015d864/*=dx*/,DAT_0015d860/*=dy*/,
                                  DAT_0015d85c/*=points*/,DAT_0015d518/*=n*/,DAT_0015d0ec/*=v*/,DAT_0015d2a4/*=pos_matx*/,DAT_0015d858/*=idx_pt*/,
                                  DAT_0015d5b0/*=pt*/,DAT_0015d854/*=pro_pos*/,DAT_0015d24c/*=bst_z*/,DAT_0015d850/*=bed_mesh_center_point*/,DAT_0015d84c/*=msg_lst*/,
                                  DAT_0015d848/*=msg_new*/,DAT_0015d844/*=msg_err*/,DAT_0015d840/*=line_lst*/,DAT_0015d83c/*=line_new*/,DAT_0015d838/*=x_lst*/,
                                  DAT_0015d834/*=x_new*/,DAT_0015d830/*=end_time*/,DAT_0015d82c/*=chamber_temp_now*/,DAT_0015d828/*=vsd*/,DAT_0015d280/*=i*/,
                                  DAT_0015d0f0/*=line*/,DAT_0015d27c/*=idx*/), iVar1 != 0)) &&
           ((DAT_0015d89c = PyCode_New(2,0,0x3d,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                       DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d898/*=cmd_BED_MESH_CALIBRATE*/,0x6bf,
                                       DAT_0015d108), DAT_0015d89c != 0 &&
            (((iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/), iVar1 != 0 &&
              (DAT_0015d8a4 = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d8a0/*=cmd_BED_MESH_PROFILE*/,0x7c6,
                                         DAT_0015d108), DAT_0015d8a4 != 0)) &&
             (iVar1 = PyTuple_Pack(6,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d894/*=start_time*/,DAT_0015d280/*=i*/,
                                   DAT_0015d524/*=pos*/,DAT_0015d830/*=end_time*/), iVar1 != 0)))))) &&
          (((((DAT_0015d8ac = PyCode_New(2,0,6,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d8a8/*=cmd_TEST_PRTOUCH*/,0x7ce,
                                         DAT_0015d108), DAT_0015d8ac != 0 &&
              (iVar1 = PyTuple_Pack(2,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/), iVar1 != 0)) &&
             (DAT_0015d8b4 = PyCode_New(2,0,2,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d8b0/*=cmd_NEXT_HOMEZ_NACCU*/,0x7d9,
                                        DAT_0015d108), DAT_0015d8b4 != 0)) &&
            ((iVar1 = PyTuple_Pack(9,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d8b8/*=time_len*/,DAT_0015d8cc/*=a_list_len*/,
                                   DAT_0015d8c8/*=b_list_len*/,DAT_0015d8c4/*=c_list_len*/,DAT_0015d8c0/*=get_time*/,DAT_0015d280/*=i*/,DAT_0015d8bc/*=val*/)
             , iVar1 != 0 &&
             (DAT_0015d8d4 = PyCode_New(2,0,9,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d8d0/*=cmd_SET_CUMULATIVE_HEATING_TIME*/,0x7df,
                                        DAT_0015d108), DAT_0015d8d4 != 0)))) &&
           ((iVar1 = PyTuple_Pack(8,DAT_0015d314/*=self*/,DAT_0015d8dc/*=matrix*/,DAT_0015d8d8/*=comp_value*/,DAT_0015d8e8/*=z_matrix*/,DAT_0015d8e4/*=rows*/
                                  ,DAT_0015d8e0/*=cols*/,DAT_0015d39c/*=j*/,DAT_0015d0ec/*=v*/), iVar1 != 0 &&
            (((DAT_0015d8ec = PyCode_New(3,0,8,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                         DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d078/*=bed_mesh_fall_comp_axis*/,0x7fc,
                                         DAT_0015d108), DAT_0015d8ec != 0 &&
              (iVar1 = PyTuple_Pack(0xc,DAT_0015d314/*=self*/,DAT_0015d8dc/*=matrix*/,DAT_0015d8d8/*=comp_value*/,DAT_0015d8e8/*=z_matrix*/,
                                    DAT_0015d8f8/*=rotated_matrix*/,DAT_0015d8e4/*=rows*/,DAT_0015d8e0/*=cols*/,DAT_0015d8f4/*=max_d*/,DAT_0015d8f0/*=needed_len*/
                                    ,DAT_0015d280/*=i*/,DAT_0015d39c/*=j*/,DAT_0015d34c/*=d*/), iVar1 != 0)) &&
             (DAT_0015d8fc = PyCode_New(3,0,0xc,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,
                                        DAT_0015d10c,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d070/*=bed_mesh_fall_comp_diagonal*/,0x812,
                                        DAT_0015d108), DAT_0015d8fc != 0)))))))))) &&
        (iVar1 = PyTuple_Pack(0x1b,DAT_0015d314/*=self*/,DAT_0015d3ac/*=gcmd*/,DAT_0015d72c/*=run*/,DAT_0015d93c/*=ext_temp*/,DAT_0015d938/*=bed_temp*/,
                              DAT_0015d934/*=motor_enable*/,DAT_0015d930/*=bed_mesh_loop_path*/,DAT_0015d92c/*=all_mesh*/,DAT_0015d928/*=now_mesh*/,DAT_0015d924/*=before_mesh*/,
                              DAT_0015d280/*=i*/,DAT_0015d270/*=f*/,DAT_0015d920/*=mesh_bef*/,DAT_0015d91c/*=mesh_new*/,DAT_0015d918/*=mesh_diff*/,
                              DAT_0015d840/*=line_lst*/,DAT_0015d83c/*=line_new*/,DAT_0015d838/*=x_lst*/,DAT_0015d834/*=x_new*/,DAT_0015d914/*=datasets_array*/,
                              DAT_0015d910/*=error_values*/,DAT_0015d90c/*=mesh_error*/,DAT_0015d908/*=error_sum*/,DAT_0015d904/*=count*/,DAT_0015d5ec/*=row*/,
                              DAT_0015d8bc/*=val*/,DAT_0015d900/*=avg_error*/), iVar1 != 0)))))))) {
    DAT_0015d944 = PyCode_New(2,0,0x1b,0,3,DAT_0015d108,DAT_0015d10c,DAT_0015d10c,iVar1,DAT_0015d10c
                              ,DAT_0015d10c,DAT_0015d114/*=klippy/extras/prtouch_v3_wrapper.py*/,DAT_0015d940/*=cmd_BED_MESH_CAL_LOOP*/,0x82d,DAT_0015d108);
    return -(uint)(DAT_0015d944 == 0);
  }
  return -1;
}

