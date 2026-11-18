#include "types.h"
extern u32 fn_800987B0();
extern u32 fn_800988D4();
extern u32 fn_80098934();
extern u32 fn_80098D34();
extern u32 fn_80098D60();

M2C_UNK fn_80011CCC(s32, s32);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80234658;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385438;
extern M2C_UNK lbl_80385440;
extern u8 lbl_80385C90;
extern s16 lbl_80385F96;
extern const f32 lbl_803887AC;
extern volatile f32 lbl_803887BC;
extern const f32 lbl_803887D4;
extern const f32 lbl_803887F8;
extern f32 lbl_8038880C;
extern const f32 lbl_80388828;
extern const f32 lbl_8038882C;
extern f32 lbl_80388870;
extern f32 lbl_80388874;
extern const f32 lbl_80388878;
extern f32 lbl_8038887C;
extern const f32 lbl_80388880;

u32 fn_80099F6C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 temp_r29;
    u32 temp_ret;
    s32 temp_r30;
    u32 temp_r3;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1, 0x400U);
    *((s32 *) &temp_r3) = temp_ret;
    if (!(temp_r3)) {
        return temp_r3;
    }
        temp_r30 = arg4 * 2;
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x190;
        fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        temp_r29 = arg4 * 4;
        M2C_FIELD(temp_r3, s32 *, 0x1C) = (s32) *((u8 *)&lbl_80234658 + 0x38 + temp_r29);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x4000);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x8000);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) *((u8 *)&lbl_80385438 + temp_r30);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80098D60;
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_80098D34);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float, float, float))(fn_80098934);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_800988D4);
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32), 0xC4) = (unsigned int (*)(unsigned int, unsigned int, unsigned int))((unsigned char *)(fn_800987B0));
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x800);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x118) = (s16) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x11A) = (s16) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x11C) = (s16) M2C_FIELD(arg2, s16 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) M2C_FIELD(arg3, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(arg3, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(arg3, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x11E) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x120) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x122) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x11E) = (s16) ((fn_80015AFC(3U) - 0x80) * 4);
        M2C_FIELD(temp_r3, s16 *, 0x120) = (s16) ((fn_80015AFC(3U) - 0x80) * 8);
        M2C_FIELD(temp_r3, s16 *, 0x122) = (s16) ((fn_80015AFC(3U) - 0x80) * 2);
        fn_800139B8(temp_r3 + 0x124, temp_r3 + 0x118, 4U, temp_r3 + 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r3, f32 *, 0x100);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r3, f32 *, 0x104);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r3, f32 *, 0x108);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r3, s16 *, 0x118);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r3, s16 *, 0x11A);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r3, s16 *, 0x11C);
        fn_80011CCC(temp_r3 + 0x40, temp_r3 + 0x124);
        switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C)) { /* irregular */
        default:
        M2C_FIELD(temp_r3, s16 *, 0x17A) = 2;
        M2C_FIELD(temp_r3, s16 *, 0x178) = 1;
        fn_8001F4C0((void *) temp_r3, (M2C_FIELD(((u8 *)&lbl_80234658 + (arg4 * 8)), s32 *, 4) * 2) & 0xFFFE);
        M2C_FIELD(temp_r3, s32 *, 0x16C) = 0x70800;
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_803887BC;
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_80388870;
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_80388874;
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) lbl_80388828;
        break;
        case 30:
        M2C_FIELD(temp_r3, s16 *, 0x17A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x178) = 0;
        fn_8001F4C0((void *) temp_r3, (s32) (u16) *((u8 *)&lbl_80234658 + (arg4 * 8)));
        M2C_FIELD(temp_r3, s32 *, 0x16C) = (s32) (((0xA - (lbl_80385C90 * 2)) + (fn_80015AFC(3U) >> 4)) * 0x3C00);
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_803887AC;
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_803887AC;
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_803887AC;
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) lbl_80388878;
        break;
        case 31:
        M2C_FIELD(temp_r3, s16 *, 0x17A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x178) = 1;
        fn_8001F4C0((void *) temp_r3, (*((u8 *)&lbl_80234658 + (arg4 * 8)) * 2) & 0xFFFE);
        M2C_FIELD(temp_r3, s32 *, 0x16C) = (s32) ((((3 - lbl_80385C90) + (fn_80015AFC(3U) >> 6)) * 0x3C00) + 0x1E00);
        M2C_FIELD(temp_r3, f32 *, 0x154) = (f32) lbl_803887AC;
        M2C_FIELD(temp_r3, f32 *, 0x158) = (f32) lbl_803887AC;
        M2C_FIELD(temp_r3, f32 *, 0x15C) = (f32) lbl_803887AC;
        M2C_FIELD(temp_r3, f32 *, 0x160) = (f32) lbl_8038882C;
        break;
        }
        M2C_FIELD(temp_r3, s16 *, 0x176) = (s16) arg4;
        M2C_FIELD(temp_r3, f32 *, 0x164) = (f32) *((u8 *)&lbl_80234658 + 0x18 + temp_r29);
        M2C_FIELD(temp_r3, s16 *, 0x182) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x17E) = (s16) *((u8 *)&lbl_80385440 + temp_r30);
        M2C_FIELD(temp_r3, s16 *, 0x180) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x174) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x170) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x170) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x170) + (fn_80015AFC(3U) << 8));
        M2C_FIELD(temp_r3, s16 *, 0x17C) = 0xA00;
        M2C_FIELD(temp_r3, f32 *, 0x168) = (f32) (((lbl_8038880C * (f32) arg4) + lbl_8038887C) * ((lbl_80388880 * (f32) fn_80015AFC(3U) * lbl_803887D4) + lbl_803887F8));
        lbl_80385F96 += 1;
}
