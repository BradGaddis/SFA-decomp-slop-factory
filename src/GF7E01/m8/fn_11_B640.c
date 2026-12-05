#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

extern f32 lbl_11_rodata_918;
extern f32 lbl_11_rodata_924[];
extern f32 lbl_11_rodata_92C;
extern f32 lbl_11_rodata_950;
extern f32 lbl_11_rodata_954;
extern f32 lbl_80385B08;
extern u8 lbl_802B2900[];

extern void fn_8001FDE0(u8 *);
extern void fn_11_3C04C(u8 *, s32, u8 *, f32);
extern void fn_11_3C2E4(s16);
extern void fn_8015D1C4(void);
extern void fn_8015D484(s32);
extern void fn_8015D2A4(s32);
extern void fn_8015EAE8(Vec3 *, void *);
extern void fn_8015E874(Vec3 *, Vec3 *, Vec3 *);
extern void fn_8015E8A8(Vec3 *, Vec3 *, Vec3 *);
extern void fn_8015E904(Vec3 *, Vec3 *);
extern void fn_8015E8DC(Vec3 *, Vec3 *, f32);
extern u8 fn_80015AB8(s32);
extern u32 fn_801F6038(u32);
extern void fn_80067A14(s16);
extern void fn_8010A594(Vec3 *);
extern void fn_8003CFD0(u8 *, u8 *);

void fn_11_B640(u8 *self)
{
    Vec3 sp __attribute__((aligned(16)));
    u8 *p;
    u8 *a;
    f32 r;
    s16 v;

    p = *(u8 **)(self + 0x160) + *(u32 *)(self + 0x100) * 0x30;
    a = *(u8 **)(self + 0x10);
    fn_8001FDE0(self);
    if (*(s32 *)(p + 0x20) == *(s32 *)(a + 0x12c) &&
        *(s32 *)(p + 0x24) >= 0) {
        v = *(s16 *)(a + 0xe0);
        if (v != 0) {
            r = (f32)*(s16 *)(a + 0xde) / (f32)v;
        } else {
            r = lbl_11_rodata_918;
        }
        fn_11_3C04C(a, *(s32 *)(a + 0x100), self, r);
        *(u16 *)(self + 0xc8) = *(u16 *)(self + 0xc8) | 0xc000;
    }
    switch (*(s32 *)(self + 0x34)) {
    case 0:
        *(s32 *)(self + 0x90) =
            (s32)((f32)*(s32 *)(a + 0x90) + *(f32 *)(p + 0x10));
        *(s32 *)(self + 0x94) =
            (s32)((f32)*(s32 *)(a + 0x94) + *(f32 *)(p + 0x14));
        *(s32 *)(self + 0x98) =
            (s32)((f32)*(s32 *)(a + 0x98) + *(f32 *)(p + 0x18));
        fn_8015D1C4();
        fn_8015D484(*(s32 *)(a + 0x94));
        fn_8015D2A4(*(s32 *)(a + 0x90));
        fn_8015EAE8(&sp, p);
        fn_8015E874((Vec3 *)(self + 0x80), (Vec3 *)(a + 0x80), &sp);
        if (*(u16 *)(self + 0xe2) != 0) {
            if (*(s32 *)(p + 0x20) == *(s32 *)(a + 0x12c)) {
                *(u16 *)(self + 0xe2) = 0;
                *(u32 *)(a + 0x124) = fn_801F6038(*(u32 *)(p + 0x20));
            } else {
                fn_11_3C2E4(*(s16 *)(self + 0xf4));
                *(u16 *)(self + 0xe2) = 0;
                *(u16 *)(self + 0xde) = *(u16 *)(self + 0xe0);
            }
        }
        if (*(s32 *)(a + 0x128) == fn_801F6038(*(u32 *)(p + 0x20))) {
            *(f32 *)(self + 0xe8) = lbl_11_rodata_918;
        }
        r = lbl_11_rodata_950 * ((f32)*(s16 *)(a + 0xde) /
                                 (f32)*(s16 *)(a + 0xe0));
        if (r <= *(f32 *)(p + 0x1c)) {
            fn_80067A14(*(s16 *)(self + 0xdc));
            if (*(s32 *)(p + 0x20) == *(s32 *)(a + 0x12c)) {
                *(s32 *)(a + 0x12c) = *(s32 *)(p + 0x20) + 1;
                if (*(s16 *)(a + 0xde) <= 0) {
                    fn_8010A594((Vec3 *)(self + 0x80));
                }
            }
            *(s16 *)(self + 0xde) = 0;
            fn_8015E8A8(&sp, (Vec3 *)(self + 0x80), (Vec3 *)(a + 0x80));
            fn_8015E904(&sp, &sp);
            fn_8015E8DC((Vec3 *)(self + 0x120), &sp,
                        lbl_11_rodata_924[0] * lbl_80385B08);
            *(s32 *)(self + 0x110) = (u8)fn_80015AB8(0) - 0x80;
            *(s32 *)(self + 0x34) = *(s32 *)(self + 0x34) + 1;
        }
        break;
    case 1:
        *(u16 *)(self + 0xc8) = *(u16 *)(self + 0xc8) & 0x3fff;
        *(s32 *)(self + 0x90) = *(s32 *)(self + 0x90) - *(s32 *)(self + 0x110);
        fn_8015E874((Vec3 *)(self + 0x80), (Vec3 *)(self + 0x80),
                    (Vec3 *)(self + 0x120));
        fn_8015E874((Vec3 *)(self + 0x120), (Vec3 *)(self + 0x120),
                    (Vec3 *)(self + 0x130));
        *(f32 *)(self + 0x104) =
            *(f32 *)(self + 0x104) - lbl_11_rodata_954 * lbl_80385B08;
        if (*(f32 *)(self + 0x104) < lbl_11_rodata_92C) {
            fn_8003CFD0(lbl_802B2900, self);
        }
        break;
    }
}
