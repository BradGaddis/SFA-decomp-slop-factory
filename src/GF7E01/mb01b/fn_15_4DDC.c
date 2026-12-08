#include "types.h"

__declspec(section ".data") extern f32 lbl_15_rodata_130;
__declspec(section ".data") extern f32 lbl_15_rodata_148;
__declspec(section ".data") extern f32 lbl_15_rodata_1B4;
__declspec(section ".data") extern f32 lbl_15_rodata_1B8;
__declspec(section ".data") extern f32 lbl_15_rodata_1C0;
__declspec(section ".data") extern f32 lbl_15_rodata_1DC;
__declspec(section ".data") extern u32 lbl_15_rodata_A8[3];
__declspec(section ".data") extern f32 lbl_15_rodata_C0;
__declspec(section ".data") extern f32 lbl_15_rodata_D8;
__declspec(section ".data") extern f32 lbl_15_rodata_EC;
__declspec(section ".data") extern f32 lbl_15_rodata_F4;
__declspec(section ".data") extern f32 lbl_15_rodata_F8;
extern M2C_UNK lbl_80386170;

extern void fn_8003D75C(void *);
extern void fn_800D22B4(void *, f32 *, f32 *, f32, f32);
extern void fn_800D31D8(void *, u32, f32 *, f32);
extern void fn_800D335C(void *, void *, void *, u32, void *, u32, u32, u32, f32);
extern void fn_800D2698(void *, void *, u32, u32);
extern void fn_800D2D78(void *, void *);
extern void fn_8005E564(void *, void *, u32);
extern void fn_800284DC(void *, void *, void *, u32);

