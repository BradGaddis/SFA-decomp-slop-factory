#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 lbl_80386000;
extern s32 lbl_80386004;
extern u8 *lbl_80386018;
extern const f32 lbl_80388BC0;
extern f32 lbl_80388BC8;
extern f32 lbl_80388BD0;
extern f32 lbl_80388BE0;
extern const f32 lbl_80388BE4;
extern f32 lbl_80388BF0;
extern const f32 lbl_80388BF4;
extern const f32 lbl_80388BF8;
extern const f32 lbl_80388BFC;
extern f32 lbl_80388C08;
extern f32 lbl_80388C0C;

u32 fn_800A3098(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u8 sp_frame[72] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))

    f32 var_f1;
    s32 temp_r29;
    s32 var_r29;
    u32 var_r30;
    u8 *temp_r31;

    var_r30 = arg0;
    M2C_FIELD((lbl_80386018 + (arg1 * 4)), s32 *, 0xC0) = 1;
    fn_8008C92C(var_r30 + 0x80, (u32) &arg_sp60, (u32) &arg_sp40, (u32) &arg_sp30, var_r30, 0x40U, 0U, farg0, farg1, farg2, farg3, farg4, farg5, ((s32)0));
    var_f1 = -(((arg_sp38 + (arg_sp30 + arg_sp34)) * lbl_80388BD0) - (arg_sp68 + (arg_sp60 + arg_sp64))) / lbl_80388BE0;
    if (!(var_f1 < lbl_80388BC0)) {
        goto block_2;
    }
    *((s32 *) &var_f1) = lbl_80388BC0;
block_2:
    M2C_FIELD(lbl_80386018, f32 *, 0x44) = var_f1;
    fn_8015D1C4();
    fn_8017703C(lbl_80388BC8, lbl_80388BC8, (f32) lbl_80386000 - lbl_80388BE4, (f32) lbl_80386004 - lbl_80388BE4, lbl_80388BC0, lbl_80388BC8);
    fn_8018079C(lbl_80388C08, lbl_80388C0C, lbl_80388C08, lbl_80388C0C, lbl_80388BC8, lbl_80388BF0);
    temp_r29 = arg1 * 0xC;
    M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x90) = (f32) M2C_FIELD(var_r30, f32 *, 0x80);
    M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x94) = (f32) (lbl_80388BF4 + M2C_FIELD(var_r30, f32 *, 0x84));
    if (M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x94)) M2C_FIELD((lbl_80386018 + temp_r29), f32 *, 0x98) = (f32) M2C_FIELD(var_r30, f32 *, 0x88);
    arg_sp50 = -((lbl_80388BF8 * arg_sp40) - M2C_FIELD(var_r30, f32 *, 0x80));
    arg_sp54 = -((lbl_80388BF8 * arg_sp44) - (lbl_80388BF4 + M2C_FIELD(var_r30, f32 *, 0x84)));
    arg_sp58 = -((lbl_80388BF8 * arg_sp48) - M2C_FIELD(var_r30, f32 *, 0x88));
    fn_801969D8((s32) arg1);
    fn_80196A5C((s32) arg1, (s32) (u32) (u64) fn_80196B20((s32) arg1, arg1 + 0x10100010), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (!((f32) fabs(arg_sp40) < lbl_80388BFC)) {
        goto block_5;
    }
    if (!((f32) fabs(arg_sp48) < lbl_80388BFC)) {
        goto block_5;
    }
    fn_801800C4((u32) &arg_sp50, (u32) (lbl_80386018 + (temp_r29 + 0x90)), (u32) (lbl_80386018 + 0x80));
    fn_80196A1C((s32) arg1, (s32) &arg_sp50, (s32) (lbl_80386018 + (temp_r29 + 0x90)), (s32) (lbl_80386018 + 0x80));
    goto block_6;
block_5:
    fn_801800C4((u32) &arg_sp50, (u32) (lbl_80386018 + (temp_r29 + 0x90)), (u32) (lbl_80386018 + 0x70));
    fn_80196A1C((s32) arg1, (s32) &arg_sp50, (s32) (lbl_80386018 + (temp_r29 + 0x90)), (s32) (lbl_80386018 + 0x70));
block_6:
    fn_8015D214(var_r30 + 0x40);
    arg_sp20 = M2C_FIELD(lbl_80386018, s32 *, 0x40);
    arg_sp24 = M2C_FIELD(lbl_80386018, f32 *, 0x44);
    arg_sp28 = M2C_FIELD(lbl_80386018, s32 *, 0x48);
    arg_sp2C = M2C_FIELD(lbl_80386018, s32 *, 0x4C);
    fn_80162378(M2C_FIELD(var_r30, void **, 0xA8), &arg_sp20);
    var_r29 = 0;
loop_7:
    temp_r31 = M2C_FIELD(var_r30, void **, 0x168);
    if ((int) (void *) M2C_FIELD((u32) temp_r31, void **, 0x68) <= 0) {
        goto block_9;
    }
    fn_8015D214((s32) temp_r31);
    arg_sp10 = M2C_FIELD(lbl_80386018, s32 *, 0x40);
    arg_sp14 = M2C_FIELD(lbl_80386018, f32 *, 0x44);
    arg_sp18 = M2C_FIELD(lbl_80386018, s32 *, 0x48);
    arg_sp1C = M2C_FIELD(lbl_80386018, s32 *, 0x4C);
    fn_80162378(M2C_FIELD(temp_r31, void **, 0x68), &arg_sp10);
block_9:
    var_r29 += 1;
    var_r30 += 4;
    if (var_r29 < 0xC) {
        goto loop_7;
    }
    return 1U;
}
