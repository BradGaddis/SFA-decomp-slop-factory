#include "types.h"

typedef f32 A16[4] __attribute__((aligned(16)));

typedef struct {
    u32 unk0;
    s16 id;
    s16 pad;
    f32 rot[3];
    f32 pos[3];
    u32 tail[4];
} Res;

typedef struct {
    u32 v;
    u16 h;
} Pair;

extern const f32 lbl_11_rodata_9B0[];
extern const f32 lbl_11_rodata_9B4[];
extern const f32 lbl_11_rodata_9B8[];
extern const f32 lbl_11_rodata_9BC[];
extern const f32 lbl_11_rodata_9C0[];
extern const f32 lbl_11_rodata_9C4[];
extern const f32 lbl_11_rodata_9C8[];
extern const f32 lbl_11_rodata_9CC[];
extern const f32 lbl_11_rodata_9D0[];
extern u8 lbl_11_rodata_9A8[];
extern const f32 lbl_80385B08[];

extern f32 fn_80065284(void *, Res *, f32, s32, s32);
extern void fn_11_415E8(u8 *, u8 *, void *);
extern f32 fn_8015F068(u32);
extern void fn_801269FC(u32, void *);
extern void fn_8015E8A8(void *, void *, void *);
extern f32 fn_8015ECE4(void *);
extern void fn_11_C7F8(s32, u8 *);
extern void fn_800D335C(void *, void *, void *, s32, void *, void *, s32, f32, s32);
extern void fn_800D1834(void *, void *, s32);
extern void fn_800D32DC(void *__restrict, u32, f32, f32);
extern void fn_800D255C(void *, const f32 *, f32, f32, f32);
extern void fn_11_3B2EC(u8 *, void *, u8 *, u8 *);

void fn_11_CAD4(u8 * __restrict p) {
    u8 *self = p;
    Res r;
    f32 v70[3];
    A16 v60;
    A16 v50;
    A16 v40;
    u32 b38[2];
    u32 b30[2];
    u32 b28[2];
    Pair b20;
    u32 b18[2];
    u32 b14;
    u32 b10;
    u32 *h;
    u8 ok;
    s32 n;
    u32 d;

    switch (*(s32 *) (self + 0x34)) {
    case 0:
        v70[0] = *(f32 *) (self + 0x80);
        v70[1] = *(f32 *) (self + 0x84);
        v70[2] = *(f32 *) (self + 0x88);
        fn_80065284(v70, &r, lbl_11_rodata_9B4[0], 0, 0x20);
        *(u32 *) (self + 0x94) = 0;
        if (r.id != -1) {
            v60[0] = r.rot[0];
            v60[1] = r.rot[1];
            v60[2] = r.rot[2];
            fn_11_415E8(self + 0x90, self + 0x90, v60);
            *(f32 *) (self + 0x80) = r.pos[0];
            *(f32 *) (self + 0x84) = r.pos[1];
            *(f32 *) (self + 0x88) = r.pos[2];
        }
        *(s32 *) (self + 0x34) += 1;
        break;
    case 1:
        n = (s32) (lbl_11_rodata_9B8[0] * (lbl_11_rodata_9BC[0] * *(f32 *) (self + 0x114)));
        *(f32 *) (self + 0x104) = lbl_11_rodata_9C0[0] * fn_8015F068(n);
        *(s32 *) (self + 0x10C) = n;
        *(f32 *) (self + 0x108) = *(f32 *) (self + 0x104);
        d = 0x10000 - n;
        d = (u16) d;
        if ((s32) d >= 0x8000) {
            d += 0xFFFF0000;
        }
        *(s32 *) (self + 0x110) = d;
        *(f32 *) (self + 0x114) += lbl_80385B08[0];
        break;
    }

    fn_801269FC(0, v50);
    fn_8015E8A8(v40, self + 0x80, v50);
    if (fn_8015ECE4(v40) < lbl_11_rodata_9C4[0]) {
        h = *(u32 **) (self + 0x130);
        ok = 0;
        if ((h != NULL) && (*h == *(u32 *) (self + 0x134))) {
            ok = 1;
        }
        if (ok == 0) {
            *(u32 *) &b20 = *(u32 *) lbl_11_rodata_9A8;
            b20.h = *(u16 *) (lbl_11_rodata_9A8 + 4);
            *(f32 *) (self + 0x120) = *(f32 *) (self + 0x80);
            *(f32 *) (self + 0x124) = *(f32 *) (self + 0x84);
            *(f32 *) (self + 0x128) = *(f32 *) (self + 0x88);
            *(f32 *) (self + 0x124) += lbl_11_rodata_9C8[0];
            fn_11_C7F8(*(s32 *) (self + 0x12C), (u8 *) &b10);
            b14 = b10;
            fn_800D335C(&b28, self + 0x130, self, 0xD4, self + 0x120, &b20, 2, lbl_11_rodata_9CC[0], 1);
            b30[0] = *(u32 *) (self + 0x130);
            b30[1] = *(u32 *) (self + 0x134);
            fn_800D1834(&b30, &b14, 2);
            b38[0] = *(u32 *) (self + 0x130);
            b38[1] = *(u32 *) (self + 0x134);
            fn_800D255C(&b38, lbl_11_rodata_9B0, lbl_11_rodata_9D0[0], lbl_11_rodata_9B0[0], lbl_11_rodata_9D0[0]);
        }
    } else {
        h = *(u32 **) (self + 0x130);
        ok = 0;
        if ((h != NULL) && (*h == *(u32 *) (self + 0x134))) {
            ok = 1;
        }
        if (ok != 0) {
            b18[0] = *(u32 *) (self + 0x130);
            b18[1] = *(u32 *) (self + 0x134);
            fn_800D32DC(&b18, 0, lbl_11_rodata_9D0[0], lbl_11_rodata_9D0[0]);
            *(u32 *) (self + 0x130) = 0;
            *(s32 *) (self + 0x134) = (*(u32 **) (self + 0x130) != 0) ? **(s32 **) (self + 0x130) : -1;
        }
    }

    fn_11_3B2EC(self, *(void **) (self + 0x100), self + 0x138, self + 0x140);
}
