#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015EB54(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_80171A34(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017FB70(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80215110;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" M2C_UNK lbl_803855B0;
extern "C" M2C_UNK lbl_803855B8;
extern "C" M2C_UNK lbl_803855C0;
extern "C" M2C_UNK lbl_803855C8;
extern "C" u32 lbl_803855D0;
extern "C" void *lbl_80385B10;
extern "C" const f32 lbl_803897A0;
extern "C" const f32 lbl_803897B8;
extern "C" const f32 lbl_803897EC;
extern "C" f32 lbl_803897F0;

extern "C" u32 fn_800EA94C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[288] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0xA0))
#define arg_sp10 (*(f32 *)(sp_frame - 0x90))
#define arg_sp14 (*(f32 *)(sp_frame - 0x8C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x88))
#define arg_sp20 (*(f32 *)(sp_frame - 0x80))
#define arg_sp24 (*(f32 *)(sp_frame - 0x7C))
#define arg_sp28 (*(f32 *)(sp_frame - 0x78))
#define arg_sp30 (*(f32 *)(sp_frame - 0x70))
#define arg_sp34 (*(f32 *)(sp_frame - 0x6C))
#define arg_sp38 (*(f32 *)(sp_frame - 0x68))
#define arg_sp3C (*(f32 *)(sp_frame - 0x64))
#define arg_sp40 (*(f32 *)(sp_frame - 0x60))
#define arg_sp44 (*(f32 *)(sp_frame - 0x5C))
#define arg_sp48 (*(f32 *)(sp_frame - 0x58))
#define arg_sp50 (*(f32 *)(sp_frame - 0x50))
#define arg_sp54 (*(f32 *)(sp_frame - 0x4C))
#define arg_sp58 (*(f32 *)(sp_frame - 0x48))
#define arg_sp5C (*(f32 *)(sp_frame - 0x44))
#define arg_sp60 (*(f32 *)(sp_frame - 0x40))
#define arg_sp64 (*(f32 *)(sp_frame - 0x3C))
#define arg_sp68 (*(f32 *)(sp_frame - 0x38))
#define arg_sp70 (*(f32 *)(sp_frame - 0x30))
#define arg_sp74 (*(f32 *)(sp_frame - 0x2C))
#define arg_sp78 (*(f32 *)(sp_frame - 0x28))
#define arg_sp7C (*(f32 *)(sp_frame - 0x24))
#define arg_sp80 (*(f32 *)(sp_frame - 0x20))
#define arg_sp84 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp88 (*(f32 *)(sp_frame - 0x18))
#define arg_sp90 (*(f32 *)(sp_frame - 0x10))
#define arg_sp94 (*(f32 *)(sp_frame - 0xC))
#define arg_sp98 (*(f32 *)(sp_frame - 0x8))
#define arg_sp9C (*(f32 *)(sp_frame - 0x4))
#define arg_spA0 (*(f32 *)(sp_frame + 0x0))
#define arg_spA4 (*(f32 *)(sp_frame + 0x4))
#define arg_spB0 (*(f32 *)(sp_frame + 0x10))
#define arg_spB4 (*(f32 *)(sp_frame + 0x14))
#define arg_spB8 (*(f32 *)(sp_frame + 0x18))
#define arg_spC0 (*(f32 *)(sp_frame + 0x20))
#define arg_spC4 (*(f32 *)(sp_frame + 0x24))
#define arg_spC8 (*(f32 *)(sp_frame + 0x28))
#define arg_spCC (*(f32 *)(sp_frame + 0x2C))
#define arg_spD0 (*(f32 *)(sp_frame + 0x30))
#define arg_spD4 (*(f32 *)(sp_frame + 0x34))
#define arg_spE0 (*(f32 *)(sp_frame + 0x40))
#define arg_spE4 (*(f32 *)(sp_frame + 0x44))
#define arg_spE8 (*(f32 *)(sp_frame + 0x48))
#define arg_spF0 (*(f32 *)(sp_frame + 0x50))
#define arg_spF4 (*(f32 *)(sp_frame + 0x54))
#define arg_spF8 (*(f32 *)(sp_frame + 0x58))
#define arg_spFC (*(f32 *)(sp_frame + 0x5C))
#define arg_sp100 (*(f32 *)(sp_frame + 0x60))
#define arg_sp104 (*(f32 *)(sp_frame + 0x64))
#define arg_sp110 (*(f32 *)(sp_frame + 0x70))
#define arg_sp114 (*(f32 *)(sp_frame + 0x74))
#define arg_sp118 (*(f32 *)(sp_frame + 0x78))
#define arg_sp120 (*(f32 *)(sp_frame + 0x80))
#define arg_sp124 (*(f32 *)(sp_frame + 0x84))
#define arg_sp128 (*(f32 *)(sp_frame + 0x88))
#define arg_sp12C (*(f32 *)(sp_frame + 0x8C))
#define arg_sp130 (*(f32 *)(sp_frame + 0x90))
#define arg_sp134 (*(f32 *)(sp_frame + 0x94))
#define arg_sp140 (*(s32 *)(sp_frame + 0xA0))
#define arg_sp144 (*(s32 *)(sp_frame + 0xA4))
#define arg_sp148 (*(s32 *)(sp_frame + 0xA8))
#define arg_sp14C (*(s32 *)(sp_frame + 0xAC))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f5_5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r5_2;
    u32 temp_r30;
    u32 var_r3;

    var_r3 = arg0;
    if ((void *) lbl_80385B10 == NULL) {
        goto block_18;
    }
  temp_f29 = M2C_FIELD(lbl_80385B10, f32 *, 0x70);
     temp_f31 = M2C_FIELD(lbl_80385B10, f32 *, 0x6C);
    temp_f30 = M2C_FIELD(lbl_80385B10, f32 *, 0x74) + temp_f31;
    temp_f28 = M2C_FIELD(lbl_80385B10, f32 *, 0x78) + temp_f29;
    arg_sp10 = M2C_FIELD(&lbl_80215110, f32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_80215110, f32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_80215110, f32 *, 8);
    arg_sp10 = M2C_FIELD(var_r3, f32 *, 8);
    arg_sp14 = M2C_FIELD(var_r3, f32 *, 0xC);
    arg_sp18 = M2C_FIELD(var_r3, f32 *, 0x10);
    fn_8015D1C4();
    fn_8015EB54((u32) &arg_sp10, (u32) &arg_sp10, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
  temp_f27 = M2C_FIELD(var_r3, f32 *, 4) / M2C_FIELD(var_r3, f32 *, 0);
     temp_f5 = M2C_FIELD(var_r3, f32 *, 0x40);
    arg_sp30 = temp_f5;
    temp_f4 = M2C_FIELD(var_r3, f32 *, 0x44);
    arg_sp34 = temp_f4;
    temp_f3 = M2C_FIELD(var_r3, f32 *, 0x48);
    temp_r30 = (u32) ((1 - M2C_FIELD(&lbl_802A2B60, u8 *, 0x153)) | (M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) - 1)) >> 0x1FU;
    arg_sp38 = temp_f3;
    temp_f0 = M2C_FIELD(var_r3, f32 *, 0x4C);
    temp_f2 = temp_f0 * farg0;
    arg_sp3C = temp_f0;
    arg_sp3C = temp_f2;
    arg_sp50 = M2C_FIELD(var_r3, f32 *, 0x20);
    arg_sp54 = M2C_FIELD(var_r3, f32 *, 0x24);
    arg_sp58 = M2C_FIELD(var_r3, f32 *, 0x28);
    temp_f1 = M2C_FIELD(var_r3, f32 *, 0x2C);
    arg_sp5C = temp_f1;
    arg_sp70 = temp_f5;
    arg_sp5C = temp_f1 * farg0;
    arg_sp74 = temp_f4;
    arg_sp78 = temp_f3;
    arg_sp7C = temp_f2;
    if ((u32) lbl_803855D0 == 0U) {
        goto block_17;
    }
    temp_r28 = temp_r30 * 4;
    if ((s32) *((u8 *)&temp_r28 + lbl_803855C0) == 0) {
        goto block_4;
    }
    arg_sp3C = lbl_803897B8;
    arg_sp7C = lbl_803897B8;
    temp_r5 = *((u8 *)&temp_r28 + lbl_803855C8);
    temp_f7 = temp_f27 * (f32) *((u8 *)&lbl_803855C0 + temp_r28) * fn_8015F068(0x2000);
    arg_sp14C = temp_r5 ^ 0x80000000;
    arg_sp148 = 0x43300000;
  arg_sp28 = lbl_803897A0;
     temp_f30_2 = lbl_803897EC * (f32) temp_r5;
    temp_f28_2 = (temp_f7 * M2C_FIELD(var_r3, f32 *, 4)) / M2C_FIELD(var_r3, f32 *, 0);
    arg_sp48 = lbl_803897A0;
    arg_sp68 = lbl_803897A0;
    temp_f2_2 = arg_sp10 - temp_f28_2;
    temp_f4_2 = arg_sp14 - temp_f28_2;
    temp_f29_2 = (f32) temp_r5;
    arg_sp60 = temp_f2_2;
    arg_sp64 = temp_f4_2;
    arg_sp40 = temp_f2_2 - temp_f30_2;
    arg_sp20 = temp_f2_2 - temp_f29_2;
    arg_sp24 = temp_f4_2 - temp_f29_2;
    arg_sp44 = temp_f4_2 - temp_f30_2;
    fn_8017FB70((s32) &arg_sp20, 3, 0x02000100);
    temp_f5_2 = arg_sp10 + temp_f28_2;
    temp_f6 = arg_sp14 + temp_f28_2;
    arg_sp28 = lbl_803897A0;
    arg_sp48 = lbl_803897A0;
    arg_sp60 = temp_f5_2;
    arg_sp20 = temp_f29_2 + temp_f5_2;
    arg_sp24 = temp_f29_2 + temp_f6;
    arg_sp40 = temp_f30_2 + temp_f5_2;
    arg_sp44 = temp_f30_2 + temp_f6;
    arg_sp64 = temp_f6;
    arg_sp68 = lbl_803897A0;
    fn_8017FB70((s32) &arg_sp20, 3, 0x02000100);
    temp_f5_3 = arg_sp10 - temp_f28_2;
    temp_f6_2 = arg_sp14 + temp_f28_2;
    arg_sp28 = lbl_803897A0;
    arg_sp48 = lbl_803897A0;
    arg_sp60 = temp_f5_3;
    arg_sp20 = temp_f5_3 - temp_f29_2;
    arg_sp24 = temp_f29_2 + temp_f6_2;
    arg_sp40 = temp_f5_3 - temp_f30_2;
    arg_sp44 = temp_f30_2 + temp_f6_2;
    arg_sp64 = temp_f6_2;
    arg_sp68 = lbl_803897A0;
    fn_8017FB70((s32) &arg_sp20, 3, 0x02000100);
    temp_f5_4 = arg_sp10 + temp_f28_2;
    temp_f6_3 = arg_sp14 - temp_f28_2;
    arg_sp28 = lbl_803897A0;
    arg_sp48 = lbl_803897A0;
    arg_sp60 = temp_f5_4;
    arg_sp20 = temp_f29_2 + temp_f5_4;
    arg_sp24 = temp_f6_3 - temp_f29_2;
    arg_sp40 = temp_f30_2 + temp_f5_4;
    arg_sp44 = temp_f6_3 - temp_f30_2;
    arg_sp64 = temp_f6_3;
    arg_sp68 = lbl_803897A0;
    fn_8017FB70((s32) &arg_sp20, 3, 0x02000100);
    goto block_17;
