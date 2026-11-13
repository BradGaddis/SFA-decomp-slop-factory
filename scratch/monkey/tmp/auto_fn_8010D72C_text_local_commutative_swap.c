#include "types.h"
extern u32 fn_8010D9C8();
extern u32 fn_8010D9D4();

extern void fn_8010E0CC();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802DCC50;
extern u32 lbl_803863E8;
extern const f32 lbl_8038A290;
extern const f32 lbl_8038A294;
extern const f32 lbl_8038A298;
extern const f32 lbl_8038A29C;
extern f32 lbl_8038A2A0;
extern const f32 lbl_8038A2A4;

u32 fn_8010D72C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u32 var_r3;
    temp_r6 * void;
    void *temp_r7;
    void *temp_r8;

    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (var_r3 != 0) {
        fn_80020288((s32) var_r3, 0);
        M2C_FIELD(var_r3, M2C_UNK **, 0x20) = (int *)(&fn_8010E0CC);
        M2C_FIELD(var_r3, u32 (**)(u32), 0x2C) = fn_8010D9D4;
        temp_r6 = (u8 *)&lbl_802DCC50 + 0x3E0;
        M2C_FIELD(var_r3, void (**)(), 0x28) = (void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_8010D9C8)))))))))))))))))))));
        temp_r8 = (u8 *)&lbl_802DCC50 + 0x260;
        temp_r7 = (u8 *)&lbl_802DCC50 + 0x560;
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        lbl_803863E8 = var_r3;
        M2C_FIELD(temp_r6, f32 *, 0x1C) = (f32) lbl_8038A290;
        M2C_FIELD(&lbl_802DCC50, s32 *, 0x3E0) = 0;
        M2C_FIELD(temp_r8, f32 *, 0x1C) = (f32) lbl_8038A290;
        M2C_FIELD(&lbl_802DCC50, s32 *, 0x260) = 0;
        M2C_FIELD(temp_r7, f32 *, 0x1C) = (f32) lbl_8038A290;
        M2C_FIELD(&lbl_802DCC50, s32 *, 0x560) = 0;
        M2C_FIELD(temp_r6, f32 *, 0x4C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r6, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r8, f32 *, 0x4C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r8, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r7, f32 *, 0x4C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r7, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r6, f32 *, 0x7C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r6, s32 *, 0x60) = 0;
        M2C_FIELD(temp_r8, f32 *, 0x7C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r8, s32 *, 0x60) = 0;
        M2C_FIELD(temp_r7, f32 *, 0x7C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r7, s32 *, 0x60) = 0;
        M2C_FIELD(temp_r6, f32 *, 0xAC) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r6, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r8, f32 *, 0xAC) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r8, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r7, f32 *, 0xAC) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r7, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r6, f32 *, 0xDC) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r6, s32 *, 0xC0) = 0;
        M2C_FIELD(temp_r8, f32 *, 0xDC) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r8, s32 *, 0xC0) = 0;
        M2C_FIELD(temp_r7, f32 *, 0xDC) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r7, s32 *, 0xC0) = 0;
        M2C_FIELD(temp_r6, f32 *, 0x10C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r6, s32 *, 0xF0) = 0;
        M2C_FIELD(temp_r8, f32 *, 0x10C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r8, s32 *, 0xF0) = 0;
        M2C_FIELD(temp_r7, f32 *, 0x10C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r7, s32 *, 0xF0) = 0;
        M2C_FIELD(temp_r6, f32 *, 0x13C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r6, s32 *, 0x120) = 0;
        M2C_FIELD(temp_r8, f32 *, 0x13C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r8, s32 *, 0x120) = 0;
        M2C_FIELD(temp_r7, f32 *, 0x13C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r7, s32 *, 0x120) = 0;
        M2C_FIELD(temp_r6, f32 *, 0x16C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r6, s32 *, 0x150) = 0;
        M2C_FIELD(temp_r8, f32 *, 0x16C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r8, s32 *, 0x150) = 0;
        M2C_FIELD(temp_r7, f32 *, 0x16C) = (f32) lbl_8038A290;
        M2C_FIELD(temp_r7, s32 *, 0x150) = 0;
        fn_800FADE0(lbl_8038A290, lbl_8038A290, lbl_8038A290, lbl_8038A294, lbl_8038A298);
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1)) {
            fn_800FADE0(lbl_8038A290, lbl_8038A290, lbl_8038A290, lbl_8038A29C, lbl_8038A29C);
            fn_800FADE0(lbl_8038A290, lbl_8038A290, lbl_8038A290, lbl_8038A2A0, lbl_8038A298);
            return fn_800FADE0(lbl_8038A290, lbl_8038A290, lbl_8038A290, lbl_8038A2A4, lbl_8038A298);
        }
        fn_800FADE0(lbl_8038A290, lbl_8038A290, lbl_8038A290, lbl_8038A294, lbl_8038A298);
        fn_800FADE0(lbl_8038A290, lbl_8038A290, lbl_8038A290, lbl_8038A2A4, lbl_8038A298);
        var_r3 = fn_800FADE0(lbl_8038A290, lbl_8038A290, lbl_8038A290, lbl_8038A2A4, lbl_8038A298);
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