void fn_15_4DDC(u8 const *arg0) {
    f32 v84[3];
    f32 v78[3];
    f32 v6C[3];
    f32 v60[3];
    s32 p58[2];
    s32 p50[2];
    s32 p38[2];
    s32 p28[2];
    s32 p18[2];
    s32 p10[2];
    s32 p8[2];
    u32 sp48[2];
    u32 sp40[2];
    u32 sp30[2];
    u32 sp20[2];
    f32 var_f1;
    u32 zero;
    u8 *temp_r31;
    void *temp_r30;

    zero = 0;
    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    temp_r30 = M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x10), void **, 0x10);
    if (((u8) M2C_FIELD(temp_r30, u8 *, 0x12D) != 0) && (M2C_FIELD(temp_r31, s16 *, 0xDE) > 0)) {
        M2C_FIELD(arg0, s8 *, 0xCC) = 0x1E;
    } else {
        M2C_FIELD(arg0, s8 *, 0xCC) = 0x10;
    }
    fn_8003D75C((void *) arg0);
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x109) == 1) {
        p58[0] = M2C_FIELD(arg0, s32 *, 0x100);
        p58[1] = M2C_FIELD(arg0, s32 *, 0x104);
        fn_800D22B4(p58, &lbl_15_rodata_1C0, &lbl_15_rodata_1B4, lbl_15_rodata_1B4, lbl_15_rodata_1C0);
        fn_800D31D8((void *) (arg0 + 0x100), zero, &lbl_15_rodata_130, lbl_15_rodata_130);
        p50[0] = M2C_FIELD(arg0, s32 *, 0x108);
        p50[1] = M2C_FIELD(arg0, s32 *, 0x10C);
        fn_800D22B4(p50, &lbl_15_rodata_1C0, &lbl_15_rodata_1B4, lbl_15_rodata_1B4, lbl_15_rodata_1C0);
        fn_800D31D8((void *) (arg0 + 0x108), zero, &lbl_15_rodata_130, lbl_15_rodata_130);
        v84[0] = M2C_FIELD(arg0, f32 *, 0x70);
        v84[1] = M2C_FIELD(arg0, f32 *, 0x74);
        v84[2] = M2C_FIELD(arg0, f32 *, 0x78) - lbl_15_rodata_148;
        fn_800D335C(sp48, 0U, 0U, 0xC0U, v84, 0U, 0U, 1U, lbl_15_rodata_F8);
        ((u32 *) v78)[0] = lbl_15_rodata_A8[0];
        ((u32 *) v78)[1] = lbl_15_rodata_A8[1];
        ((u32 *) v78)[2] = lbl_15_rodata_A8[2];
        v78[0] = M2C_FIELD(temp_r31, f32 *, 0x40) * lbl_15_rodata_D8;
        v78[1] = M2C_FIELD(temp_r31, f32 *, 0x44) * lbl_15_rodata_D8;
        v78[2] = M2C_FIELD(temp_r31, f32 *, 0x48) * lbl_15_rodata_D8;
        fn_800D335C(sp40, (void *) &lbl_80386170, 0, 0xD2U, (void *) (temp_r31 + 0x70), 0U, 0U, 1U, lbl_15_rodata_EC);
        p38[0] = M2C_FIELD(&lbl_80386170, s32 *, 0);
        p38[1] = M2C_FIELD(&lbl_80386170, s32 *, 4);
        fn_800D2698(p38, v78, 0, 0);
        M2C_FIELD(temp_r31, u8 *, 0x109) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x10A) == 1) {
        fn_8005E564((void *) M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), void **, 0x10), s32 *, 0x10), (void *) (arg0 + 0x70), 0x14);
        M2C_FIELD(temp_r31, u8 *, 0x10A) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x107) == 1) {
        if ((u8) M2C_FIELD(temp_r31, u8 *, 0x104) < 4U) {
            var_f1 = M2C_FIELD(temp_r30, f32 *, 0xDC) - lbl_15_rodata_F4;
        } else {
            var_f1 = lbl_15_rodata_F4 + M2C_FIELD(temp_r30, f32 *, 0xDC);
        }
        v6C[0] = var_f1 - M2C_FIELD(arg0, f32 *, 0x70);
        v6C[1] = M2C_FIELD(temp_r30, f32 *, 0xE0) - M2C_FIELD(arg0, f32 *, 0x74);
        v6C[2] = M2C_FIELD(temp_r30, f32 *, 0xE4) - M2C_FIELD(arg0, f32 *, 0x78);
        fn_800284DC((void *) arg0, (void *) (arg0 + 0x70), v6C, 0x79U);
        M2C_FIELD(temp_r31, u8 *, 0x107) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x108) == 1) {
        v60[0] = lbl_15_rodata_C0;
        v60[1] = lbl_15_rodata_C0;
        v60[2] = lbl_15_rodata_1B8;
        fn_800D335C(sp30, (void *) (arg0 + 0x100), (void *) arg0, 0xCFU, v60, 0U, 0U, 1U, lbl_15_rodata_EC);
        p28[0] = M2C_FIELD(arg0, s32 *, 0x100);
        p28[1] = M2C_FIELD(arg0, s32 *, 0x104);
        fn_800D2D78(p28, (void *) (arg0 + 0x70));
        fn_800D335C(sp20, (void *) (arg0 + 0x108), (void *) arg0, 0x91U, v60, 0U, 0U, 1U, lbl_15_rodata_1DC);
        p18[0] = M2C_FIELD(arg0, s32 *, 0x108);
        p18[1] = M2C_FIELD(arg0, s32 *, 0x10C);
        fn_800D2D78(p18, (void *) (arg0 + 0x70));
        M2C_FIELD(temp_r31, u8 *, 0x108) = 0U;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x108) == 2) {
        p10[0] = M2C_FIELD(arg0, s32 *, 0x100);
        p10[1] = M2C_FIELD(arg0, s32 *, 0x104);
        fn_800D22B4(p10, &lbl_15_rodata_1C0, &lbl_15_rodata_1B4, lbl_15_rodata_1B4, lbl_15_rodata_1C0);
        fn_800D31D8((void *) (arg0 + 0x100), zero, &lbl_15_rodata_130, lbl_15_rodata_130);
        p8[0] = M2C_FIELD(arg0, s32 *, 0x108);
        p8[1] = M2C_FIELD(arg0, s32 *, 0x10C);
        fn_800D22B4(p8, &lbl_15_rodata_1C0, &lbl_15_rodata_1B4, lbl_15_rodata_1B4, lbl_15_rodata_1C0);
        fn_800D31D8((void *) (arg0 + 0x108), zero, &lbl_15_rodata_130, lbl_15_rodata_130);
        M2C_FIELD(temp_r31, u8 *, 0x108) = 0U;
    }
}
