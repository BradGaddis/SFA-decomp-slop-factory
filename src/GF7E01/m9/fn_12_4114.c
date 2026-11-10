#include "types.h"

extern M2C_UNK fn_8003CE84();                       /* extern */
extern M2C_UNK fn_8003CFD0();                       /* extern */
extern M2C_UNK fn_800679D4();                       /* extern */
extern M2C_UNK fn_80067A14();                       /* extern */
extern M2C_UNK fn_12_5648();                        /* extern */
extern M2C_UNK fn_8015E8DC();                       /* extern */
extern f32 lbl_12_rodata_23C;
extern f32 lbl_12_rodata_2CC;
extern f32 lbl_12_rodata_2DC;
extern f32 lbl_12_rodata_2E0;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80223470;
extern M2C_UNK lbl_802B2900;

void fn_12_4114(void *arg0) {
    f32 vec[3] __attribute__((aligned(16)));
    u32 *temp_r4;
    s32 temp_r3;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((M2C_FIELD(arg0, u32 *, 0x368) != (u32) temp_r4) || (M2C_FIELD(arg0, u32 *, 0x36C) != *temp_r4)) {
        if ((u16) M2C_FIELD(arg0, u16 *, 8) != 0) {
            fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    if (((u8) M2C_FIELD(arg0, u8 *, 0xB1) >> 2U) & 1) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r3 >= 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x378) != (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
                fn_800679D4((u32) temp_r3, (u32) (s8) M2C_FIELD(arg0, u8 *, 0x378));
            }
        }
    } else {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r3 >= 0) {
            fn_80067A14((u32) temp_r3, (u32) temp_r4);
        }
    }
    fn_12_5648(arg0, 8);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x378) == (s8) M2C_FIELD(arg0, u8 *, 0x379)) {
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) ((f32) M2C_FIELD(arg0, s32 *, 0x90) + (lbl_12_rodata_2DC * lbl_80385B08));
        fn_8015E8DC(vec, &lbl_80223470, lbl_12_rodata_23C * lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + vec[0]);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + vec[1]);
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + vec[2]);
        M2C_FIELD(arg0, s32 *, 0x150) = (s32) ((f32) M2C_FIELD(arg0, s32 *, 0x150) + (lbl_12_rodata_2E0 * lbl_80385B08));
        M2C_FIELD(arg0, s32 *, 0x154) = (s32) ((f32) M2C_FIELD(arg0, s32 *, 0x154) + (lbl_12_rodata_2CC * lbl_80385B08));
    }
}
