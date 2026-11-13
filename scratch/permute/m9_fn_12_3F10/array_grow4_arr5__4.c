#include "types.h"

typedef struct {
    s16 id;
    u16 pad;
    f32 x, y, z;
} Ent2;

extern u8 lbl_802B2900[];
extern Ent2 lbl_12_data_220[2];
extern Ent2 lbl_12_data_240[4];
extern void *fn_8003D1D4(void *, u32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void *memcpy(void *, const void *, u32);
extern s32 fn_80067D2C(s32, void *, s32, void *, u32);
extern void fn_80067A14(s32);
extern u32 fn_12_58E4(void *, s16, f32 *, s32, s32);
extern void fn_12_4114(void);
extern void fn_12_55B0(void);
extern void fn_12_5544(void);
extern void fn_12_53A4(void);

u32 fn_12_3F10(u8 *arg0) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, (u32) arg0, -1, 0x380);
    u8 *e;
    f32 d[3];
    s32 i;

    if (p != 0) {
        e = (u8 *) p;
        fn_8002010C((void *) p, 1, 0);
        *(u32 *) (p + 0x20) = (u32) fn_12_4114;
        *(u32 *) (p + 0x24) = (u32) fn_12_55B0;
        *(u32 *) (p + 0x28) = (u32) fn_12_5544;
        *(u32 *) (p + 0x2C) = (u32) fn_12_53A4;
        *(u8 *) (p + 0xB0) |= 0x80;
        *(u8 *) (p + 0xAC) = 2;
        *(u32 *) (p + 0x34) = -1;
        *(u8 *) (p + 0x378) = 2;
        for (i = 0; i < *(s8 *) (p + 0x378); i++) {
            memcpy(e, (void *) p, 0xC0);
            *(s32 *) (e + 0xA8) = lbl_12_data_220[i].id;
            *(f32 *) (e + 0x80) = lbl_12_data_220[i].x;
            *(f32 *) (e + 0x84) = lbl_12_data_220[i].y;
            *(f32 *) (e + 0x88) = lbl_12_data_220[i].z;
            e += 0xC0;
        }
        *(u32 *) (p + 0x34) = fn_80067D2C(0x226, (void *) p, 0, (void *) (p + 0x40), 0x1801);
        if (*(s32 *) (p + 0x34) >= 0) {
            fn_80067A14(*(s32 *) (p + 0x34));
        }
        *(u32 *) (p + 0x368) = (u32) arg0;
        *(u32 *) (p + 0x36C) = *(u32 *) arg0;
        e = (u8 *) p;
        for (i = 0; i < 4; i++) {
            d[0] = lbl_12_data_240[i].x - lbl_12_data_220[i].x;
            d[1] = lbl_12_data_240[i].y - lbl_12_data_220[i].y;
            d[6] = lbl_12_data_240[i].z - lbl_12_data_220[i].z;
            *(u32 *) (e + 0x328) = fn_12_58E4((void *) p, lbl_12_data_240[i].id, d, 0, 0);
            if (*(u32 *) (e + 0x328) != 0) {
                *(u32 *) (e + 0x32C) = *(u32 *) (*(u32 *) (e + 0x328));
            }
            *(u32 *) (e + 0x330) = fn_12_58E4((void *) p, lbl_12_data_240[i].id, d, 1, 0);
            if (*(u32 *) (e + 0x330) != 0) {
                *(u32 *) (e + 0x334) = *(u32 *) (*(u32 *) (e + 0x330));
            }
            e += 0x10;
        }
    }
    return p;
}
