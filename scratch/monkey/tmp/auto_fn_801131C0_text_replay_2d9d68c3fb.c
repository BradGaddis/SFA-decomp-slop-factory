#include "types.h"
extern u32 fn_80113328();
extern u32 fn_80113334();

extern void fn_80113498();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386410;
extern const f32 lbl_8038A488;
extern const f32 lbl_8038A48C;
extern const f32 lbl_8038A490;
extern f32 lbl_8038A494;
extern f32 lbl_8038A498;
extern const f32 lbl_8038A49C;
extern const f32 lbl_8038A4A0;
extern const f32 lbl_8038A4A4;
extern const f32 lbl_8038A4A8;
extern f32 lbl_8038A4AC;
extern f32 lbl_8038A4B0;
extern f32 lbl_8038A4B4;
extern const f32 lbl_8038A4B8;
extern const f32 lbl_8038A4BC;

u32 fn_801131C0(u32 arg0) {
    u32 temp_r31;
    u32 var_r3;

    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r31 = var_r3;
    if (temp_r31 != 0) {
        fn_80020288((s32) var_r3, 0);
        M2C_FIELD(temp_r31, M2C_UNK **, 0x20) = (int *)(&fn_80113498);
        M2C_FIELD(temp_r31, u32 (**)(s32), 0x2C) = fn_80113334;
        M2C_FIELD(temp_r31, void (**)(), 0x28) = (void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_80113328)))))))))))))))))))));
        M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 1);
        lbl_80386410 = temp_r31;
        fn_800FADE0(lbl_8038A488, lbl_8038A48C, lbl_8038A490, lbl_8038A494, lbl_8038A498);
        fn_800FADE0(lbl_8038A49C, lbl_8038A4A0, lbl_8038A490, lbl_8038A4A4, lbl_8038A4A8);
        fn_800FADE0(lbl_8038A4AC, lbl_8038A4B0, lbl_8038A490, lbl_8038A498, lbl_8038A498);
        fn_800FADE0(lbl_8038A4AC, lbl_8038A4B0, lbl_8038A490, lbl_8038A498, lbl_8038A498);
        var_r3 = (u32) &lbl_802A2B60;
        M2C_FIELD(temp_r31, f32 *, 0x7C) = (f32) lbl_8038A4B4;
        M2C_FIELD(temp_r31, f32 *, 0xCC) = (f32) lbl_8038A4B8;
        M2C_FIELD(temp_r31, f32 *, 0x11C) = (f32) lbl_8038A4BC;
        M2C_FIELD(temp_r31, f32 *, 0x16C) = (f32) lbl_8038A4BC;
        M2C_FIELD(temp_r31, f32 *, 0x190) = (f32) lbl_8038A4B8;
        M2C_FIELD(temp_r31, f32 *, 0x194) = (f32) lbl_8038A4BC;
        if ((u8) M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13F) == 2) {
            M2C_FIELD(temp_r31, s32 *, 0x38) = 3;
        }
        M2C_FIELD(temp_r31, s8 *, 0x19C) = 1;
    }
    return var_r3;
}
