#include "types.h"

extern u8 lbl_80386450[];
extern u8 lbl_802A2B60[];

extern void *fn_11_34440(u8, s16);
extern void fn_11_35784(s16, u8, s32, s32, s32);
extern void fn_11_391B4(void *, void *, s16);
extern void fn_11_34CD4(void *, f32 *);
extern s32 fn_11_34BCC(s32);
extern s32 fn_80015AB8(s32);
extern void fn_11_38F14(void *, void *, f32 *);
extern void fn_11_3E684(f32 *, s32, s32, s32);
extern s32 fn_11_3D610(void *);
extern void fn_8010A594(f32 *);
extern void fn_11_3BB18(void);

typedef struct {
    s16 type;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 pad[0x17];
} Sub;

void fn_11_3B74C(void *arg0, u8 *arg1) {
    f32 v[7] __attribute__((aligned(16)));
    Sub *p;
    u8 *g;
    s32 n;
    s32 cnt;
    s32 i;
    s32 kind;

    if (*(u8 **) lbl_80386450 == NULL) {
        return;
    }
    if ((p = (Sub *) arg1) == NULL) {
        return;
    }
    if (((u8 *) p)[1] & 1) {
        fn_11_3BB18();
        return;
    }
    g = (u8 *) fn_11_34440(((u8 *) p)[0xE], *(s16 *) ((u8 *) p + 0xA));
    if (*(s8 *) ((u8 *) p + 0x17) == 0) {
        if (arg1 == NULL) {
            n = 0;
        } else {
            if (*(u8 *) ((u8 *) fn_11_34440(arg1[0xE], *(s16 *) (arg1 + 0xA)) + 4) & 4) {
                n = 1;
            } else {
                n = 0;
            }
        }
        if (n != 0 || (*(u8 *) (g + 6) & 1)) {
            fn_11_35784(*(s16 *) ((u8 *) p + 0xA), ((u8 *) p)[0xE], 1, 1, 0);
        } else {
            fn_11_391B4(*(void **) (*(u8 **) lbl_80386450 + 0x10C), arg1, *(s16 *) (arg1 + 0xC));
        }
    } else {
        fn_11_35784(*(s16 *) ((u8 *) p + 0xA), ((u8 *) p)[0xE], 2, 1, 0);
    }
    if (arg0 != NULL) {
        v[0] = *(f32 *) ((u8 *) arg0 + 0x80);
        v[1] = *(f32 *) ((u8 *) arg0 + 0x84);
        v[2] = *(f32 *) ((u8 *) arg0 + 0x88);
        n = 1;
    } else {
        g = *(u8 **) lbl_80386450;
        v[0] = *(f32 *) (g + 0x110);
        v[1] = *(f32 *) (g + 0x114);
        v[2] = *(f32 *) (g + 0x118);
        n = 1;
    }
    if (n != 1) {
        return;
    }
    fn_11_34CD4(p, v);
    if (*(u8 **) lbl_80386450 == NULL) {
        cnt = 0;
    } else if (p == NULL) {
        cnt = 0;
    } else {
        p = (Sub *) ((u8 *) arg1 + 0x20);
        if (*(s16 *) (arg1 + 0x2) == 0) {
            cnt = 0;
        } else {
            cnt = 0;
            i = cnt;
            for (; i < *(s16 *) (arg1 + 0x2); i++) {
                if (p->type == 0x44) {
                    cnt++;
                    if (fn_11_34BCC((s8) p->unk8) >= 0 &&
                        ((s8) p->unk6 == 0 || fn_80015AB8(0) % 100 < (s8) p->unk6)) {
                        fn_11_38F14(arg1, p, v);
                    }
                }
                p++;
            }
        }
    }
    if (cnt == 0 && *(u8 **) lbl_80386450 != NULL &&
        lbl_802A2B60[0x13D] == 0 && lbl_802A2B60[0x13F] == 0 && lbl_802A2B60[0x13E] == 5) {
        s32 x = *(s32 *) (*(u8 **) lbl_80386450 + 0x490);

        if (x % 30 == 0) {
            fn_11_3E684(v, 0x1B, 0, -1);
        } else if (x % 15 == 0) {
            fn_11_3E684(v, (fn_80015AB8(0) % 100 < 0x50) ? 0x14 : 0x15, 0, -1);
        } else if (x % 5 == 0) {
            fn_11_3E684(v, 0x12, 0, -1);
        }
    }
    kind = *(s16 *) ((u8 *) arg1 + 0x8);
    switch (kind) {
    case 0x33:
    case 0x70:
    case 0x71:
    case 0x72:
        break;
    default:
        /* add `extern f32 fn_11_3D610(s32);` at file scope if retail shows a bare `bl` with no conversion */
        n = fn_11_3D610(arg1);
        if (n == 1 || n == 3) {
            fn_8010A594(v);
        }
        break;
    }
}
