#include "types.h"
extern u32 fn_8003D1D4();
extern void fn_8008EBB0();
extern void fn_8008EB2C();
extern void fn_8001747C(u32, ...);
extern void fn_8018DA10();
extern f32 fn_8018E754(s32, f32);
extern u32 fn_8018E7A8();

__declspec(section ".data") extern M2C_UNK lbl_8022244C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_8020B4C8;
extern u32 lbl_80385F18;
extern const M2C_UNK lbl_803885C0;
extern const f32 lbl_803885B8;

u32 fn_80090154(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3;
    u32 var_r3;

    var_r3 = arg0;
    if (var_r3 == 0) {
        var_r3 = lbl_80385F18;
        if (var_r3 != 0) {
            goto block_4;
        }
        return 0U;
    }
block_4:
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, var_r3, -1U, 0x78U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x78;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (M2C_UNK *)(&lbl_803885C0);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8008EBB0);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_8008EB2C);
        M2C_FIELD(temp_r3, s16 *, 0x38) = (s16) arg2;
        M2C_FIELD(temp_r3, s16 *, 0x3A) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0x3E) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x44) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x48) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x3D) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x3C) = 0;
        if (((s32) arg1 >= 0) && ((s32) arg1 < 0x4C)) {
            fn_8018DA10(arg2, *((u32 *)&lbl_8022244C + (arg1 * 3)), 0U);
            fn_8018E7A8((s32) arg2);
            fn_8018E754((s32) arg2, lbl_803885B8);
            M2C_FIELD(temp_r3, s16 *, 0x3E) = 4;
        }
        M2C_FIELD(temp_r3, s32 *, 0x40) = 0;
        if ((u32) lbl_80385F18 != 0) {
            { u8 *q; q = (u8 *) lbl_80385F18; q += (arg2 * 4); *(u32 *)(q + 0x38) = temp_r3; }
        }
        fn_8001747C((u32)&lbl_8020B4C8, arg2, *((u32 *)&lbl_8022244C + (arg1 * 3)));
        return temp_r3;
    }
    return 0U;
}
