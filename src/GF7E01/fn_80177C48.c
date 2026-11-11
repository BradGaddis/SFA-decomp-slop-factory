#include "types.h"

__declspec(section ".data") extern u8 lbl_802FBAE0[];
extern s32 lbl_8038AE18;
extern f32 lbl_8038AE1C;
extern f32 lbl_8038AE20;
extern f32 lbl_8038AE24;

extern void fn_801595B8(void *p, u32 a, u32 b, f32 x, f32 y, f32 z);
extern void fn_801595C8(void *p, f32 x, f32 y, f32 z);
extern void fn_801595E4(void *p, s32 *q);
typedef struct { s32 v; } One;
extern void fn_801594E8(void *p, u32 a, f32 x, f32 y);
extern void fn_80159358(void *p, u32 a, f32 x);
extern void fn_801595F0(void *p, u32 a);

u32 fn_80177C48(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp10[72];
    One spC;
    One sp8;
    u32 i;
    u8 *p;

    spC.v = lbl_8038AE18;
    fn_801595B8(&sp10, arg1, arg2, lbl_8038AE1C, lbl_8038AE1C, lbl_8038AE1C);
    fn_801595C8(&sp10, lbl_8038AE20, lbl_8038AE20, lbl_8038AE20);
    sp8 = spC;
    fn_801595E4(&sp10, &sp8.v);
    fn_801594E8(&sp10, 0, lbl_8038AE24, lbl_8038AE24);
    fn_80159358(&sp10, 0, lbl_8038AE24);
    for (i = 0; i < 8; i++) {
        fn_801595F0(&sp10, 1 << i);
    }
    for (i = 0, p = lbl_802FBAE0; i < 8; i++, p += 0xC0) {
        *(s32 *)(p + 0xBC) = (u32)(i == 0);
        *(s32 *)(p + 0x70) = 1;
        *(s32 *)(p + 0xC0) = i;
        *(s32 *)(p + 0x7C) = 0x40;
    }
    return 1;
}
