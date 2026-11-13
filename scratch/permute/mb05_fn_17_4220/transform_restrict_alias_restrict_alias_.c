#include "types.h"

extern void fn_8003CE84();
extern void fn_8003CFD0();
extern void fn_8003B898();
extern void fn_800D335C();
extern void fn_8001FDE0();
extern void fn_8015D214();
extern void fn_8015D25C();
extern void fn_8015D974();
extern M2C_UNK fn_8015E050();
extern void fn_800159AC();
extern void fn_8015E904();
extern void fn_8015E8DC();
extern void fn_800911D4();
__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_144;
extern const f32 lbl_17_rodata_174[];
extern __declspec(section ".data") f32 lbl_17_rodata_17C;
extern __declspec(section ".data") f32 lbl_17_rodata_188;
extern __declspec(section ".data") f32 lbl_17_rodata_18C;
extern __declspec(section ".data") f32 lbl_17_rodata_190;
extern __declspec(section ".data") f32 lbl_17_rodata_194;
extern __declspec(section ".data") f32 lbl_17_rodata_198;
extern const f32 lbl_17_rodata_C0;
extern __declspec(section ".data") f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_DC[];
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern const f32 lbl_80385B00[];
extern f32 lbl_80385B08;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) > (b) ? (b) : (a))

void fn_17_4220(u8 * __restrict self) {
    u8 *self_ = self;
    u8 sp20[0x40] __attribute__((aligned(16)));
    u8 sp10[0x10] __attribute__((aligned(16)));
    f32 temp_f0;

    s32 temp_r7;
    u8 *temp_p;

    if (M2C_FIELD(self_, s16 *, 0xDE) > 0) {
        goto block_2;
    }
    fn_800D335C(&sp10, 0, 0, 0x27DU, self_ + 0x70, 0, 0, 1, lbl_17_rodata_10C);
    fn_8003CE84((u32) &lbl_802B2900, (u32) self_);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self_);
    return;