block_4:
    temp_f26 = arg_sp10 - temp_f31;
    temp_f24 = arg_sp14 - temp_f29;
    temp_f25 = temp_f30 - arg_sp10;
    temp_f23 = temp_f28 - arg_sp14;
    if (!(temp_f26 < temp_f24)) {
        goto block_6;
    }
    arg_sp20 = temp_f31;
    arg_sp24 = arg_sp14 - temp_f26;
    arg_sp28 = lbl_803897A0;
    goto block_7;
block_6:
    arg_sp24 = temp_f29;
    arg_sp20 = arg_sp10 - temp_f24;
    arg_sp28 = lbl_803897A0;
block_7:
    arg_sp40 = arg_sp10;
    arg_sp44 = arg_sp14;
    arg_sp48 = lbl_803897A0;
    if (!(temp_f25 < temp_f23)) {
        goto block_9;
    }
    arg_sp60 = temp_f30;
    arg_sp68 = lbl_803897A0;
    arg_sp64 = arg_sp14 + temp_f25;
    goto block_10;
block_9:
    arg_sp64 = temp_f28;
    arg_sp68 = lbl_803897A0;
    arg_sp60 = arg_sp10 + temp_f23;
block_10:
    fn_8017FB70((s32) &arg_sp20, 3, 0x02000100);
    if (!(temp_f26 < temp_f23)) {
        goto block_12;
    }
    arg_sp20 = temp_f31;
    arg_sp28 = lbl_803897A0;
    arg_sp24 = arg_sp14 + temp_f26;
    goto block_13;
