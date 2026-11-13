#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015EB54(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017FB70(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8021511C;
extern "C" f32 lbl_803855D4;
extern "C" u32 lbl_80385B10;
extern "C" const f32 lbl_803897A0;
extern "C" f32 lbl_803897B8;
extern "C" const f32 lbl_803897C8;
extern "C" f32 lbl_803897DC;
extern "C" const f32 lbl_803897E4;
extern "C" const f32 lbl_803897E8;

extern "C" void fn_800EA6A0(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u8 sp_frame[164] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(f32 *)(sp_frame - 0x20))
#define arg_sp14 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x18))
#define arg_sp20 (*(f32 *)(sp_frame - 0x10))
#define arg_sp24 (*(f32 *)(sp_frame - 0xC))
#define arg_sp28 (*(f32 *)(sp_frame - 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x0))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(f32 *)(sp_frame + 0x8))
#define arg_sp3C (*(f32 *)(sp_frame + 0xC))
#define arg_sp40 (*(f32 *)(sp_frame + 0x10))
#define arg_sp44 (*(f32 *)(sp_frame + 0x14))
#define arg_sp48 (*(f32 *)(sp_frame + 0x18))
#define arg_sp50 (*(f32 *)(sp_frame + 0x20))
#define arg_sp54 (*(f32 *)(sp_frame + 0x24))
#define arg_sp58 (*(f32 *)(sp_frame + 0x28))
#define arg_sp5C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x30))
#define arg_sp64 (*(f32 *)(sp_frame + 0x34))
#define arg_sp68 (*(f32 *)(sp_frame + 0x38))
#define arg_sp70 (*(f32 *)(sp_frame + 0x40))
#define arg_sp74 (*(f32 *)(sp_frame + 0x44))
#define arg_sp78 (*(f32 *)(sp_frame + 0x48))
#define arg_sp7C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x50))
#define arg_sp84 (*(f32 *)(sp_frame + 0x54))
#define arg_sp88 (*(f32 *)(sp_frame + 0x58))
#define arg_sp90 (*(f32 *)(sp_frame + 0x60))
#define arg_sp94 (*(f32 *)(sp_frame + 0x64))
#define arg_sp98 (*(f32 *)(sp_frame + 0x68))
#define arg_sp9C (*(f32 *)(sp_frame + 0x6C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x70))
#define arg_spA4 (*(f32 *)(sp_frame + 0x74))
#define arg_spA8 (*(f32 *)(sp_frame + 0x78))
#define arg_spB0 (*(f32 *)(sp_frame + 0x80))
#define arg_spB4 (*(f32 *)(sp_frame + 0x84))
#define arg_spB8 (*(f32 *)(sp_frame + 0x88))
#define arg_spBC (*(f32 *)(sp_frame + 0x8C))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f1;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f27;
    s32 var_r30;

    if ((u32) lbl_80385B10 == 0U) {
        goto block_10;
    }
    arg_sp10 = M2C_FIELD(&lbl_8021511C, f32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_8021511C, f32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_8021511C, f32 *, 8);
    arg_sp10 = M2C_FIELD(arg0, f32 *, 8);
    arg_sp14 = M2C_FIELD(arg0, f32 *, 0xC);
    arg_sp18 = M2C_FIELD(arg0, f32 *, 0x10);
    fn_8015D1C4();
    fn_8015EB54((u32) &arg_sp10, (u32) &arg_sp10, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x20);
    var_r30 = 0;
    temp_f27 = lbl_803897E4;
    arg_sp30 = temp_f3;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x24);
    temp_f29 = lbl_803897C8;
    arg_sp34 = temp_f2;
    temp_f30 = lbl_803897B8;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x28);
    temp_f31 = lbl_803897DC;
    arg_sp38 = temp_f1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x2C);
    arg_sp3C = temp_f0;
    arg_sp50 = temp_f3;
    arg_sp54 = temp_f2;
    arg_sp58 = temp_f1;
    arg_sp5C = temp_f0;
    arg_sp70 = temp_f3;
    arg_sp74 = temp_f2;
    arg_sp78 = temp_f1;
    arg_sp7C = temp_f0;
    arg_sp90 = temp_f3;
    arg_sp94 = temp_f2;
    arg_sp98 = temp_f1;
    arg_sp9C = temp_f0;
    arg_spB0 = temp_f3;
    arg_spB4 = temp_f2;
    arg_spB8 = temp_f1;
    arg_spBC = temp_f0;
loop_2:
    var_f1 = ((temp_f27 * M2C_FIELD(arg0, f32 *, 4)) / M2C_FIELD(arg0, f32 *, 0)) - ((f32) var_r30 / temp_f29);
    if (!(var_f1 < temp_f30)) {
        goto block_4;
    }
    var_f1 = temp_f30;
    goto block_6;
block_4:
    if (!(var_f1 > lbl_803897A0)) {
        goto block_6;
    }
    var_f1 = lbl_803897A0;
block_6:
    temp_f5 = lbl_803855D4 * temp_f31 * var_f1;
    if (arg1 == 0) {
        goto block_8;
    }
    temp_f0_2 = lbl_803897E8 * temp_f5;
    arg_sp24 = arg_sp14;
    temp_f5_2 = arg_sp10 - temp_f0_2;
    arg_sp28 = lbl_803897A0;
    arg_sp20 = temp_f5_2;
    arg_sp40 = arg_sp10;
    arg_sp44 = arg_sp14 + temp_f0_2;
    arg_sp48 = lbl_803897A0;
    arg_sp60 = arg_sp10 + temp_f0_2;
    arg_sp64 = arg_sp14;
    arg_sp68 = lbl_803897A0;
    arg_sp80 = arg_sp10;
    arg_sp84 = arg_sp14 - temp_f0_2;
    arg_sp88 = lbl_803897A0;
    arg_spA0 = temp_f5_2;
    arg_spA4 = arg_sp14;
    arg_spA8 = lbl_803897A0;
    goto block_9;
block_8:
    temp_f4 = arg_sp10 - temp_f5;
    temp_f3_2 = arg_sp14 + temp_f5;
    temp_f1_2 = arg_sp10 + temp_f5;
    arg_sp28 = lbl_803897A0;
    temp_f0_3 = arg_sp14 - temp_f5;
    arg_sp20 = temp_f4;
    arg_sp24 = temp_f3_2;
    arg_sp40 = temp_f1_2;
    arg_sp44 = temp_f3_2;
    arg_sp48 = lbl_803897A0;
    arg_sp60 = temp_f1_2;
    arg_sp64 = temp_f0_3;
    arg_sp68 = lbl_803897A0;
    arg_sp80 = temp_f4;
    arg_sp84 = temp_f0_3;
    arg_sp88 = lbl_803897A0;
    arg_spA0 = temp_f4;
    arg_spA4 = temp_f3_2;
    arg_spA8 = lbl_803897A0;
block_9:
    fn_8017FB70((s32) &arg_sp20, 5, 0);
    var_r30 += 1;
    if (var_r30 < 5) {
        goto loop_2;
    }
block_10:
    return;
}
