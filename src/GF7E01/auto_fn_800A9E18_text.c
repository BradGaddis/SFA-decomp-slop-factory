#include "types.h"

typedef struct Ent {
    s8 f0;
    s8 f1;
    u8 pad[0xA];
} Ent;

extern s32 fn_8003D1D4(s32, s32, s32, s32);
extern void fn_8003CFD0(s32, s32);
extern void fn_8008FD50(s32, s32);
extern s32 fn_800AC854(s32);
extern void fn_800B0F7C(s32);
extern void fn_800B0F00(s32);
extern void fn_800B0EB0(s32);
extern void fn_800AC958(s32);
extern void fn_800C3E30(s32, ...);
extern void fn_800AB4D0();
extern void fn_800AB3F4();
extern void fn_800AA378();
extern void fn_800AA0F4();
extern void fn_800AA8A4();

extern Ent lbl_8024923C[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 *lbl_80386040;
extern s8 lbl_8038604D;
extern u8 *lbl_80386068;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388EAC;

u32 fn_800A9E18(u32 arg0, u32 arg1) {
    u8 *obj;
    u32 i;
    u32 a0;

    a0 = arg0;
    obj = (u8 *) fn_8003D1D4((s32) lbl_802B2900, (s32) a0, -1, 0x400);
    if (obj != 0) {
        *(u32 *) (obj + 0x20) = (u32) fn_800AB4D0;
        *(u32 *) (obj + 0x24) = (u32) fn_800AB3F4;
        *(u32 *) (obj + 0x2C) = (u32) fn_800AA378;
        *(u32 *) (obj + 0x28) = (u32) fn_800AA0F4;
        *(u16 *) (obj + 0x6) = *(u16 *) (obj + 0x6) | 1;
        *(f32 *) (obj + 0x100) = lbl_80388E88;
        *(f32 *) (obj + 0x104) = lbl_80388E88;
        *(f32 *) (obj + 0x108) = lbl_80388EAC;
        *(f32 *) (obj + 0x110) = lbl_80388E88;
        *(f32 *) (obj + 0x114) = lbl_80388E8C;
        *(f32 *) (obj + 0x118) = lbl_80388E88;
        *(s8 *) (obj + 0x8B) = (s8) arg1;
        if ((s8) arg1 < 0) {
            *(s8 *) (obj + 0x75) = 1;
            fn_8008FD50(3, 7);
        } else {
            for (i = 0; i < 0x24; i++) {
                if ((s32) arg1 == (s32) lbl_8024923C[i].f0) {
                    break;
                }
            }
            if (i >= 0x24) {
                fn_8003CFD0((s32) (void *) lbl_802B2900, (s32) obj);
                return 0;
            }
            *(u8 *) (obj + 0x8A) = (u8) i;
            *(s8 *) (obj + 0x7A) = 1;
            *(s8 *) (obj + 0x7B) = 0;
            *(s8 *) (obj + 0x7D) = 0;
            *(s32 *) (obj + 0xF4) = 0x14;
            *(s32 *) (obj + 0xE0) = 0;
            *(s32 *) (obj + 0xEC) = 0;
            *(f32 *) (obj + 0x11C) = lbl_80388E8C;
            *(s32 *) (obj + 0xA0) = 2;
            *(s8 *) (obj + 0x8C) = -1;
            lbl_8038604D = 0;
            lbl_80386040 = obj;
            *(s32 *) (obj + 0x38) = fn_800AC854(0);
            fn_800B0F7C(1);
            fn_800B0F00(1);
            fn_800B0EB0((s32) fn_800AA8A4);
            fn_800AC958(*(s32 *) (obj + 0x50));
            *(s32 *) (obj + 0x50) = *(s32 *) (lbl_80386068 + 0x3C);
            fn_800C3E30(*(s32 *) (obj + 0x50), lbl_80388E8C);
            fn_8008FD50(3, (s32) lbl_8024923C[(s8) ((u8 *) lbl_80386040)[0x8A]].f1);
        }
        lbl_802A2B60[0x1A8] = 1;
        return (u32) obj;
    }
    return 0;
}
