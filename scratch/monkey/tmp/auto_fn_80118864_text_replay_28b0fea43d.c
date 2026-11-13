#include "types.h"
extern u32 fn_80118B08();
extern u32 fn_8003D75C();
extern u32 fn_8011929C();
extern u32 fn_80118B0C();

extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern f32 lbl_8038A614;
extern const f32 lbl_8038A624;
extern f32 lbl_8038A660;
extern const f32 lbl_8038A664;

u32 fn_80118864(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 *temp_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if ((temp_r0 >= 0) && (temp_r0 & 0x80)) {
        M2C_FIELD(arg0, s8 *, 0xFE) = 1;
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) & 0xFFFFFF7F);
    } else {
        M2C_FIELD(arg0, s8 *, 0xFE) = 0;
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_2 != 0) {
        if (temp_r0_2 < 0) {
            if (temp_r0_2 < -2) {
                goto block_11;
            }
            M2C_FIELD(arg0, u32 (**)(u32, f32), 0x20) = (unsigned int (*)(unsigned int, float))(fn_80118B0C);
        } else {
block_11:
            M2C_FIELD(arg0, u32 (**)(u32, f32), 0x20) = (unsigned int (*)(unsigned int, float))(fn_80118B0C);
        }
    } else {
        M2C_FIELD(arg0, u32 (**)(u32, f32), 0x20) = (unsigned int (*)(unsigned int, float))(fn_80118B0C);
    }
    M2C_FIELD(arg0, void (**)(void *), 0x2C) = (void (*)(void *))(fn_8011929C);
    M2C_FIELD(arg0, void (**)(void *), 0x24) = (void (*)(void *))(fn_8003D75C);
    M2C_FIELD(arg0, void (**)(), 0x28) = (void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80118B08)))))))))))))));
    M2C_FIELD(arg0, s16 *, 0xE) = 0x140;
    fn_8015E904(arg0 + 0xD0, (void *) arg2);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) < 0) {
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) (lbl_8038A614 * M2C_FIELD(arg0, f32 *, 0xD0));
        M2C_FIELD(arg0, f32 *, 0xD4) = (f32) (lbl_8038A614 * M2C_FIELD(arg0, f32 *, 0xD4));
        M2C_FIELD(arg0, f32 *, 0xD8) = (f32) (lbl_8038A614 * M2C_FIELD(arg0, f32 *, 0xD8));
    } else {
        M2C_FIELD(arg0, f32 *, 0xD0) = (f32) (lbl_8038A660 * M2C_FIELD(arg0, f32 *, 0xD0));
        M2C_FIELD(arg0, f32 *, 0xD4) = (f32) (lbl_8038A660 * M2C_FIELD(arg0, f32 *, 0xD4));
        M2C_FIELD(arg0, f32 *, 0xD8) = (f32) (lbl_8038A660 * M2C_FIELD(arg0, f32 *, 0xD8));
    }
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) (M2C_FIELD(arg0, f32 *, 0xD0) * lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) (M2C_FIELD(arg0, f32 *, 0xD4) * lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) (M2C_FIELD(arg0, f32 *, 0xD8) * lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, s32 *, 0xA8) = 0x261;
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) lbl_8038A5D4;
    M2C_FIELD(arg0, f32 *, 0xA0) = (f32) lbl_8038A5D4;
    M2C_FIELD(arg0, f32 *, 0x9C) = (f32) lbl_8038A5D4;
    M2C_FIELD(arg0, u32 *, 0xE0) = arg3;
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (lbl_8038A664 + ((f32) (fn_8015F430() >> 0xB) / lbl_8038A624));
    M2C_FIELD(arg0, s8 *, 0xFD) = 1;
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
    M2C_FIELD(arg0, f32 *, 0xDC) = farg0;
    M2C_FIELD(arg0, u32 *, 0xE4) = arg4;
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) ((f32) (fn_8015F430() >> 0xB) / lbl_8038A624);
    M2C_FIELD(arg0, s32 **, 0xC0) = NULL;
    temp_r3 = M2C_FIELD(arg0, s32 **, 0xC0);
    if (temp_r3 != NULL) {
        var_r0 = *temp_r3;
    } else {
        var_r0 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0xC4) = var_r0;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, s16 *, 0x100) = -1;
    return (u32) temp_r3;
}
