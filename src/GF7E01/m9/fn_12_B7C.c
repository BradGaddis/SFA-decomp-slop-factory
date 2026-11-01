#include "types.h"

typedef u8 *Ptr;

extern void fn_80019C7C();
extern void fn_80162610(s32);
extern Ptr fn_8003D1D4(Ptr, Ptr, u32, u32);
extern void fn_8003E968(Ptr, Ptr);
extern void fn_801075BC(Ptr);
extern void fn_800A9984(Ptr, Ptr);
extern float fn_80032DF8(Ptr);
extern void fn_8008D8A8(Ptr, u32, float);
extern void fn_80092358(Ptr);
extern void fn_80073084(Ptr, u32);
extern void fn_8001F840(Ptr);
extern void fn_80114BF0(u32, u32);
extern void fn_801101BC(Ptr, u32);
extern void fn_80105758(Ptr, u32);
extern void fn_8001D458(s32);
extern u32 fn_80050F24(Ptr);
extern void fn_800796A4(Ptr, u32, u32, Ptr, Ptr, u32);
extern void fn_800433EC(u32, u32);
extern void fn_80029108(Ptr);
extern void fn_80028FCC(Ptr);
extern void fn_80020838(Ptr);
extern void fn_80096CD4(Ptr);
extern void fn_800A2164(u32, u32);
extern void fn_800A1878(Ptr);
extern void fn_800A9904(Ptr, u32);
extern void fn_80072F98(Ptr, u32);
extern float fn_800A16BC(Ptr);
extern void fn_800F4F34(float);
extern void fn_800D35D0(Ptr, u32, u32);
extern u32 fn_800D35B8();
extern void fn_800D134C(u32, u32);
extern void fn_800EB2E4(Ptr);
extern void fn_80101D0C(Ptr, u32);
extern void fn_800369CC(Ptr);
extern float fn_80115BB8(Ptr);
extern void fn_800B16D4(Ptr, float);
extern void fn_800C29C4();
extern void fn_8008FEF8(Ptr, u32);

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802B2900[];

extern void fn_12_160();
extern void fn_12_174();

void fn_12_B7C(u8 *arg0) {
    Ptr p;
    Ptr q;
    Ptr r;
    u32 t;

    fn_80019C7C();
    fn_80162610(0);
    p = fn_8003D1D4(lbl_802B2900, 0, -1, 0x38);
    if (p == 0) {
        return;
    }
    *(Ptr *) (arg0 + 0x44) = p;
    fn_8003E968(arg0, p);
    fn_801075BC(arg0);
    fn_800A9984(arg0, p);
    fn_8008D8A8(p, lbl_802A2B60[0x13e], fn_80032DF8(p));
    fn_80092358(p);
    fn_80073084(p, lbl_802A2B60[0x13e]);
    fn_8001F840(p);
    fn_80114BF0(*(u32 *) (lbl_802A2B60 + 0x180), lbl_802A2B60[0x13c]);
    fn_801101BC(p, 0);
    fn_80105758(p, 0);
    q = fn_8003D1D4(lbl_802B2900, p, -1, 0x38);
    if (q != 0) {
        *(u32 *) (q + 0x28) = (u32) &fn_12_174;
    }
    *(Ptr *) (lbl_802A2B60 + 0x188) = q;
    r = fn_8003D1D4(lbl_802B2900, p, -1, 0x38);
    if (r != 0) {
        *(u32 *) (r + 0x28) = (u32) &fn_12_160;
    }
    *(Ptr *) (lbl_802A2B60 + 0x17c) = r;
    if ((s8) lbl_802A2D20[0] >= 0) {
        fn_8001D458(0);
        lbl_802A2B60[0x15] = lbl_802A2D20[0];
        t = fn_80050F24(*(Ptr *) (lbl_802A2B60 + 0x188));
        fn_800796A4(*(Ptr *) (lbl_802A2B60 + 0x17c), 0, lbl_802A2B60[0x143],
                    lbl_802A2B50, lbl_802A2B50, t);
        fn_800433EC(0, t);
    }
    fn_80029108(p);
    fn_80028FCC(p);
    fn_80020838(p);
    fn_80096CD4(p);
    fn_800A2164(0xa0, 0xa0);
    fn_800A1878(arg0);
    fn_800A9904(p, 0);
    fn_80072F98(p, lbl_802A2B60[0x13e]);
    fn_800F4F34(fn_800A16BC(p));
    fn_800D35D0(p, 0x2ee, 1);
    fn_800D134C(fn_800D35B8(), lbl_802A2B60[0x13e]);
    fn_800EB2E4(p);
    fn_800A9904(p, 1);
    fn_80101D0C(p, 0);
    fn_800369CC(p);
    fn_800B16D4(p, fn_80115BB8(p));
    fn_800C29C4();
    fn_8008FEF8(p, lbl_802A2B60[0x13e]);
}
