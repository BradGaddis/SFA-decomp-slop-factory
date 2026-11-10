#include "types.h"

typedef struct Sub {
    u8  pad00[0x90];
    s32 unk90;
    s32 unk94;
    u8  pad98[0xC0 - 0x98];
} Sub;

typedef struct Self {
    u8   pad00[0x10];
    void *unk10;
    u8   pad14[0xC0 - 0x14];
    Sub *unkC0;
    u8   padC4[0xD0 - 0xC4];
    void *unkD0;
    u32  unkD4;
    u8   padD8[8];
} Self;

extern void fn_8001DA20(s32, void *);
extern void fn_8003CFD0(void *, Self *);

__declspec(section ".data") extern u8 lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A760;
extern const f32 lbl_8038A7A4;

void fn_8011F488(Self *self) {
    u8 sp_frame[0x10] __attribute__((aligned(16)));
    Sub *p;
    s32 i;
    s32 off;
    s32 v;
    void *h;

    p = self->unkC0;
    fn_8001DA20(0, sp_frame);
    for (i = 1; i < 3; i++) {
        switch (i) {
        case 1:
            off = i + 0xD8;
            if (*(s8 *) ((u8 *) self + off) != 0) {
                v = p[i].unk94;
                if (v < 0x2000) {
                    p[i].unk94 = (s32) (lbl_8038A7A4 * lbl_80385B08 + (f32) v);
                } else {
                    p[i].unk94 = 0x2000;
                    *(s8 *) ((u8 *) self + off) = 0;
                }
            } else {
                p[i].unk94 = (s32)((u32) p[i].unk94 * 0xFFFFFFFFu);
                v = p[i].unk94;
                if (v < 0x2000) {
                    p[i].unk94 = (s32) (lbl_8038A7A4 * lbl_80385B08 + (f32) v);
                } else {
                    p[i].unk94 = 0x2000;
                    *(s8 *) ((u8 *) self + off) = 1;
                }
                p[i].unk94 = (s32)((u32) p[i].unk94 * 0xFFFFFFFFu);
            }
            break;
        case 2:
            off = i + 0xD8;
            if (*(s8 *) ((u8 *) self + off) != 0) {
                v = p[i].unk90;
                if (v < 0x38E3) {
                    p[i].unk90 = (s32) (lbl_8038A760 * lbl_80385B08 + (f32) v);
                } else {
                    p[i].unk90 = 0x38E3;
                    *(s8 *) ((u8 *) self + off) = 0;
                }
            } else {
                p[i].unk90 = (s32)((u32) p[i].unk90 * 0xFFFFFFFFu);
                v = p[i].unk90;
                if (v < 0x2000) {
                    p[i].unk90 = (s32) (lbl_8038A760 * lbl_80385B08 + (f32) v);
                } else {
                    p[i].unk90 = 0x2000;
                    *(s8 *) ((u8 *) self + off) = 1;
                }
                p[i].unk90 = (s32)((u32) p[i].unk90 * 0xFFFFFFFFu);
            }
            break;
        }
    }
    h = self->unk10;
    if (h != 0) {
        if ((h != self->unkD0) || (*(u32 *) h != self->unkD4)) {
            fn_8003CFD0(&lbl_802B2900, self);
        }
    } else {
        fn_8003CFD0(&lbl_802B2900, self);
    }
}
