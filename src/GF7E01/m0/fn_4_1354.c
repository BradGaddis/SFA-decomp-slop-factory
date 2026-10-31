#include "types.h"

extern u8 lbl_802B2900;
extern u8 lbl_802A2B60[];

extern void fn_80019C7C();
extern void fn_80162610(u32);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8003E968(void *, void *);
extern void fn_801075BC(u32);
extern void fn_80032DF8(void *);
extern void fn_8008D8A8(void *, u32);
extern void fn_80092358(void *);
extern void fn_80073084(void *, u32);
extern void fn_4_2ED4(void *);
extern void fn_80029108(void *);
extern void fn_4_2548(void *);
extern void fn_80096CD4(void *);
extern void fn_800A2164(u32, u32);
extern void fn_800A1878(void *);
extern void fn_80072F98(void *, u32);
extern void fn_800A16BC(void *);
extern void fn_800F4F34();
extern void fn_800D35D0(void *, u32, u32);
extern u32 fn_800D35B8();
extern void fn_800D134C(u32, u32);
extern void fn_800EB2E4(void *);
extern void fn_80101D0C(void *, u32);
extern void fn_800369CC(void *);
extern void fn_80115BB8(void *);
extern void fn_8008FDDC(void *, u32);

void fn_4_1354(u8 *a) {
    u8 *p;

    fn_80019C7C();
    fn_80162610(0);
    if ((p = fn_8003D1D4(&lbl_802B2900, 0, -1, 0x38)) != 0) {
        *(u32 *)(a + 0x40) = (u32)p;
        fn_8003E968(a, p);
        fn_801075BC(*(u32 *)(lbl_802A2B60 + 0x178));
        fn_80032DF8(p);
        fn_8008D8A8(p, lbl_802A2B60[0x13E]);
        fn_80092358(p);
        fn_80073084(p, lbl_802A2B60[0x13E]);
        *(u32 *)(lbl_802A2B60 + 0x180) = 0;
        fn_4_2ED4(p);
        fn_80029108(p);
        *(u32 *)(lbl_802A2B60 + 0x190) = 0;
        fn_4_2548(p);
        fn_80096CD4(p);
        fn_800A2164(0xA0, 0xA0);
        fn_800A1878(a);
        fn_80072F98(p, lbl_802A2B60[0x13E]);
        fn_800A16BC(p);
        fn_800F4F34();
        fn_800D35D0(p, 0x2EE, 1);
        fn_800D134C(fn_800D35B8(), lbl_802A2B60[0x13E]);
        fn_800EB2E4(p);
        fn_80101D0C(p, 0);
        fn_800369CC(p);
        fn_80115BB8(p);
        fn_8008FDDC(p, lbl_802A2B60[0x13E]);
    }
}
