#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800131C4(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_80014E84(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);
extern "C" M2C_UNK fn_8008C92C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80106FBC(void *);
extern "C" M2C_UNK fn_80108CD8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80108DA4(M2C_UNK);

extern "C" M2C_UNK lbl_80385760;
extern "C" f32 lbl_80385B08;
extern "C" u8 lbl_80385C90;
extern "C" const f32 lbl_8038A7F4;
extern "C" const f32 lbl_8038A80C;
extern "C" const f32 lbl_8038A850;

extern "C" u32 fn_80123238(u8 *arg0, u8 *arg1) {
    s16 b[3];
    s16 a[3];
    f32 d[34] __attribute__((aligned(16)));
    f32 c[3] __attribute__((aligned(16)));

    M2C_FIELD(arg0, u16 *, 0x100) = 0x9002U;
    if ((s32) lbl_80385C90 < 2) {
    } else if ((s32) lbl_80385C90 < 5) {
        M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 1);
    }
    M2C_FIELD(arg0, s8 *, 0x102) = (s8) M2C_FIELD(arg1, s16 *, 0xC);
    M2C_FIELD(arg0, s8 *, 0x103) = (s8) M2C_FIELD(arg1, s16 *, 0xE);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    b[0] = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    b[1] = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    b[2] = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_80014E84((M2C_UNK)(arg0 + 0x40), (M2C_UNK) b, 2U, (M2C_UNK)(arg0 + 0x80));
    fn_8008C92C((M2C_UNK)(arg0 + 0x80), (M2C_UNK)(arg0 + 0x1A0), (M2C_UNK)(arg0 + 0x1B8),
                (M2C_UNK)(arg0 + 0x190), (M2C_UNK) arg0, 6U, 0U);
    M2C_FIELD(arg0, u8 *, 0xAC) = 2U;
    a[0] = (s16) M2C_FIELD(arg1, s32 *, 0x20);
    a[1] = (s16) M2C_FIELD(arg1, s32 *, 0x24);
    a[2] = (s16) M2C_FIELD(arg1, s32 *, 0x28);
    fn_8001295C((M2C_UNK)(arg0 + 0x120), (M2C_UNK) a,
                (M2C_UNK) * ((u8 *) &lbl_80385760 + M2C_FIELD(arg0, u8 *, 0xAC)));
    c[0] = lbl_8038A80C;
    c[1] = lbl_8038A80C;
    c[2] = lbl_8038A7F4;
    fn_800131C4((void *) c, (void *) c, (M2C_UNK)(arg0 + 0x120));
    M2C_FIELD(arg0, f32 *, 0x110) = c[0];
    M2C_FIELD(arg0, f32 *, 0x114) = c[1];
    M2C_FIELD(arg0, f32 *, 0x118) = c[2];
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_8038A7F4;
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32)(lbl_80385B08 * (f32)(fn_80015AFC(3) & 3));
    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) lbl_8038A850;
    M2C_FIELD(arg0, u8 *, 0x174) = (u8)(((u8) M2C_FIELD(arg1, u8 *, 0x30) >> 6U) & 3);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x174) != 0) {
        M2C_FIELD(arg0, u8 *, 0x175) = (u8)((u16) M2C_FIELD(arg1, u8 *, 0x30) >> 4U);
        M2C_FIELD(arg0, u8 *, 0x177) = 0U;
        M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_8038A80C;
        M2C_FIELD(arg0, void **, 0x17C) = (void *)(fn_80108CD8((s32) M2C_FIELD(arg0, u8 *, 0x175),
                                                              (s32) M2C_FIELD(arg0, u8 *, 0x177)));
        M2C_FIELD(arg0, s8 *, 0x176) = fn_80108DA4((s32) M2C_FIELD(arg0, u8 *, 0x175));
        fn_80106FBC((void *) d);
        M2C_FIELD(arg0, f32 *, 0x168) = d[0];
        M2C_FIELD(arg0, f32 *, 0x16C) = d[1];
        M2C_FIELD(arg0, f32 *, 0x170) = d[2];
        if ((void *) M2C_FIELD(arg0, void **, 0x17C) == NULL) {
            return 0U;
        }
    }
    return 1U;
}
