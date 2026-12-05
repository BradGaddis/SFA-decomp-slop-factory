#include "types.h"

extern f32 fn_80070990(u32, void *, f32);
extern void fn_80019BE0(f32);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_8012427C(void *, void *);
extern void fn_800930D8(u32, u32, void *);
extern f32 fn_8003C180(s32, f32, f32, f32);
extern void fn_8015D1C4(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D8DC(f32, f32, f32);
extern void fn_800FB880(void *);
extern void fn_8015D974(void *);
extern void fn_801621B0(u32, f32);
extern void fn_80124254(void);
extern void fn_800198B8(void);
extern void fn_80019B90(void);
extern f32 lbl_12_rodata_A0C[];
extern f32 lbl_12_rodata_A14[];
extern f32 lbl_12_rodata_A38[];
extern f32 lbl_80385B08;

void fn_12_16A24(u8 *arg0) {
    f32 r;
    f32 t;
    u32 st;
    u32 flags;
    u32 sp[3];

    if (*(s8 *) (arg0 + 0xFE) != 1) {
        return;
    }
    r = fn_80070990(0x604, arg0 + 0x40, lbl_12_rodata_A14[0]);
    t = r;
    if (*(f32 *) (arg0 + 0x1AC) < t) {
        t = *(f32 *) (arg0 + 0x1AC);
    }
    if (lbl_12_rodata_A0C[0] == t) {
        flags = *(u16 *) (arg0 + 0x6);
        flags &= ~2;
        *(u16 *) (arg0 + 0x6) = flags;
        return;
    }
    flags = *(u16 *) (arg0 + 0x6);
    flags |= 2;
    *(u16 *) (arg0 + 0x6) = flags;
    fn_80019BE0(r);
    fn_80019A1C(0);
    if (lbl_12_rodata_A0C[0] == *(f32 *) (arg0 + 0xE8)) {
        fn_80019C50(arg0 + 0x260);
        fn_80019808(0, arg0 + 0x288, arg0 + 0x270);
    } else {
        fn_8012427C(arg0 + 0xE8, arg0 + 0x70);
    }
    fn_800930D8(0x5D6, *(u32 *) (arg0 + 0x150), arg0 + 0x40);
    st = *(u32 *) (arg0 + 0x2A4);
    if (st == 5 || st - 6 <= 2U || st == 9) {
        if (st == 8 || st == 9) {
            *(f32 *) (arg0 + 0x22C) = *(f32 *) (arg0 + 0x22C) - lbl_80385B08 * lbl_12_rodata_A38[0];
            *(f32 *) (arg0 + 0x22C) = *(f32 *) (arg0 + 0x22C) <= lbl_12_rodata_A0C[0] ? lbl_12_rodata_A0C[0] : *(f32 *) (arg0 + 0x22C);
        } else if (st == 5 && *(s32 *) (arg0 + 0x2B4) >= 0x50) {
            *(f32 *) (arg0 + 0x22C) = *(f32 *) (arg0 + 0x22C) + lbl_80385B08 * lbl_12_rodata_A38[0];
            *(f32 *) (arg0 + 0x22C) = *(f32 *) (arg0 + 0x22C) >= lbl_12_rodata_A14[0] ? lbl_12_rodata_A14[0] : *(f32 *) (arg0 + 0x22C);
        } else {
            *(f32 *) (arg0 + 0x22C) = *(f32 *) (arg0 + 0x22C) + lbl_80385B08 * lbl_12_rodata_A38[0];
            *(f32 *) (arg0 + 0x22C) = *(f32 *) (arg0 + 0x22C) >= lbl_12_rodata_A14[0] ? lbl_12_rodata_A14[0] : *(f32 *) (arg0 + 0x22C);
        }
        *(f32 *) (arg0 + 0x230) = fn_8003C180(3, lbl_12_rodata_A0C[0], lbl_12_rodata_A14[0], *(f32 *) (arg0 + 0x22C));
        fn_8015D1C4();
        fn_8015D840(*(f32 *) (arg0 + 0x240), *(f32 *) (arg0 + 0x244), *(f32 *) (arg0 + 0x248));
        {
            f32 q = *(f32 *) (arg0 + 0x230);

            fn_8015D8DC(q, q, q);
        }
        sp[0] = *(u32 *) (arg0 + 0x90);
        sp[1] = *(u32 *) (arg0 + 0x94);
        sp[2] = *(u32 *) (arg0 + 0x98);
        fn_800FB880(sp);
        if (*(u32 *) (arg0 + 0x2A4) == 3 || *(u32 *) (arg0 + 0x2A4) == 8) {
            fn_8015D974(arg0 + 0x160);
        }
        fn_801621B0(0x604, t);
    }
    fn_80124254();
    fn_800198B8();
    fn_80019B90();
}
