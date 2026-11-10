#include "types.h"

__declspec(section ".data") extern f32 lbl_802FA0A0[4];
__declspec(section ".data") extern M2C_UNK lbl_802FB018;
extern u32 lbl_80385790;
extern u32 lbl_803869C4;
extern u32 lbl_803869C8[2];
extern M2C_UNK *lbl_803869E0;
extern const f32 lbl_8038ADB8;
extern const f32 lbl_8038ADC8;
extern const f32 lbl_8038ADCC;

extern void fn_8012E91C(u32, u32);
extern u32 fn_8012E820(u32, u32);
extern void fn_8017719C(f32, f32, f32, f32, f32, f32);
extern void fn_80176068(void);

void fn_80174C50(u8 *arg0, u32 arg1) {
    u32 v;
    u32 a;
    u32 b;
    u32 n;
    u32 size;

    v = *(u32 *)arg0;
    M2C_FIELD(&lbl_802FB018, u32 *, 0xC) = v & 3;
    M2C_FIELD(&lbl_802FB018, u32 *, 0x10) = (v >> 2) & 7;
    M2C_FIELD(&lbl_802FB018, u32 *, 8) = *(u32 *)(arg0 + 0x14);
    M2C_FIELD(&lbl_802FB018, u32 *, 0x14) = 0;
    M2C_FIELD(&lbl_802FB018, u32 *, 0x18) = 0;
    M2C_FIELD(&lbl_802FB018, u32 *, 0x1C) = 0;
    M2C_FIELD(&lbl_802FB018, u32 *, 0x20) = 0;
    M2C_FIELD(&lbl_802FB018, u32 *, 0) = *(u16 *)(arg0 + 4);
    M2C_FIELD(&lbl_802FB018, u32 *, 4) = *(u16 *)(arg0 + 6);
    n = (*(u16 *)(arg0 + 8) == 0x1C0) ? 0x1E0 : *(u16 *)(arg0 + 8);
    a = M2C_FIELD(&lbl_802FB018, u32 *, 0);
    b = M2C_FIELD(&lbl_802FB018, u32 *, 4);
    lbl_802FA0A0[0] = lbl_8038ADB8 - (f32)(a >> 1);
    lbl_802FA0A0[1] = lbl_8038ADB8 - (f32)(b >> 1);
    lbl_802FA0A0[2] = (f32)a;
    lbl_802FA0A0[3] = (f32)b;
    size = (((*(u16 *)(arg0 + 4) + 0xF) & 0xFFF0) * n) * 2;
    if (arg1 != 0) {
        fn_8012E91C(lbl_80385790, lbl_803869C8[0]);
        fn_8012E91C(lbl_80385790, lbl_803869C8[1]);
        lbl_803869C8[0] = fn_8012E820(lbl_80385790, size);
        lbl_803869C8[1] = fn_8012E820(lbl_80385790, size);
    }
    if (arg1 == 0) {
        lbl_803869C4 = lbl_803869C8[0];
    }
    fn_8017719C(lbl_8038ADC8, lbl_8038ADC8, (f32)M2C_FIELD(lbl_803869E0, u16 *, 4),
                 (f32)M2C_FIELD(lbl_803869E0, u16 *, 8), lbl_8038ADC8, lbl_8038ADCC);
    if (arg1 == 0) {
        fn_80176068();
    }
}
