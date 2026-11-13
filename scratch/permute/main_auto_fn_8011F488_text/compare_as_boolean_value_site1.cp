#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B08;
extern "C" f32 lbl_8038A760;
extern "C" const f32 lbl_8038A7A4;

extern "C" void fn_8011F488(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r31;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_ctr;
    s32 var_r3;
    u32 *temp_r3;
    u8 *var_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0xC0);
    fn_8001DA20(0U, (u32) &arg_sp10);
    var_r3 = 1;
    var_ctr = 2;
    var_r31 = (unsigned char *) (temp_r31 + 0xC0);
    do {
        switch (var_r3) {                           /* irregular */
        case 1:
            temp_r5 = var_r3 + 0xD8;
            if ((s8) M2C_FIELD(temp_r5 + arg0, M2C_UNK *, 0) != 0) {
                temp_r0 = M2C_FIELD(var_r31, s32 *, 0x94);
                if (temp_r0 < 0x2000) {
                    M2C_FIELD(var_r31, s32 *, 0x94) = (s32) ((lbl_8038A7A4 * lbl_80385B08) + (f32) temp_r0);
                } else {
                    M2C_FIELD(var_r31, s32 *, 0x94) = 0x2000;
                    M2C_FIELD(arg0 + temp_r5, M2C_UNK *, 0) = 0;
                }
            } else {
                M2C_FIELD(var_r31, s32 *, 0x94) = (s32) (M2C_FIELD(var_r31, s32 *, 0x94) * -1);
                temp_r0_2 = M2C_FIELD(var_r31, s32 *, 0x94);
                if ((temp_r0_2 < 0x2000) != 0) {
                    M2C_FIELD(var_r31, s32 *, 0x94) = (s32) ((lbl_8038A7A4 * lbl_80385B08) + (f32) temp_r0_2);
                } else {
                    M2C_FIELD(var_r31, s32 *, 0x94) = 0x2000;
                    M2C_FIELD(arg0 + temp_r5, M2C_UNK *, 0) = 1;
                }
                M2C_FIELD(var_r31, s32 *, 0x94) = (s32) (M2C_FIELD(var_r31, s32 *, 0x94) * -1);
            }
            break;
        case 2:
            temp_r5_2 = var_r3 + 0xD8;
            if ((s8) M2C_FIELD(arg0 + temp_r5_2, M2C_UNK *, 0) != 0) {
                temp_r0_3 = M2C_FIELD(var_r31, s32 *, 0x90);
                if (temp_r0_3 < 0x38E3) {
                    M2C_FIELD(var_r31, s32 *, 0x90) = (s32) ((lbl_8038A760 * lbl_80385B08) + (f32) temp_r0_3);
                } else {
                    M2C_FIELD(var_r31, s32 *, 0x90) = 0x38E3;
                    M2C_FIELD(arg0 + temp_r5_2, M2C_UNK *, 0) = 0;
                }
            } else {
                M2C_FIELD(var_r31, s32 *, 0x90) = (s32) (M2C_FIELD(var_r31, s32 *, 0x90) * -1);
                temp_r0_4 = M2C_FIELD(var_r31, s32 *, 0x90);
                if (temp_r0_4 < 0x2000) {
                    M2C_FIELD(var_r31, s32 *, 0x90) = (s32) ((lbl_8038A760 * lbl_80385B08) + (f32) temp_r0_4);
                } else {
                    M2C_FIELD(var_r31, s32 *, 0x90) = 0x2000;
                    M2C_FIELD(arg0 + temp_r5_2, M2C_UNK *, 0) = 1;
                }
                M2C_FIELD(var_r31, s32 *, 0x90) = (s32) (M2C_FIELD(var_r31, s32 *, 0x90) * -1);
            }
            break;
        }
        var_r3 += 1;
        var_r31 += 0xC0;
        var_ctr -= 1;
    } while (var_ctr != 0);
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x10);
    if (temp_r3 != NULL) {
        if (((u32) temp_r3 != (u32) M2C_FIELD(arg0, u32 *, 0xD0)) || ((u32) *temp_r3 != (u32) M2C_FIELD(arg0, u32 *, 0xD4))) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
    } else {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
