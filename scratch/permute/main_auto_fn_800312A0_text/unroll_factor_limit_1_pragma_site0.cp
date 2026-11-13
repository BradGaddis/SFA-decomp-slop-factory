#pragma ppc_unroll_factor_limit 1
#include "types.h"




extern "C" M2C_UNK M2C_BITS_F32(M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80066520(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D214(void *);
extern "C" M2C_UNK fn_8015DE64(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015E8A8(void *, void *, void *);
extern "C" M2C_UNK fn_8015E8DC(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_8015EA1C(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_800312A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(f32 *)(sp_frame - 0x20))
#define arg_sp14 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x18))
#define arg_sp20 (*(f32 *)(sp_frame - 0x10))
#define arg_sp24 (*(f32 *)(sp_frame - 0xC))
#define arg_sp28 (*(f32 *)(sp_frame - 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp60 (*(u32* *)(sp_frame + 0x30))

    f32 temp_f1;
    u32 *temp_r7;

    temp_r7 = M2C_FIELD(arg0, u32 **, 0);
    if (temp_r7 == NULL) {
        goto block_3;
    }
    if ((u32) *temp_r7 != (u32) M2C_FIELD(arg0, u32 *, 4)) {
        goto block_3;
    }
    arg_sp20 = M2C_FIELD(arg1, f32 *, 0);
    arg_sp24 = M2C_FIELD(arg1, f32 *, 4);
    arg_sp28 = M2C_FIELD(arg1, f32 *, 8);
    fn_8015D214( (void *)(M2C_UNK)((s32) (temp_r7 + 0x40)) );
    fn_8015EA1C((void *) arg1, (void *)(M2C_UNK)(arg0 + 0x10) , M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_8015E8A8((void *) arg2, (void *) arg1, &arg_sp20);
    fn_8015E8DC((void *) arg2, (void *) arg2, M2C_ERROR(/* Read from unset register $r5 */));
    goto block_4;
block_3:
    M2C_FIELD(arg0, u32 **, 0) = (unsigned int *) (NULL);
block_4:
    arg_sp10 = M2C_FIELD(arg1, f32 *, 0);
    arg_sp14 = M2C_FIELD(arg1, f32 *, 4) - farg1;
    arg_sp18 = M2C_FIELD(arg1, f32 *, 8);
    temp_f1 = M2C_BITS_F32(fn_80066520((u32) &arg_sp10, (u32) &arg_sp30, arg3, 0x7FFU, M2C_ERROR(/* Read from unset register $f1 */)));
    if (!(temp_f1 < (M2C_FIELD(arg1, f32 *, 4) - farg0))) {
        goto block_6;
    }
    M2C_FIELD(arg0, u32 **, 0) = (unsigned int *) (NULL);
    return 0U;
block_6:
    if (arg_sp60 != NULL) {
        goto block_8;
    }
    M2C_FIELD(arg0, u32 **, 0) = (unsigned int *) (NULL);
    M2C_FIELD(arg1, f32 *, 4) = (f32) (temp_f1 + farg0);
    return 1U;
block_8:
    if ((u32 *) M2C_FIELD(arg0, u32 **, 0) != arg_sp60) {
        goto block_10;
    }
    fn_8015D214( (void *)(M2C_UNK)(arg_sp60 + 0x40) );
    fn_8015EA1C((void *) arg1, (void *)(M2C_UNK)(arg0 + 0x10) , M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    M2C_FIELD(arg1, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + farg0);
    return 1U;
block_10:
    M2C_FIELD(arg1, f32 *, 4) = temp_f1;
    fn_8015D214( (void *)(M2C_UNK)(arg_sp60 + 0x40) );
    fn_8015DE64(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EA1C( (void *)(M2C_UNK)(arg0 + 0x10) , (void *) arg1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    M2C_FIELD(arg0, u32 **, 0) = arg_sp60;
    M2C_FIELD(arg0, u32 *, 4) = (u32) *arg_sp60;
    M2C_FIELD(arg1, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + farg0);
    return 1U;
}