block_2:
    fn_8001FDE0(self_);
    switch (M2C_FIELD(self_, s32 *, 0x34)) {
    case 0:
        M2C_FIELD(self_, f32 *, 0x138) = (f32) (M2C_FIELD(self_, f32 *, 0x138) + (lbl_80385B08 / (lbl_17_rodata_DC[0] + M2C_FIELD(self_, f32 *, 0x134))));
        M2C_FIELD(self_, f32 *, 0x138) = MIN(M2C_FIELD(self_, f32 *, 0x138), lbl_17_rodata_C8);
        fn_8003B898(self_ + 0x80, self_ + 0x11C, self_ + 0x128, 0, M2C_FIELD(self_, f32 *, 0x138));
        M2C_FIELD(self_, s32 *, 0x90) = (s32) (M2C_FIELD(self_, s32 *, 0x90) + ((s32) (M2C_FIELD(self_, s32 *, 0x14C) * lbl_80385AFC) >> 8));
        if (M2C_FIELD(self_, f32 *, 0x138) >= lbl_17_rodata_C8) {
            temp_p = M2C_FIELD(self_, u8 **, 0x100);
            temp_p += M2C_FIELD(self_, s32 *, 0x108) * 4;
            M2C_FIELD(self_, s32 *, 0x160) = M2C_FIELD(temp_p, s32 *, 0x1BC);
            fn_8015D214(M2C_FIELD(self_, s32 *, 0x160) + 0x40);
            fn_80011CCC(&sp20, M2C_FIELD(self_, s32 *, 0x160) + 0x1C8);
            fn_8015D974(&sp20);
            fn_8015E050();
            fn_8015D974(self_ + 0x40);
            fn_8015D25C(self_ + 0x170);
            M2C_FIELD(self_, f32 *, 0x88) = (f32) lbl_17_rodata_C0;
            M2C_FIELD(self_, f32 *, 0x84) = (f32) lbl_17_rodata_C0;
            M2C_FIELD(self_, f32 *, 0x80) = (f32) lbl_17_rodata_C0;
            M2C_FIELD(self_, s32 *, 0x98) = 0;
            M2C_FIELD(self_, s32 *, 0x94) = 0;
            M2C_FIELD(self_, s32 *, 0x90) = 0;
            if ((M2C_FIELD(self_, s32 *, 0x108) % 3) == 0) {
                M2C_FIELD(self_, f32 *, 0x134) = (f32) lbl_17_rodata_188;
                M2C_FIELD(self_, f32 *, 0x13C) = (f32) lbl_17_rodata_17C;
                M2C_FIELD(self_, s32 *, 0x150) = -0x480;
                M2C_FIELD(self_, f32 *, 0x154) = (f32) lbl_17_rodata_C0;
                if ((s32) M2C_FIELD(self_, s32 *, 0x108) == 0) {
                    M2C_FIELD(self_, f32 *, 0x158) = (f32) lbl_17_rodata_18C;
                } else {
                    M2C_FIELD(self_, f32 *, 0x158) = (f32) lbl_17_rodata_144;
                }
            } else {
                M2C_FIELD(self_, f32 *, 0x134) = (f32) lbl_17_rodata_190;
                M2C_FIELD(self_, f32 *, 0x13C) = (f32) lbl_17_rodata_194;
                M2C_FIELD(self_, s32 *, 0x150) = 0x300;
                M2C_FIELD(self_, f32 *, 0x154) = (f32) lbl_17_rodata_C0;
                M2C_FIELD(self_, f32 *, 0x158) = (f32) lbl_17_rodata_C0;
            }
            M2C_FIELD(self_, s32 *, 0x34) = (s32) (M2C_FIELD(self_, s32 *, 0x34) + 1);
        }
        break;
    case 1:
        M2C_FIELD(self_, f32 *, 0x134) = (f32) (M2C_FIELD(self_, f32 *, 0x134) - lbl_80385B08);
        if (M2C_FIELD(self_, f32 *, 0x134) <= lbl_17_rodata_C0) {
            fn_800159AC(self_ + 0x1B0, self_ + 0x40);
            M2C_FIELD(self_, f32 *, 0x140) = (f32) ((M2C_FIELD(M2C_FIELD(self_, void **, 0x100), f32 *, 0x140) + M2C_FIELD(self_, f32 *, 0x154)) - M2C_FIELD(self_, f32 *, 0x70));
            M2C_FIELD(self_, f32 *, 0x144) = (f32) ((M2C_FIELD(M2C_FIELD(self_, void **, 0x100), f32 *, 0x144) + M2C_FIELD(self_, f32 *, 0x158)) - M2C_FIELD(self_, f32 *, 0x74));
            M2C_FIELD(self_, f32 *, 0x148) = (f32) (M2C_FIELD(M2C_FIELD(self_, void **, 0x100), f32 *, 0x148) - M2C_FIELD(self_, f32 *, 0x78));
            fn_8015E904(self_ + 0x140, self_ + 0x140);
            fn_8015E8DC(self_ + 0x140, self_ + 0x140, (lbl_17_rodata_174[0] * M2C_FIELD(self_, f32 *, 0x13C)) * lbl_80385B00[0]);
            temp_r7 = (s32) (M2C_FIELD(self_, s32 *, 0x150) * lbl_80385AFC) >> 8;
            M2C_FIELD(self_, s32 *, 0x90) = (s32) (M2C_FIELD(self_, s32 *, 0x90) - temp_r7);
            M2C_FIELD(self_, f32 *, 0x1E0) = (f32) (M2C_FIELD(self_, f32 *, 0x1E0) + M2C_FIELD(self_, f32 *, 0x140));
            M2C_FIELD(self_, f32 *, 0x1E4) = (f32) (M2C_FIELD(self_, f32 *, 0x1E4) + M2C_FIELD(self_, f32 *, 0x144));
            M2C_FIELD(self_, f32 *, 0x1E8) = (f32) (M2C_FIELD(self_, f32 *, 0x1E8) + M2C_FIELD(self_, f32 *, 0x148));
            fn_800911D4(0x30U, (u32) (self_ + 0x70), 0U, (u32) self_, (u32) temp_r7, lbl_17_rodata_C8, lbl_17_rodata_C0);
            M2C_FIELD(M2C_FIELD(self_, void **, 0x100), s8 *, 0x23B) = 1;
            M2C_FIELD(self_, s32 *, 0x34) = (s32) (M2C_FIELD(self_, s32 *, 0x34) + 1);
        }
        break;
    case 2:
        M2C_FIELD(self_, s8 *, 0x118) = 1;
        M2C_FIELD(self_, s32 *, 0x90) = (s32) (M2C_FIELD(self_, s32 *, 0x90) - ((s32) (M2C_FIELD(self_, s32 *, 0x150) * lbl_80385AFC) >> 8));
        M2C_FIELD(self_, f32 *, 0x1E0) = (f32) (M2C_FIELD(self_, f32 *, 0x1E0) + M2C_FIELD(self_, f32 *, 0x140));
        M2C_FIELD(self_, f32 *, 0x1E4) = (f32) (M2C_FIELD(self_, f32 *, 0x1E4) + M2C_FIELD(self_, f32 *, 0x144));
        M2C_FIELD(self_, f32 *, 0x1E8) = (f32) (M2C_FIELD(self_, f32 *, 0x1E8) + M2C_FIELD(self_, f32 *, 0x148));
        if (M2C_FIELD(self_, f32 *, 0x1E8) < lbl_17_rodata_198) {
            fn_8003CE84((u32) &lbl_802B2900, (u32) self_);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self_);
        }
        break;
    }
}
