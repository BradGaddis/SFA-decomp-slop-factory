#include "types.h"

extern M2C_UNK fn_11_3E51C();                        /* extern */
extern M2C_UNK fn_11_3E554(); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_7FC;
__declspec(section ".data") extern f32 lbl_11_rodata_828;
__declspec(section ".data") extern f32 lbl_11_rodata_834;
__declspec(section ".data") extern f32 lbl_11_rodata_838;
__declspec(section ".data") extern f32 lbl_11_rodata_83C;
__declspec(section ".data") extern f32 lbl_11_rodata_840;
__declspec(section ".data") extern f32 lbl_11_rodata_844;
__declspec(section ".data") extern f32 lbl_11_rodata_848;
__declspec(section ".data") extern f32 lbl_11_rodata_84C;
__declspec(section ".data") extern f32 lbl_11_rodata_850;
__declspec(section ".data") extern f32 lbl_11_rodata_854;
extern M2C_UNK lbl_802A2B50;

void fn_11_8868(u8 *arg0, s32 arg2) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __attribute__((aligned(16))) __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    u8 sp_frame[672] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x20))
#define arg_sp50 (*(s32 *)(sp_frame + 0x20))
#define arg_sp60 (*(f32 *)(sp_frame + 0x30))
#define arg_sp64 (*(f32 *)(sp_frame + 0x34))
#define arg_sp68 (*(f32 *)(sp_frame + 0x38))
#define arg_sp70 (*(s32 *)(sp_frame + 0x40))
#define arg_sp74 (*(s32 *)(sp_frame + 0x44))
#define arg_sp78 (*(s32 *)(sp_frame + 0x48))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_spC0 (*(s32 *)(sp_frame + 0x90))
#define arg_spD0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xA8))
#define arg_spE0 (*(s32 *)(sp_frame + 0xB0))
#define arg_spE4 (*(s32 *)(sp_frame + 0xB4))
#define arg_spE8 (*(s32 *)(sp_frame + 0xB8))
#define arg_spF0 (*(M2C_UNK *)(sp_frame + 0xC0))
#define arg_sp130 (*(s32 *)(sp_frame + 0x100))
#define arg_sp140 (*(f32 *)(sp_frame + 0x110))
#define arg_sp144 (*(f32 *)(sp_frame + 0x114))
#define arg_sp148 (*(f32 *)(sp_frame + 0x118))
#define arg_sp150 (*(s32 *)(sp_frame + 0x120))
#define arg_sp154 (*(s32 *)(sp_frame + 0x124))
#define arg_sp158 (*(s32 *)(sp_frame + 0x128))
#define arg_sp160 (*(M2C_UNK *)(sp_frame + 0x130))
#define arg_sp1A0 (*(s32 *)(sp_frame + 0x170))
#define arg_sp1B0 (*(f32 *)(sp_frame + 0x180))
#define arg_sp1B4 (*(f32 *)(sp_frame + 0x184))
#define arg_sp1B8 (*(f32 *)(sp_frame + 0x188))
#define arg_sp1C0 (*(s32 *)(sp_frame + 0x190))
#define arg_sp1C4 (*(s32 *)(sp_frame + 0x194))
#define arg_sp1C8 (*(s32 *)(sp_frame + 0x198))
#define arg_sp1D0 (*(M2C_UNK *)(sp_frame + 0x1A0))
#define arg_sp210 (*(s32 *)(sp_frame + 0x1E0))
#define arg_sp220 (*(f32 *)(sp_frame + 0x1F0))
#define arg_sp224 (*(f32 *)(sp_frame + 0x1F4))
#define arg_sp228 (*(f32 *)(sp_frame + 0x1F8))
#define arg_sp230 (*(s32 *)(sp_frame + 0x200))
#define arg_sp234 (*(s32 *)(sp_frame + 0x204))
#define arg_sp238 (*(s32 *)(sp_frame + 0x208))
#define arg_sp240 (*(M2C_UNK *)(sp_frame + 0x210))
#define arg_sp280 (*(s32 *)(sp_frame + 0x250))
#define arg_sp290 (*(f32 *)(sp_frame + 0x260))
#define arg_sp294 (*(f32 *)(sp_frame + 0x264))
#define arg_sp298 (*(f32 *)(sp_frame + 0x268))
#define arg_sp2A0 (*(s32 *)(sp_frame + 0x270))
#define arg_sp2A4 (*(s32 *)(sp_frame + 0x274))
#define arg_sp2A8 (*(s32 *)(sp_frame + 0x278))
#define arg_sp2B0 (*(M2C_UNK *)(sp_frame + 0x280))

    f32 temp_f1;
    s32 *var_r28;
    s32 *var_r29;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r27_3;
    u32 temp_ret;
    u32 temp_ret_2;

    fn_80070C78(arg0 + 0x80, (s32) &lbl_11_rodata_828, arg2);
    __m2c_bw1 = (fn_80070B80());
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(temp_f1 <= lbl_11_rodata_7FC)) {
        arg_sp50 = 0x68A;
        arg_spC0 = 0x68B;
        arg_sp130 = 0x68C;
        arg_sp1A0 = 0x68D;
        arg_sp210 = 0x68E;
        arg_sp280 = 0x690;
        fn_11_3E554(arg0, 0x68E, 0x68D, 0x68C, 0x68B);
        arg_sp60 = lbl_11_rodata_7FC;
        arg_sp64 = lbl_11_rodata_7FC;
        arg_sp68 = lbl_11_rodata_7FC;
        arg_spD0 = lbl_11_rodata_834;
        arg_spD4 = lbl_11_rodata_838;
        arg_spD8 = lbl_11_rodata_83C;
        arg_sp140 = lbl_11_rodata_840;
        arg_sp144 = lbl_11_rodata_838;
        arg_sp148 = lbl_11_rodata_83C;
        arg_sp1B0 = lbl_11_rodata_844;
        arg_sp1B4 = lbl_11_rodata_848;
        arg_sp1B8 = lbl_11_rodata_84C;
        arg_sp220 = lbl_11_rodata_850;
        arg_sp224 = lbl_11_rodata_848;
        arg_sp228 = lbl_11_rodata_84C;
        arg_sp290 = lbl_11_rodata_7FC;
        arg_sp294 = lbl_11_rodata_828;
        arg_sp298 = lbl_11_rodata_854;
        arg_sp70 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp74 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp78 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_spE0 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_spE4 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_spE8 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp150 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp154 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp158 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp1C0 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp1C4 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp1C8 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp230 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp234 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp238 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp2A0 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp2A4 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp2A8 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        fn_800159AC(&arg_sp10, arg0 + 0x40);
        var_r28 = &arg_sp50;
        var_r27 = 0;
        var_r29 = var_r28;
        do {
            fn_8015D1C4();
            fn_8015D840();
            temp_ret = fn_8015D484(M2C_FIELD(var_r29, u32 *, 0x24));
            temp_ret_2 = fn_8015D2A4(M2C_FIELD(var_r29, u32 *, 0x20), (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)));
            fn_8015D660(M2C_FIELD(var_r29, u32 *, 0x28), (u32) (u64) temp_ret_2, (*( f32 *)(void *)&(temp_ret_2)));
            fn_8015D25C(var_r29 + 0x30);
            var_r27 += 1;
            var_r29 += 0x70;
        } while (var_r27 < 6);
        __m2c_bw6 = (fn_800148BC());
        __m2c_bw5 = (fn_800148BC((*( f32 *)(void *)&__m2c_bw6)));
        __m2c_bw4 = (fn_800148BC((*( f32 *)(void *)&__m2c_bw5)));
        __m2c_bw3 = (fn_800148BC((*( f32 *)(void *)&__m2c_bw4)));
        __m2c_bw2 = (fn_800148BC((*( f32 *)(void *)&__m2c_bw3)));
        fn_800148BC((*( f32 *)(void *)&__m2c_bw2));
        if (lbl_11_rodata_828 == temp_f1) {
            var_r27_2 = 0;
            do {
                fn_8015D214((s32) (var_r28 + 0x30));
                fn_80162108();
                var_r27_2 += 1;
                var_r28 += 0x70;
            } while (var_r27_2 < 6);
        } else {
            var_r27_3 = 0;
            do {
                fn_8015D214((s32) (var_r28 + 0x30));
                fn_801621B0(*var_r28);
                var_r27_3 += 1;
                var_r28 += 0x70;
            } while (var_r27_3 < 6);
        }
        fn_11_3E51C(arg0);
    }
}
