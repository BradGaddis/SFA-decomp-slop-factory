#include "types.h"

extern "C" void DCFlushRange(void *, u32);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" s32 fn_800D6DF4();
extern "C" s32 fn_80181810(void *, s32);
extern "C" s32 fn_80181D70(s32, void *);
extern "C" s32 fn_801819CC(void *);
extern "C" s32 fn_80188110(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_80182604(s32, s32, s32, s32, s32);
extern "C" s32 fn_80182218(s32, s32, s32, s32, s32);
extern "C" s32 fn_801862C0(s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_801849A4(s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_80185370(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_801855BC(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_801861BC(s32, s32, s32, s32, s32);
extern "C" s32 fn_80184F1C(s32, s32, s32, s32);
extern "C" s32 fn_8018507C(s32, s32, s32);
extern "C" s32 fn_80181854();
extern "C" s32 fn_800F5414(void *);
extern "C" s32 fn_801F9500();
extern "C" f32 fn_8015EFD0(s32);
extern "C" f32 fn_8015F068(s32);

__declspec(section ".data") extern u8 lbl_8021559C;
__declspec(section ".data") extern u8 lbl_8025B138;
__declspec(section ".data") extern u8 lbl_8025B178;
__declspec(section ".data") extern u8 lbl_802D2D40;
__declspec(section ".data") extern u8 lbl_802D3A00;

extern "C" u8 *lbl_80386248;
extern "C" s32 lbl_8038624C;
extern "C" u32 lbl_80386250;
extern "C" u8 lbl_80386254;
extern "C" const f32 lbl_80389864;
extern "C" const f64 lbl_80389870;
extern "C" const f32 lbl_80389878;
extern "C" const f32 lbl_8038987C;
extern "C" const f64 lbl_80389880;
extern "C" const f32 lbl_80389888;
extern "C" const f32 lbl_803898BC;
extern "C" const f32 lbl_803898DC;
extern "C" const f32 lbl_803898EC;

extern "C" void fn_800EDDC4(u32 arg0) {
    u32 self;
    s32 i;
    s32 idx;
    u8 *ptr;
    f32 __attribute__((aligned(16))) f_val;
    f32 temp_f26;
    f32 f25;
    f32 f24;
    f64 d_val;


    self = self;
    fn_800D6DF4();
    if ((s8) lbl_80386254 == 0) {
        lbl_80386250 = 1U;
        lbl_80386254 = 1;
    }
    if (lbl_80386250 != 0U) {
        lbl_80386248 = &lbl_802D3A00;
        fn_80181810(&lbl_802D3A00, 0xE0);
        fn_80181D70(0, &lbl_8025B138);
        fn_801819CC(&lbl_8025B178);
        fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C);
        fn_80182604(1, 1, 1, 0, 0);
        fn_80182218(0, 1, 4, 0, 0x7D);
        fn_801862C0(0, 0, 0, 4, 0, 0, 5);
        fn_801849A4(4, 0, 0, 1, 0, 0, 2);
        fn_80185370(0, 0xF, 0xF, 0xF, 0xA, 0, 0, 0, 1, 0);
        fn_801855BC(0, 7, 5, 4, 7, 0, 0, 0, 1, 0, 0, 0);
        fn_801861BC(7, 0, 0, 7, 0);
        fn_80184F1C(1, 4, 5, 0);
        fn_8018507C(1, 3, 0);
        /* add `extern f32 fn_80181854(s32);` at file scope if retail shows a bare `bl` with no conversion */
        lbl_8038624C = fn_80181854();
        DCFlushRange(&lbl_802D3A00, (u32) lbl_8038624C);
        lbl_80386250 = 0U;
    }
    M2C_FIELD(self, f32 *, 0x10) = (f32) lbl_80389864;
    M2C_FIELD(self, f32 *, 0x14) = (f32) lbl_803898BC;
    M2C_FIELD(self, f32 *, 0x18) = (f32) lbl_80389864;
    M2C_FIELD(self, f32 *, 0x1C) = (f32) lbl_80389864;
    M2C_FIELD(self, f32 *, 0x20) = (f32) lbl_80389864;
    M2C_FIELD(self, f32 *, 0x24) = (f32) lbl_803898EC;
    M2C_FIELD(self, f32 *, 0x28) = (f32) lbl_80389864;
    M2C_FIELD(self, f32 *, 0x30) = (f32) lbl_803898DC;
    M2C_FIELD(self, f32 *, 0x34) = (f32) lbl_80389864;
    M2C_FIELD(self, f32 *, 0x38) = (f32) lbl_80389864;
    M2C_FIELD(self, u32 *, 0x3C) = (u32) fn_800F5414(&lbl_8021559C);

    ptr = &lbl_802D2D40;
    i = 0;
    do {
        if ((f32) lbl_80389864 ==
            (f32) (((f32) lbl_80389888 * (f32) fn_801F9500()) / (f32) lbl_80389878)) {
            d_val = (f64) lbl_80389880;
        } else {
            temp_f26 = (f32) (((f32) lbl_80389888 * (f32) fn_801F9500()) / (f32) lbl_80389878);
            d_val = __frsqrte((f32) (((f32) lbl_80389888 * (f32) fn_801F9500()) /
                                     (f32) lbl_80389878)) *
                    temp_f26;
        }
        temp_f26 = (f32) d_val;
        idx = (s32) (f32) ((fn_801F9500() << 16) / 32767);
        f24 = (f32) (temp_f26 * (f32) fn_8015EFD0(idx));
        f25 = (f32) (((f32) lbl_8038987C * (f32) fn_801F9500()) / (f32) lbl_80389878);
        *(f32 *) (ptr + 0) = (f32) (temp_f26 * (f32) fn_8015F068(idx));
        *(f32 *) (ptr + 4) = f25;
        *(f32 *) (ptr + 8) = f24;
        ptr += 0xC;
        i++;
    } while (i < 0x3C);
}