block_12:
    arg_sp24 = temp_f28;
    arg_sp28 = lbl_803897A0;
    arg_sp20 = arg_sp10 - temp_f23;
block_13:
    arg_sp40 = arg_sp10;
    arg_sp44 = arg_sp14;
    arg_sp48 = lbl_803897A0;
    if (!(temp_f25 < temp_f24)) {
        goto block_15;
    }
    arg_sp60 = temp_f30;
    arg_sp68 = lbl_803897A0;
    arg_sp64 = arg_sp14 - temp_f25;
    goto block_16;
block_15:
    arg_sp64 = temp_f29;
    arg_sp68 = lbl_803897A0;
    arg_sp60 = arg_sp10 + temp_f24;
block_16:
    fn_8017FB70((s32) &arg_sp20, 3, 0x02000100);
block_17:
    arg_spA0 = lbl_803897B8;
    arg_spA4 = lbl_803897B8;
    arg_spD0 = lbl_803897B8;
    arg_spD4 = lbl_803897F0;
    arg_sp100 = lbl_803897F0;
    arg_sp104 = lbl_803897B8;
    arg_sp130 = lbl_803897F0;
    arg_sp134 = lbl_803897F0;
    temp_f8 = M2C_FIELD(var_r3, f32 *, 0x30);
    arg_sp90 = temp_f8;
    temp_f7_2 = M2C_FIELD(var_r3, f32 *, 0x34);
    arg_sp94 = temp_f7_2;
    temp_f6_4 = M2C_FIELD(var_r3, f32 *, 0x38);
    arg_sp98 = temp_f6_4;
    temp_f0_2 = M2C_FIELD(var_r3, f32 *, 0x3C);
    temp_f5_5 = temp_f0_2 * farg0;
    arg_sp9C = temp_f0_2;
    arg_sp9C = temp_f5_5;
    temp_f4_3 = M2C_FIELD(var_r3, f32 *, 0x20);
    arg_spC0 = temp_f4_3;
    temp_f3_2 = M2C_FIELD(var_r3, f32 *, 0x24);
    arg_spC4 = temp_f3_2;
    temp_f2_3 = M2C_FIELD(var_r3, f32 *, 0x28);
    arg_spC8 = temp_f2_3;
    temp_f1_2 = M2C_FIELD(var_r3, f32 *, 0x2C);
    temp_f0_3 = temp_f1_2 * farg0;
    arg_spCC = temp_f1_2;
    arg_spF0 = temp_f4_3;
    arg_spCC = temp_f0_3;
    arg_spF4 = temp_f3_2;
    arg_spF8 = temp_f2_3;
    arg_spFC = temp_f0_3;
    arg_sp120 = temp_f8;
    arg_sp124 = temp_f7_2;
    arg_sp128 = temp_f6_4;
    arg_sp12C = temp_f5_5;
    temp_r28_2 = temp_r30 * 4;
    temp_r5_2 = *((u8 *)&lbl_803855B8 + temp_r28_2);
    temp_f23_2 = ((temp_f27 * (f32) (*((u8 *)&lbl_803855B0 + temp_r28_2) - temp_r5_2)) + (f32) temp_r5_2) * fn_8015F068(0x2000);
    temp_f1_3 = fn_8015F068(0x2000);
    temp_r3 = *((u8 *)&temp_r28_2 + lbl_803855B8);
    arg_sp144 = temp_r3 ^ 0x80000000;
    arg_sp140 = 0x43300000;
    arg_sp80 = arg_sp10 - temp_f23_2;
    arg_sp84 = arg_sp14 - temp_f23_2;
    arg_sp88 = lbl_803897A0;
    arg_spB8 = lbl_803897A0;
    temp_f24_2 = temp_f27 * (f32) temp_r3 * temp_f1_3;
    arg_spE8 = lbl_803897A0;
    arg_sp110 = arg_sp10 + temp_f23_2;
    arg_sp114 = arg_sp14 + temp_f23_2;
    arg_spB0 = arg_sp10 - temp_f24_2;
    arg_spB4 = arg_sp14 + temp_f24_2;
    arg_spE0 = arg_sp10 + temp_f24_2;
    arg_spE4 = arg_sp14 - temp_f24_2;
    arg_sp118 = lbl_803897A0;
    fn_80171A34((u32) &arg_sp80, 4U, 0x100006C5U, 0x02000004U);
    arg_sp88 = lbl_803897A0;
    arg_sp80 = arg_sp10 - temp_f23_2;
    arg_sp84 = arg_sp14 + temp_f23_2;
    arg_spB0 = arg_sp10 - temp_f24_2;
    arg_spB4 = arg_sp14 - temp_f24_2;
    arg_spB8 = lbl_803897A0;
    arg_spE0 = arg_sp10 + temp_f24_2;
    arg_spE4 = arg_sp14 + temp_f24_2;
    arg_spE8 = lbl_803897A0;
    arg_sp110 = arg_sp10 + temp_f23_2;
    arg_sp114 = arg_sp14 - temp_f23_2;
    arg_sp118 = lbl_803897A0;
    /* add `extern f32 fn_80171A34(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80171A34((u32) &arg_sp80, 4U, 0x100006C5U, 0x02000004U);
block_18:
    return var_r3;
}
