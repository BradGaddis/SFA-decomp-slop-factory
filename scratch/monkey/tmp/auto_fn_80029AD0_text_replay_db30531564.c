#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const s32 lbl_80387118;
extern const f32 lbl_8038711C;
extern f32 lbl_80387120;
extern f32 lbl_8038712C;
extern const f32 lbl_80387138;
extern const f32 lbl_8038713C;
extern const f32 lbl_80387144;
extern const f32 lbl_80387148;
extern f32 lbl_80387150;
extern f32 lbl_80387154;
extern f32 lbl_80387158;
extern const f32 lbl_80387170;
extern const f32 lbl_80387174;
extern const f32 lbl_80387178;

u32 fn_80029AD0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(u32* *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(u32* *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(u32* *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(u32* *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(M2C_UNK *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x48))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f1_2;
    u32 *temp_r3_3;
    u32 *temp_r5;
    u32 *temp_r5_2;
    u8 var_r4;
    u8 *temp_r3;
    u8 *temp_r3_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 1) {
        M2C_FIELD(arg0, s16 *, 0xCE) = (s16) (M2C_FIELD(arg0, s16 *, 0xCE) + 1);
        if ((s16) M2C_FIELD(arg0, s16 *, 0xCE) >= 2) {
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) > 1) {
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x80);
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f29 = M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) - (lbl_80387138 * lbl_80385B08 * lbl_80385B08));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xC0));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xC4));
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f1 + M2C_FIELD(arg0, f32 *, 0xC8));
        __m2c_bw1 = (fn_80020510(temp_f1, lbl_80385B08));
        temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
        ((s32)0);
        if (temp_f1_2 == lbl_8038713C) {
            fn_8015E8DC(&arg_sp40, &arg_sp50, ((s32)0));
            temp_f4 = arg_sp40 + temp_f31;
            temp_f3 = arg_sp44 + temp_f30;
            arg_sp40 = temp_f4;
            arg_sp44 = temp_f3;
            arg_sp48 += temp_f29;
            __m2c_bw2 = (fn_80061F84((u32) &arg_sp40, (u32) &arg_sp50, (u32) &arg_sp60, 0U, 1U, lbl_80387144, lbl_80387144 + temp_f1_2, temp_f3, temp_f4, ((s32)0)));
            var_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
        } else {
            var_f1_2 = lbl_80387148;
        }
        if (var_f1_2 > lbl_8038711C) {
            M2C_FIELD(arg0, f32 *, 0x80) = arg_sp74;
            M2C_FIELD(arg0, f32 *, 0x84) = arg_sp78;
            M2C_FIELD(arg0, f32 *, 0x88) = arg_sp7C;
            if (temp_f1_2 > lbl_80387120) {

            }
            fn_8015E8DC(&arg_sp50, &arg_sp50, ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp50);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp54);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp58);
            fn_8015ECBC(&arg_sp68, arg0 + 0xC0);
            fn_8015E8DC(&arg_sp50, &arg_sp68, ((s32)0));
            temp_r3 = (unsigned char *) (arg0 + 0xC0);
            fn_8015E874(temp_r3, temp_r3, &arg_sp50);
            temp_r3_2 = (unsigned char *) (arg0 + 0xC0);
            fn_8015E8DC(temp_r3_2, temp_r3_2, ((s32)0));
        }
        fn_8015D1C4();
        fn_8015D2A4((u32) (s32) (lbl_80387154 * (temp_f1_2 * lbl_80385B08)), (u32) (u64) fn_8015D974(((s32)0), ((s32)0)), ((s32)0), lbl_80387154, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D25C(arg0 + 0xE0);
    }
    if (M2C_FIELD(arg0, f32 *, 0xD0) < lbl_80387158) {
        temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x120);
        var_r4 = 0;
        if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(arg0, u32 *, 0x124))) {
            var_r4 = 1;
        }
        if (var_r4 == 0) {
            fn_800D335C((u32) &arg_sp38, arg0 + 0x120, arg0, 0x186U, 0U, 0U, 0U, 1U, lbl_8038712C);
            arg_sp30 = M2C_FIELD(arg0, u32 **, 0x120);
            arg_sp34 = M2C_FIELD(arg0, u32 *, 0x124);
            fn_800D2EF8(&arg_sp30, arg0 + 0x40);
            temp_r5 = M2C_FIELD(arg0, u32 **, 0x120);
            arg_sp28 = temp_r5;
            arg_sp2C = M2C_FIELD(arg0, u32 *, 0x124);
            fn_800D1680(&arg_sp28, 1, (s32) temp_r5);
            temp_r5_2 = M2C_FIELD(arg0, u32 **, 0x120);
            arg_sp20 = temp_r5_2;
            arg_sp24 = M2C_FIELD(arg0, u32 *, 0x124);
            fn_800D32DC(&arg_sp20, 1, (s32) temp_r5_2, ((s32)0));
        }
        fn_801FFD40(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_801FFD40(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_f2 = lbl_8038712C - fn_8015EFD0((s32) (lbl_80387170 * ((lbl_80387174 * (f32) ((s32)0)) / (f32) ((s32)0))));
        arg_sp14 = lbl_80387118;
        arg_sp14 = (s8) (lbl_80387178 * (temp_f2 * lbl_80387150));
        arg_sp10 = arg_sp14;
        arg_sp18 = M2C_FIELD(arg0, u32 **, 0x120);
        arg_sp1C = M2C_FIELD(arg0, u32 *, 0x124);
        fn_800D1834(&arg_sp18, &arg_sp10, 1);
    }
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) (M2C_FIELD(arg0, f32 *, 0xD0) - lbl_80385B08);
    var_f1 = M2C_FIELD(arg0, f32 *, 0xD0);
    ((s32)0);
    if (var_f1 == lbl_8038711C) {
        fn_80027C58(0U, arg0 + 0x80, 0xCU, 0U, (u32) (u16) M2C_FIELD(arg0, s16 *, 0xCC));
        __m2c_bw3 = (fn_8003CFD0((u32) &lbl_802B2900, arg0));
        var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    }
    return (*( u32 *)(void *)&(var_f1));
}
