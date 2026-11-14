#include "types.h"

extern M2C_UNK fn_11_3607C(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_3A0;
__declspec(section ".data") extern f32 lbl_11_rodata_3BC;
__declspec(section ".data") extern f32 lbl_11_rodata_3E8;
__declspec(section ".data") extern f32 lbl_11_rodata_3F8;
__declspec(section ".data") extern f32 lbl_11_rodata_410;
__declspec(section ".data") extern f32 lbl_11_rodata_414;
__declspec(section ".data") extern f32 lbl_11_rodata_418;
__declspec(section ".data") extern f32 lbl_11_rodata_41C;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

void fn_11_1F88(u8 * __restrict arg0) {
    u8 *self = arg0;
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    M2C_UNK (*temp_r12)(void *);
    M2C_UNK (*temp_r12_2)(void *);
    s32 __attribute__((aligned(16))) temp_r0;

    fn_8001FDE0(self);
    temp_r0 = M2C_FIELD(self, s32 *, 0x34);
    switch (temp_r0) {                              /* irregular */
    case 0:
        temp_r12 = M2C_FIELD(self, M2C_UNK (**)(void *), 0x190);
        if (temp_r12 != NULL) {
            temp_r12(self + 0x120);
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        case 1:
            fn_800208FC((u32) self, (u32) (self + 0x120), (u32) (self + 0x140), (u32) &arg_sp20);
            if (lbl_11_rodata_410 > arg_sp20) {
                temp_r12_2 = M2C_FIELD(self, M2C_UNK (**)(void *), 0x194);
                if (temp_r12_2 != NULL) {
                    temp_r12_2(self + 0x120);
                    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
                } else {
                    M2C_FIELD(self, s32 *, 0x34) = 0;
                }
            }
        }
        break;
    case 2:
        fn_800208FC((u32) self, (u32) (self + 0x120), (u32) (self + 0x140), (u32) &arg_sp18);
        if ((arg_sp18 < lbl_11_rodata_410) != 0) {
            fn_8015E8DC(&arg_sp30, self + 0x160, (s32) &lbl_11_rodata_3A0);
            arg_sp34 += lbl_11_rodata_3BC;
            M2C_FIELD(self, f32 *, 0x120) = (f32) (M2C_FIELD(self, f32 *, 0x120) + arg_sp30);
            M2C_FIELD(self, f32 *, 0x124) = (f32) (M2C_FIELD(self, f32 *, 0x124) + arg_sp34);
            M2C_FIELD(self, f32 *, 0x128) = (f32) (M2C_FIELD(self, f32 *, 0x128) + arg_sp38);
            M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
        } else if (arg_sp18 < lbl_11_rodata_3E8) {
            M2C_FIELD(self, f32 *, 0x130) = (f32) (M2C_FIELD(self, f32 *, 0x130) - lbl_80385B08);
            if (M2C_FIELD(self, f32 *, 0x130) < lbl_11_rodata_3F8) {
                fn_800284DC((u32) self, (u32) (self + 0x80), (u32) (self + 0x160), 0x89U);
                M2C_FIELD(self, f32 *, 0x130) = (f32) lbl_11_rodata_414;
            }
        }
        break;
    case 3:
        fn_800208FC((u32) self, (u32) (self + 0x120), (u32) (self + 0x140), (u32) &arg_sp10);
        if (arg_sp10 < lbl_11_rodata_410) {
            M2C_FIELD(self, s32 *, 0x34) = 0;
        }
        break;
    }
    fn_8001F770((u32) self);
    if ((u16) M2C_FIELD(self, u16 *, 0xE2) != 0) {
        if (M2C_FIELD(self, s16 *, 0xDE) <= 0) {
            fn_11_3607C(M2C_FIELD(self, s32 *, 0x10), M2C_FIELD(self, s16 *, 0xF4), self + 0x80, self + 0x90, 0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
        fn_8009145C(0x36U, (u32) (self + 0x80), 0U, 0U, lbl_11_rodata_418, lbl_11_rodata_3F8);
        M2C_FIELD(self, u16 *, 0xE2) = 0U;
        M2C_FIELD(self, f32 *, 0x134) = (f32) lbl_11_rodata_41C;
        goto __attribute__((aligned(16))) block_24;
    }
block_24:
    M2C_FIELD(self, f32 *, 0x134) = (f32) (M2C_FIELD(self, f32 *, 0x134) - lbl_80385B08);
    fn_800FE83C(M2C_FIELD(self, s32 *, 0x94), 2);
}
