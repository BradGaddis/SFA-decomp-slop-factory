#include "types.h"


extern "C" {
u32 fn_800EA94C(u32, f32);                          /* extern */
u32 fn_800EA6A0(u32, s32, f32);                     /* extern */
extern u32 lbl_80385B14;
extern const f32 lbl_803897A0;
extern const f32 lbl_803897B8;
extern const f32 lbl_803897D8;

typedef struct Unk895B10 {
    u8 pad_00[0x40];
    f32 f40;                 /* 0x40 */
    f32 f44;                 /* 0x44 */
    f32 f48;                 /* 0x48 */
} Unk895B10;

typedef struct Vec3 {
    f32 x;                   /* 0x0 */
    f32 y;                   /* 0x4 */
    f32 z;                   /* 0x8 */
} Vec3;

typedef struct UnkEA3F4 {
    u8 pad_00[0x14];
    u8 f14;                  /* 0x14 */
    u8 pad_15;
    s8 f16;                  /* 0x16 */
    u8 pad_17[0x360 - 0x17];
    s32 f360;                /* 0x360 */
} UnkEA3F4;

extern Unk895B10 *lbl_80385B10;
__declspec(section ".data") extern Vec3 lbl_802D2AA8[];

u32 fn_800EA3F4(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    UnkEA3F4 *base = (UnkEA3F4 *) arg0;
    UnkEA3F4 *cur;
    f32 f31;
    s32 i;

    cur = base;
    if (lbl_80385B10 != NULL && lbl_80385B14 < 4) {
        Vec3 *v = &lbl_802D2AA8[lbl_80385B14];

        f31 = lbl_803897A0;
        v->x = lbl_80385B10->f40;
        v->y = lbl_80385B10->f44;
        v->z = lbl_80385B10->f48;
        for (i = 0; i < 0xA; i++) {
            cur = (UnkEA3F4 *) ((u8 *) base + (((base->f360 + i) % 10) * 0x50));
            cur = (UnkEA3F4 *) ((u8 *) cur + 0x40);
            if (cur->f14 & (1 << lbl_80385B14)) {
                switch (cur->f16) {
                case 0:
                    cur = (UnkEA3F4 *) fn_800EA94C((u32) cur, f31);
                    break;
                case 1:
                    cur = (UnkEA3F4 *) fn_800EA6A0((u32) cur, 0, f31);
                    break;
                case 2:
                case 3:
                    cur = (UnkEA3F4 *) fn_800EA6A0((u32) cur, 1, f31);
                    break;
                }
                f31 -= lbl_803897D8;
                if (f31 <= lbl_803897B8) {
                    break;
                }
            }
        }
    }
    return (u32) cur;
}
}
