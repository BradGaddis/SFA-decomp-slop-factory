#include "types.h"

extern s32 OSDisableInterrupts(void);
extern s32 _savegpr_27(void);
extern s32 fn_19_8D00(s32, s32, f32);
extern void OSRestoreInterrupts(s32);
extern void _restgpr_27(void);
extern M2C_UNK fn_19_8A00();
extern u8 lbl_19_bss_18[];
extern u8 lbl_19_data_B388[];
extern u8 lbl_19_rodata_E8[];

void fn_19_8F20(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, M2C_UNK arg_sp0) {
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r0;
    s32 temp_r27;
    s32 temp_r30;
    s32 var_ctr;
    s32 var_r3;

    if ((u16) arg0 == 0) {
        if ((s8) M2C_FIELD(lbl_19_bss_18, u8 *, 0x84D0) == 0) {
            M2C_FIELD(lbl_19_bss_18, u8 *, 0x84D0) = 1U;
            M2C_FIELD(lbl_19_bss_18, f32 *, 0x84CC) = (f32) M2C_FIELD(lbl_19_rodata_E8, f32 *, 0x70);
        }
        temp_r27 = OSDisableInterrupts();
        if ((s32) M2C_FIELD(lbl_19_data_B388, s32 *, 0x4AC) < 0x460) {
            temp_f1 = (((M2C_FIELD(lbl_19_rodata_E8, f32 *, 0x78) * (f32) (0x460 - M2C_FIELD(lbl_19_data_B388, s32 *, 0x4AC))) + M2C_FIELD(lbl_19_rodata_E8, f32 *, 0x74)) / M2C_FIELD(lbl_19_rodata_E8, f32 *, 0x74)) * (f32) M2C_FIELD(lbl_19_data_B388, u32 *, 0x3B4);
            M2C_FIELD(lbl_19_bss_18, f32 *, 0x84D4) = temp_f1;
            if (temp_f1 > (f32) M2C_FIELD(lbl_19_rodata_E8, f64 *, 0x80)) {
                M2C_FIELD(lbl_19_bss_18, f32 *, 0x84D4) = (f32) M2C_FIELD(lbl_19_rodata_E8, f32 *, 0x88);
            }
        } else if ((s32) M2C_FIELD(lbl_19_data_B388, s32 *, 0x4AC) > 0x690) {
            M2C_FIELD(lbl_19_bss_18, f32 *, 0x84D4) = (f32) ((f32) M2C_FIELD(lbl_19_data_B388, u32 *, 0x3B4) * (M2C_FIELD(lbl_19_rodata_E8, f32 *, 0x74) / (f32) (((M2C_FIELD(lbl_19_data_B388, s32 *, 0x4AC) - 0x690) * 5) + 0x690)));
        } else {
            M2C_FIELD(lbl_19_bss_18, f32 *, 0x84D4) = (f32) M2C_FIELD(lbl_19_data_B388, u32 *, 0x3B4);
        }
        temp_f2 = M2C_FIELD(lbl_19_bss_18, f32 *, 0x84CC) + M2C_FIELD(lbl_19_bss_18, f32 *, 0x84D4);
        M2C_FIELD(lbl_19_bss_18, f32 *, 0x84CC) = temp_f2;
        temp_r30 = (s32) temp_f2;
        M2C_FIELD(lbl_19_bss_18, f32 *, 0x84CC) = (f32) (temp_f2 - (f32) temp_r30);
        fn_19_8D00(temp_r30, (s32) (lbl_19_bss_18 + 0x84AC), (f32) M2C_FIELD(lbl_19_rodata_E8, f64 *, 0x10));
        if (temp_r30 != 0) {
            var_r3 = 0;
            var_ctr = temp_r30;
            if ((u32) temp_r30 > 0U) {
loop_12:
                if ((s32) M2C_FIELD(lbl_19_data_B388, s32 *, 0x4AC) != 0x2000) {
                    temp_r0 = M2C_FIELD(lbl_19_data_B388, s32 *, 0x4A8) + 1;
                    *(lbl_19_bss_18 + 0x44A8 + (M2C_FIELD(lbl_19_data_B388, s32 *, 0x4A8) * 2)) = (lbl_19_bss_18 + 0x84AC)[var_r3];
                    M2C_FIELD(lbl_19_data_B388, s32 *, 0x4A8) = temp_r0;
                    if (temp_r0 == 0x2000) {
                        M2C_FIELD(lbl_19_data_B388, s32 *, 0x4A8) = 0;
                    }
                    var_r3 += 2;
                    M2C_FIELD(lbl_19_data_B388, s32 *, 0x4AC) = (s32) (M2C_FIELD(lbl_19_data_B388, s32 *, 0x4AC) + 1);
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                        goto loop_12;
                    }
                }
            }
        }
        OSRestoreInterrupts(temp_r27);
        return;
    }
    fn_19_8A00((u16) arg0);
}
