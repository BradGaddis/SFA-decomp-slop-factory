#include "types.h"

typedef struct {
    u8 pad00[4];
    s32 unk04;
    s32 unk08;
    u8 pad0C[0xC];
    f32 unk18;
    f32 unk1C;
    u8 pad20[4];
    u8 unk24;
    u8 pad25;
    s8 unk26;
} DlState;

typedef struct {
    u8 pad00[0x20];
    f32 unk20;
    f32 unk24;
} DlConfig;

extern DlConfig lbl_802D1C40;
extern DlState lbl_802D1CA0;

extern s32 fn_801EFB1C(f32);
extern void fn_800A70F4(f32, f32);
extern s32 fn_800A7084(s16 *);
extern void fn_800A8774(s32 *, s32);

void fn_800A8278(u32 arg0, s32 *arg1, s32 arg2) {
    s32 cmd;
    s32 v;
    u32 acc;
    s32 *p;
    s16 half;
    s32 prev;
    u32 n;
    s32 i;

    prev = lbl_802D1CA0.unk04;
    for (i = 0; i < arg2; i++) {
        if (arg1 == NULL) {
            acc = 0;
        } else {
            p = arg1;
            acc = 0;
            lbl_802D1C40.unk20 = lbl_802D1CA0.unk18;
            lbl_802D1C40.unk24 = lbl_802D1CA0.unk1C;
            while ((cmd = *p) != 0) {
                if (cmd == -1) {
                    break;
                } else {
                half = (s16) cmd;
                n = (*p >> 16) & 0x1FFF;
                switch (cmd & 0xE0000000) {
                case 0:
                case 0x20000000:
                    acc = fn_801EFB1C((f32) acc + ((f32) n * lbl_802D1C40.unk20 + (f32) lbl_802D1CA0.unk26));
                    break;
                case 0xC0000000:
                    fn_800A70F4(lbl_802D1CA0.unk18, lbl_802D1CA0.unk1C);
                    acc = acc + fn_800A7084(&half) + lbl_802D1CA0.unk26;
                    break;
                case 0x60000000:
                    acc = fn_801EFB1C((f32) acc + ((f32) n * lbl_802D1C40.unk20 + (f32) lbl_802D1CA0.unk26));
                    break;
                case 0x80000000:
                    acc = fn_801EFB1C((f32) acc + ((f32) n * lbl_802D1C40.unk20 + (f32) lbl_802D1CA0.unk26));
                    break;
                }
                p++;
                }
            }
        }
        if (acc != 0) {
            DlState *st = &lbl_802D1CA0;
            s32 old8;
            old8 = lbl_802D1CA0.unk08;
            v = prev + ((arg0 - acc) >> 1);
            if (v >= 0) {
                st->unk04 = (u16) v;
            }
            if (old8 >= 0) {
                st->unk08 = (u16) old8;
            }
            fn_800A8774(arg1, 1);
        }
        while ((cmd = *arg1) != -1) {
            if (cmd == 0) {
                return;
            }
            arg1++;
        }
        lbl_802D1CA0.unk08 = lbl_802D1CA0.unk08 + lbl_802D1CA0.unk24;
        arg1++;
    }
}
