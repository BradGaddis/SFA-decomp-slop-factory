#include "types.h"

extern f32 lbl_803868F8;
extern f32 lbl_803868FC;
extern u32 lbl_80386968;
extern u32 lbl_80386A7C;
extern const f32 lbl_8038ACDC;
extern f32 lbl_8038ACE0;

u32 fn_8016E80C(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 __attribute__((aligned(16))) __m2c_bw1;
    u8 sp_frame[216] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp8 (*(s32 *)(sp_frame - 0x18))
#define arg_spC (*(s32 *)(sp_frame - 0x14))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp8C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))

    s32 __attribute__((aligned(16))) temp_r4;
    s32 __attribute__((aligned(16))) temp_r4_2;
    u32 __attribute__((aligned(16))) temp_r3;
    u8 *temp_r7;

    lbl_80386968 = M2C_FIELD(arg0, u32 *, 0x70);
    if (arg1 != 0) {
        fn_8015CE60(farg0, farg1, farg2, farg3, farg4, farg5);
        *((s32 *) &arg_sp80) = arg_spB0;
        arg_sp84 = arg_spC0;
        arg_sp88 = arg_spD0;
        arg_sp8C = arg_spE0;
        arg_sp90 = arg_spB4;
        arg_sp94 = arg_spC4;
        arg_sp98 = arg_spD4;
        arg_sp9C = arg_spE4;
        arg_spA0 = arg_spB8;
        arg_spA4 = arg_spC8;
        arg_spA8 = arg_spD8;
        arg_spAC = arg_spE8;
        __m2c_bw1 = (fn_8013AFB8((u32) &arg_sp50, lbl_803868FC, lbl_803868F8, lbl_8038ACDC, lbl_8038ACE0, lbl_8038ACDC, lbl_8038ACDC));
        fn_8013AD04((*( f32 *)(void *)&__m2c_bw1));
        fn_80187990((u32) &arg_sp20, M2C_FIELD(arg0, s32 *, 0x20) + 0x1E, 0U);
    }
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0xB4) = (s32) M2C_FIELD(arg0, s32 *, 0);
    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (temp_r4 + 1);
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x104) = temp_r4;
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x74) * 4)), s32 *, 0xF4) = (s32) (M2C_FIELD(arg0, s32 *, 0) + 1);
    temp_r4_2 = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (temp_r4_2 + 1);
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x74) * 4)), s32 *, 0x144) = temp_r4_2;
    arg_sp8 = 0;
    arg_spC = 0;
    fn_801827C4(M2C_FIELD(arg0, u32 *, 0x70), M2C_FIELD(arg0, u32 *, 0x74), 0U, 3U, 1U, 0U, 0U, 0U);
    if ((s32) M2C_FIELD(arg0, s32 *, 8) != 0) {
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x154) = 4;
        if ((u32) ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 0) & 0x8000000F) + 0x80000000) == 3U) {
            arg_sp8 = 1;
            arg_spC = 0;
            fn_80185370(M2C_FIELD(arg0, u32 *, 0x70), 0xFU, 8U, 0xAU, 0xFU, 0U, 0U, ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x8C), u32 *, 0x10) >> 0x1AU) & 3);
        } else {
            arg_sp8 = 1;
            arg_spC = 0;
            fn_80185370(M2C_FIELD(arg0, u32 *, 0x70), 0xFU, 8U, 0xAU, 0xFU, 0U, 0U, lbl_80386A7C);
        }
        arg_sp8 = 1;
        arg_spC = 0;
        arg_sp10 = 0;
        arg_sp14 = 0;
        return fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 4U, 5U, 7U, 0U, 0U, 0U);
    }
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x154) = 0xFF;
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x70);
    if (temp_r3 == 0) {
        arg_sp8 = 1;
        arg_spC = 0;
        fn_80185370(temp_r3, 0xFU, 0xFU, 0xFU, 8U, 0U, 0U, 0U);
        arg_sp8 = 1;
        arg_spC = 0;
        arg_sp10 = 0;
        arg_sp14 = 0;
        return fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 4U, 0U, 0U, 0U);
    }
    temp_r7 = M2C_FIELD(arg0, void **, 0x88);
    if ((u8) M2C_FIELD(temp_r7, u8 *, 0x1E) == 0xFF) {
        arg_sp8 = 1;
        arg_spC = 0;
        fn_80185370(temp_r3, 0U, 8U, 9U, 0xFU, 0U, 0U, 0U);
    } else {
        arg_sp8 = 1;
        arg_spC = 0;
        fn_80185370(temp_r3, (u32) M2C_FIELD(temp_r7, u8 *, 0x1A), (u32) M2C_FIELD(temp_r7, u8 *, 0x1B), (u32) M2C_FIELD(temp_r7, u8 *, 0x1C), (u32) M2C_FIELD(temp_r7, u8 *, 0x1D));
    }
    arg_sp8 = 1;
    arg_spC = 0;
    arg_sp10 = 0;
    arg_sp14 = 0;
    return fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 0U, 0U, 0U, 0U);
}
