#include "types.h"

extern u8 lbl_802995E0[];
extern s16 lbl_8022BE10[];
extern s16 lbl_8022BE28[];
__declspec(section ".rodata") extern const f32 lbl_6_rodata_588;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_58C;
__declspec(section ".rodata") extern const f32 lbl_6_rodata_590;

extern void fn_800A0E08();
extern void* memcpy(void*, const void*, u32);
extern void fn_8018D130();
extern void fn_801803D0(u32, f32, f32, f32);
extern void fn_80160B24();
extern void fn_8_4E5C();
extern void fn_8017B3E8();
extern void fn_80160030();
extern void fn_800A7204();
extern void fn_800A8D5C();
extern void fn_800A6ECC();
extern void fn_800A16B4();

void fn_6_3C38(u8 *parg) {
    u8 *p = (u8 *)(u32)parg;
    s16 *q;
    s16 *r;
    s32 i;

    fn_800A0E08(10);
    memcpy(lbl_802995E0 + 0x44, p + 0x2DC, 0xF0);
    fn_8018D130();
    fn_801803D0(0x1555, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590);
    q = lbl_8022BE10;
    r = lbl_8022BE28 + 0xC;
    for (i = 0; i < 6; i++) {
        fn_80160B24(*q);
        fn_80160B24(*r);
        q += 2;
        r += 2;
    }
    fn_80160B24(0x10064);
    if (*(void **)(p + 0x1D4) != 0) {
        if (**(void ***)(p + 0x1D4) != 0) {
            fn_8_4E5C(**(void ***)(p + 0x1D4));
            **(void ***)(p + 0x1D4) = 0;
        }
    }
    fn_8017B3E8(0xFA);
    fn_80160030(*(u32 *)(p + 0x40));
    {
        u8 *pp = p;
        for (i = 0; i < 10; i++) {
            fn_80160030(*(u32 *)(pp + 0x1E0));
            pp += 0x14;
        }
    }
    fn_800A7204();
    fn_800A8D5C(1);
    fn_800A6ECC(1);
    fn_800A16B4(1);
    lbl_802995E0[0] = 1;
}
