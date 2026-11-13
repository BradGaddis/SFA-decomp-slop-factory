#include "types.h"

extern void fn_8002010C(void *, s32, s32);
s32 fn_11_3D880(s32, s32);
s16 fn_11_3D8E0(s32);
void fn_11_3C238(void *, s32);
void *fn_8003D1D4(void *, void *, s32, u32);
s16 fn_80067D2C(s32, void *, s32, void *, s32);
void fn_8015E874(void *, void *, void *);
void fn_11_ABDC(void *);
void fn_11_A75C();
void fn_11_B1DC();
void fn_11_B3CC();
void fn_11_B640();
void fn_11_B9FC();

extern u8 lbl_11_data_4D0[];
extern const f32 lbl_11_rodata_918;
extern const f32 lbl_11_rodata_91C;
extern const f32 lbl_11_rodata_920;
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];

#define W(p, off, type) (*(type *) ((u8 *) (p) + (off)))

void fn_11_A4F8(u8 *arg0, u8 *arg1) {
    u8 *p;
    u8 *q;
    u8 *s;
    u32 i;

    fn_8002010C(arg0, 4, -1);
    W(arg0, 0xAC, s8) = 2;
    W(arg0, 0xA8, s32) = fn_11_3D880(W(arg0, 0x100, s32), 0);
    W(arg0, 0xF4, s16) = fn_11_3D8E0(W(arg0, 0x100, s32));
    W(arg0, 0x20, u32) = (u32) &fn_11_A75C;
    W(arg0, 0x2C, u32) = (u32) &fn_11_B1DC;
    W(arg0, 0x130, f32) = lbl_11_rodata_918;
    W(arg0, 0xC4, s32) = 0;
    W(arg0, 0x80, f32) = W(arg1, 0, f32);
    W(arg0, 0x84, f32) = W(arg1, 4, f32);
    W(arg0, 0x88, f32) = W(arg1, 8, f32);
    W(arg0, 0xEC, f32) = lbl_11_rodata_91C;
    fn_11_3C238(arg0, W(arg0, 0x100, s32));
    if (W(arg0, 0xDE, s16) < 0x32) {
        W(arg0, 0xE0, s16) = 0x2710;
        W(arg0, 0xDE, s16) = W(arg0, 0xE0, s16);
    }
    W(lbl_802A2D20, 0xCC, s16) = W(arg0, 0xDE, s16);
    W(lbl_802A2D20, 0xCE, s16) = W(arg0, 0xE0, s16);

    i = 0;
    p = lbl_11_data_4D0;
    do {
        q = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x170);
        if (q != NULL) {
            s = W(q, 0x10, u8 *);
            fn_8002010C(q, 4, W(p, 0x24, s32));
            if (W(p, 0x28, s32) >= 0) {
                W(q, 0xDC, s16) = fn_80067D2C(W(p, 0x28, s32), q, 0, q + 0x40, 0x19FF);
            }
            W(q, 0xAC, s8) = 2;
            W(q, 0x160, u32) = (u32) lbl_11_data_4D0;
            W(q, 0xA8, s32) = W(p, 0xC, s32);
            W(q, 0xF4, s16) = W(s, 0xF4, s16);
            W(q, 0x20, u32) = (u32) &fn_11_B640;
            W(q, 0x2C, u32) = (u32) &fn_11_B9FC;
            if (W(p, 0x20, s32) < W(s, 0x12C, s32)) {
                W(s, 0x12C, s32) = W(p, 0x20, s32);
            }
            if (W(p, 0x20, s32) < 0) {
                fn_11_3C238(q, W(s, 0x100, s32));
            } else {
                W(q, 0xE0, s16) = 0x2710;
                W(q, 0xDE, s16) = W(q, 0xE0, s16);
                W(q, 0xC4, s32) = 0;
            }
            W(q, 0xC4, u32) = (u32) &fn_11_B3CC;
            W(q, 0xEC, f32) = lbl_11_rodata_920;
            W(q, 0x100, u32) = i;
            W(q, 0x104, f32) = lbl_11_rodata_918;
            fn_8015E874(q + 0x80, s + 0x80, p);
            W(q, 0x90, s32) = (s32) W(p, 0x10, f32);
            W(q, 0x94, s32) = (s32) W(p, 0x14, f32);
            W(q, 0x98, s32) = (s32) W(p, 0x18, f32);
        }
        i += 1;
        p += 0x30;
    } while (i < 0x1D);
    fn_11_ABDC(arg0);
}
