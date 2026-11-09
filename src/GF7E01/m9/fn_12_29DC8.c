#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_D58[];
extern u8 lbl_12_rodata_F0C[];
extern u8 lbl_12_data_F08[];
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_80011CCC(void *, void *);
extern s32 fn_80067D2C(s32, void *, void *, s32, s32);
extern void fn_12_23C64(void);
extern void fn_12_23C38(void);
extern void fn_12_23B98(void);
extern void fn_12_23B88(void);
extern void fn_12_1FF04(void);

u8 *fn_12_29DC8(u32 arg0, u8 *arg1, u8 *arg2, u32 arg3) {
    u8 *p = (u8 *) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (p != 0) {
        s32 i;

        *(u16 *) (p + 0xE) = 0x1E0;
        fn_8002010C((void *) p, 4, 0xC4);
        *(u16 *) (p + 0xDE) = 0x7D0;
        *(u16 *) (p + 0x1C2) = *(s16 *) (p + 0xDE);
        *(f32 *) (p + 0x1CC) = lbl_12_rodata_D58[0];
        *(u16 *) (p + 0xE4) = 0;
        *(u32 *) (p + 0x1C) = (u32) lbl_12_rodata_F0C;
        *(u16 *) (p + 0xC8) = 0xC820;
        *(u32 *) (p + 0x20) = (u32) fn_12_23C64;
        *(u32 *) (p + 0x24) = (u32) fn_12_23C38;
        *(u16 *) (p + 6) |= 1;
        *(u32 *) (p + 0x2C) = (u32) fn_12_23B98;
        *(u32 *) (p + 0x28) = (u32) fn_12_23B88;
        *(u32 *) (p + 0xC4) = (u32) fn_12_1FF04;
        *(u32 *) (p + 0x1D8) = arg3;
        *(u32 *) (p + 0x1D0) = 0;
        *(u32 *) (p + 0x1D4) = 0;
        *(u16 *) (p + 0x1C0) = 0;
        *(u16 *) (p + 0x1C4) = 0;
        *(u16 *) (p + 0x1C8) = 0;
        *(f32 *) (p + 0x100) = ((f32 *) arg1)[0];
        *(f32 *) (p + 0x104) = ((f32 *) arg1)[1];
        *(f32 *) (p + 0x108) = ((f32 *) arg1)[2];
        *(u16 *) (p + 0x10C) = ((s16 *) arg2)[0];
        *(u16 *) (p + 0x10E) = ((s16 *) arg2)[1];
        *(u16 *) (p + 0x110) = ((s16 *) arg2)[2];
        fn_800139B8((void *) (p + 0x114), (void *) (p + 0x10C), 0,
                    (void *) (p + 0x100));
        *(f32 *) (p + 0x80) = *(f32 *) (p + 0x100);
        *(f32 *) (p + 0x84) = *(f32 *) (p + 0x104);
        *(f32 *) (p + 0x88) = *(f32 *) (p + 0x108);
        *(u32 *) (p + 0x90) = *(s16 *) (p + 0x10C);
        *(u32 *) (p + 0x94) = *(s16 *) (p + 0x10E);
        *(u32 *) (p + 0x98) = *(s16 *) (p + 0x110);
        fn_80011CCC((void *) (p + 0x40), (void *) (p + 0x114));
        for (i = 0; i < 2; i++) {
            *(u16 *) (p + 0x144 + i * 6) = 0;
            *(u16 *) (p + 0x146 + i * 6) = 0;
            *(u16 *) (p + 0x148 + i * 6) = 0;
            *(u16 *) (p + 0x150 + i * 6) = 0;
            *(u16 *) (p + 0x152 + i * 6) = 0;
            *(u16 *) (p + 0x154 + i * 6) = 0;
            if (*(s16 *) (lbl_12_data_F08 + i * 2) >= 0) {
                *(u16 *) (p + 0x1BC + i * 2) =
                    fn_80067D2C(*(s16 *) (lbl_12_data_F08 + i * 2),
                                *(void **) (p + 0x10),
                                (void *) (p + 0x15C + i * 0x30), 0, 0x1001);
            } else {
                *(s16 *) (p + 0x1BC + i * 2) = -1;
            }
        }
    }
    return p;
}
