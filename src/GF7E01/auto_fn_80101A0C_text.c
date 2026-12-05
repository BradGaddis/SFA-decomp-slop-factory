#include "types.h"

extern u8 lbl_8025B960[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802D94D0[];
extern void *lbl_8038631C;
extern s32 lbl_80385B14;
extern const f32 lbl_80389D50;
extern const f32 lbl_80389E1C;
extern const f32 lbl_80389E20;
extern void fn_800FE4A0(s32 idx, u16 arg);

typedef struct { u8 pad[0x8c]; s8 v[1]; } T8C;
typedef struct { u8 pad[0xc8]; u8 v[1]; } TC8;
typedef struct { u8 pad[0xfe0]; u8 v[1]; } TFE0;

void fn_80101A0C(u32 arg0, s32 arg1) {
    u8 *e;
    s32 ev;
    f32 a0;
    u8 *b;
    u8 *p;
    u8 *t;
    u8 *q;
    u8 i;
    s8 k;
    u32 m;
    s32 m2;

    b = lbl_8025B960;
    i = *(u8 *) (lbl_802A2B60 + 0x13c);
    k = ((T8C *) b)->v[i];
    p = ((TC8 *) b)->v + k * 0x54;
    ev = lbl_80385B14;
    e = lbl_802D94D0 + ev * 0x38;
    lbl_8038631C = p;
    if (*(u8 *) (lbl_802A2B60 + 0x13d) == 1) {
        m = *(u8 *) (lbl_802A2B60 + 0x14d);
        if (m != 0) {
            switch (arg0) {
            case 0:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q;
                break;
            case 1:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x54;
                break;
            case 2:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0xa8;
                break;
            case 10:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0xfc;
                break;
            case 4:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x150;
                break;
            case 5:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x1a4;
                break;
            case 6:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x1f8;
                break;
            case 3:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x24c;
                break;
            case 9:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x2a0;
                break;
            case 12:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x2f4;
                break;
            case 13:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x348;
                break;
            case 15:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x39c;
                break;
            case 16:
                q = ((TFE0 *) b)->v;
                lbl_8038631C = q + 0x3f0;
                break;
            case 7:
            case 8:
            case 11:
            case 14:
            default:
                lbl_8038631C = p;
                break;
            }
        } else {
            lbl_8038631C = p;
        }
    } else {
        m2 = arg1;
        switch (arg0) {
        case 1:
            if (m2 == 0) {
                if (*(f32 *) (e + 4) > lbl_80389E1C) {
                    lbl_8038631C = b + 0xd40 + 0x54;
                } else {
                    lbl_8038631C = b + 0xd40;
                }
            } else {
                lbl_8038631C = b + 0xd40;
            }
            break;
        case 6:
            if (m2 == 1) {
                if (i == 0x1b) {
                    lbl_8038631C = b + 0xe90 + 0xa8;
                } else {
                    lbl_8038631C = b + 0xe90 + 0xfc;
                }
            } else if ((a0 = *(f32 *) (e + 0)) > lbl_80389D50 &&
                       *(f32 *) (e + 8) < lbl_80389D50) {
                lbl_8038631C = b + 0xe90;
            } else if (a0 < lbl_80389D50 &&
                       *(f32 *) (e + 8) > lbl_80389D50) {
                lbl_8038631C = b + 0xe90 + 0x54;
            } else if (i == 0x1b) {
                lbl_8038631C = b + 0xe90 + 0xa8;
            } else {
                lbl_8038631C = b + 0xe90 + 0xfc;
            }
            break;
        case 10:
            if (m2 == 1) {
                lbl_8038631C = b + 0xde8 + 0x54;
            } else if (*(f32 *) (e + 0) > lbl_80389E20) {
                lbl_8038631C = b + 0xde8;
            } else {
                lbl_8038631C = b + 0xde8 + 0x54;
            }
            break;
        default:
            lbl_8038631C = p;
            break;
        }
    }
    fn_800FE4A0(ev, *(u16 *) (e + 0x18));
}
