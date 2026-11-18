#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" void fn_801F7320(M2C_UNK a, M2C_UNK b, ...);
extern "C" s32 fn_80194654(void *a, s32 b, s32 c, s32 d, s32 e);
extern "C" u8 *fn_801952E4(s32);
extern "C" void fn_80194930(s32);
extern "C" u32 fn_8015FFD4(u32);
extern "C" void fn_80160030(void *);
extern "C" u8 *fn_800C54D8(void);
extern "C" void fn_800C53EC(void *, void *);
extern "C" void fn_8001A884(void *, void *, s32, void *);
extern "C" void fn_8003CE84(void *);
extern "C" void fn_8003CFD0(void *, void *);

__declspec(section ".data") extern u8 lbl_80215A58[];
__declspec(section ".data") extern u8 lbl_802B2900[];
__declspec(section ".data") extern u8 lbl_802DD350[];
extern "C" u8 lbl_80386148;
extern "C" u32 lbl_80386424;
extern "C" s32 lbl_80386428;
extern "C" const f32 lbl_8038A568;

extern M2C_UNK fn_80114788;

extern "C" void fn_80114490(u32 arg0) {
    s32 i;
    s32 n;
    s32 v;
    u8 *p;
    u8 *q;
    u32 *r;
    u8 *sp0;

    q = lbl_80215A58;
    switch ((s8) arg0) {
    case 0:
        fn_801F7320((M2C_UNK) lbl_802DD350, (M2C_UNK) ((void *) (M2C_UNK) ((u32) q)));
        break;
    case 2:
        fn_801F7320((M2C_UNK) lbl_802DD350, (u32) q + 0x10);
        break;
    case 0xF:
        fn_801F7320((M2C_UNK) lbl_802DD350, (u32) q + 0x20);
        break;
    case 0x1D:
        fn_801F7320((M2C_UNK) lbl_802DD350, (u32) q + 0x30);
        break;
    default:
        return;
    }
    p = (u8 *) lbl_80386424;
    if (p != NULL) {
        for (i = 0; i < lbl_80386428; i++) {
            if (M2C_FIELD(p, u16 *, 0) & 0x8000) {
                r = M2C_FIELD(p, u32 **, 4);
                if (r != NULL) {
                    if (*r == (u32) M2C_FIELD(p, u32 *, 8)) {
                        fn_8003CE84(lbl_802B2900);
                        fn_8003CFD0(lbl_802B2900, M2C_FIELD(p, u32 **, 4));
                    }
                    M2C_FIELD(p, u16 *, 0) |= 0x2000;
                }
            }
            p += 0x40;
        }
        q = (u8 *) lbl_80386424;
        for (n = 0; n < lbl_80386428; n++) {
            M2C_FIELD(q, s16 *, 0) = 0;
            M2C_FIELD(q, s16 *, 2) = 0;
            M2C_FIELD(q, s32 *, 4) = 0;
            M2C_FIELD(q, s32 *, 8) = -1;
            M2C_FIELD(q, s16 *, 0xC) = 0;
            M2C_FIELD(q, s16 *, 0xE) = 0;
            M2C_FIELD(q, f32 *, 0x18) = lbl_8038A568;
            M2C_FIELD(q, f32 *, 0x14) = lbl_8038A568;
            M2C_FIELD(q, f32 *, 0x10) = lbl_8038A568;
            M2C_FIELD(q, s32 *, 0x28) = 0;
            M2C_FIELD(q, s32 *, 0x24) = 0;
            M2C_FIELD(q, s32 *, 0x20) = 0;
            M2C_FIELD(q, s16 *, 0x2C) = 0;
            M2C_FIELD(q, s32 *, 0x30) = 0;
            M2C_FIELD(q, s16 *, 0x38) = 0;
            M2C_FIELD(q, f32 *, 0x34) = lbl_8038A568;
            M2C_FIELD(q, s32 *, 0x3C) = 0;
            q += 0x40;
        }
        fn_80160030((void *) lbl_80386424);
        lbl_80386424 = 0;
        lbl_80386428 = 0;
    }
    if ((s8) lbl_80386148 != 0) {
        sp0 = fn_800C54D8();
    } else {
        v = fn_80194654(lbl_802DD350, 1, 0, 3, 0);
        if (v < 0) {
            return;
        }
        sp0 = fn_801952E4(v) + 0x20;
        fn_80194930(v);
    }
    r = (u32 *) fn_8015FFD4(((u32) (sp0 + 0x40)) & 0xFFFFFFC0);
    lbl_80386424 = (u32) r;
    if (r != NULL) {
        lbl_80386428 = (s32) ((u32) (sp0 + 0x40) >> 6);
        for (i = 0; i < lbl_80386428; i++) {
            M2C_FIELD(r, s16 *, 0) = 0;
            M2C_FIELD(r, s16 *, 2) = 0;
            M2C_FIELD(r, s32 *, 4) = 0;
            M2C_FIELD(r, s32 *, 8) = -1;
            M2C_FIELD(r, s16 *, 0xC) = 0;
            M2C_FIELD(r, s16 *, 0xE) = 0;
            M2C_FIELD(r, f32 *, 0x18) = lbl_8038A568;
            M2C_FIELD(r, f32 *, 0x14) = lbl_8038A568;
            M2C_FIELD(r, f32 *, 0x10) = lbl_8038A568;
            M2C_FIELD(r, s32 *, 0x28) = 0;
            M2C_FIELD(r, s32 *, 0x24) = 0;
            M2C_FIELD(r, s32 *, 0x20) = 0;
            M2C_FIELD(r, s16 *, 0x2C) = 0;
            M2C_FIELD(r, s32 *, 0x30) = 0;
            M2C_FIELD(r, s16 *, 0x38) = 0;
            M2C_FIELD(r, f32 *, 0x34) = lbl_8038A568;
            M2C_FIELD(r, s32 *, 0x3C) = 0;
            r += 0x10;
        }
    } else {
        lbl_80386428 = 0;
    }
    if (lbl_80386424 == 0) {
        return;
    }
    if ((s8) lbl_80386148 != 0) {
        fn_800C53EC((void *) lbl_80386424, (void *) &fn_80114788);
        return;
    }
    fn_8001A884((void *) lbl_80386424, lbl_802DD350, (s32) sp0, (void *) &fn_80114788);
}
