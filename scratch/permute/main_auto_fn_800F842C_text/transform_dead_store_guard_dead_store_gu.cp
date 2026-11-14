#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800159AC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016388(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008C92C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800F8840(M2C_UNK);
extern "C" M2C_UNK fn_800F8A7C(void *);
extern "C" M2C_UNK fn_800F8C48(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800FA77C(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800FA9E0(M2C_UNK, f32);
extern "C" M2C_UNK fn_800FACA8(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800FB8C0(void *);
extern "C" M2C_UNK fn_800FE83C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015D25C(M2C_UNK);
extern "C" M2C_UNK fn_8015D840(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_800F842C(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    s32 temp_r0_3;
    u8 __attribute__((aligned(16))) temp_r0;
    u8 __attribute__((aligned(16))) temp_r0_2;

    fn_80016560(6U, 1U, -1U);
    fn_8015D1C4();
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1A0);
    if ((s8) temp_r0 == 1) {
        goto block_6;
    }
    if ((s8) temp_r0 >= 1) {
        goto block_4;
    }
    if ((s8) temp_r0 >= 0) {
        goto block_8;
    }
    goto block_6;
block_4:
    if ((s8) temp_r0 >= 3) {
        goto block_20;
    }
    goto block_7;
block_6:
    fn_800F8A7C((void *) arg0);
    goto block_9;
block_7:
    fn_800F8840((s32) arg0);
    goto block_9;
block_8:
    fn_800F8C48(arg0, M2C_ERROR(/* Read from unset register $f1 */));
block_9:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x1A1);
    if ((s8) temp_r0_2 == 2) {
        goto block_6;
    }
    if ((s8) temp_r0_2 >= 2) {
    goto block_21;
    }
    if ((s8) temp_r0_2 == 0) {
        goto block_16;
    }
    if ((s8) temp_r0_2 >= 0) {
        goto block_22;
    }
    goto block_16;
block_14:
    if ((s8) temp_r0_2 >= 4) {
        goto block_16;
    }
        goto block_14;
block_16:
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x1EC);
    if (temp_r0_3 != 0) {
        goto block_18;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + ((s32) M2C_FIELD(arg0, s32 *, 0x178) / (s32) M2C_FIELD(arg0, s32 *, 0x210)));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + ((s32) M2C_FIELD(arg0, s32 *, 0x170) / (s32) M2C_FIELD(arg0, s32 *, 0x210)));
    if (M2C_FIELD(arg0, s32 *, 0x90)) M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + ((s32) M2C_FIELD(arg0, s32 *, 0x174) / (s32) M2C_FIELD(arg0, s32 *, 0x210)));
    goto block_22;
block_18:
    if (temp_r0_3 != 1) {
        goto block_22;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - ((s32) M2C_FIELD(arg0, s32 *, 0x178) / (s32) M2C_FIELD(arg0, s32 *, 0x210)));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - ((s32) M2C_FIELD(arg0, s32 *, 0x170) / (s32) M2C_FIELD(arg0, s32 *, 0x210)));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - ((s32) M2C_FIELD(arg0, s32 *, 0x174) / (s32) M2C_FIELD(arg0, s32 *, 0x210)));
    goto block_22;
block_20:
    fn_800FA9E0(arg0 + 0x90, M2C_FIELD(arg0, f32 *, 0x234));
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    goto block_22;
block_21:
    fn_800FA77C(M2C_FIELD(arg0, f32 *, 0x234), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
block_22:
    fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 0x1E, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp24 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp28 = M2C_FIELD(arg0, f32 *, 0x88);
    fn_800FACA8(&arg_sp20, arg0 + 0x1A4, arg0 + 0x1B0, arg0 + 0x1C0);
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp10 = M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp14 = M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB8C0(&arg_sp10);
    fn_8015D25C(arg0 + 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x254) == 0) {
        goto block_24;
    }
    fn_800159AC(arg0 + 0xE0, arg0 + 0x40);
block_24:
    fn_8008C92C(arg0 + 0x80, arg0 + 0x270, arg0 + 0x288, arg0 + 0x260, 0U, 6U, 0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    return fn_80016388(6U, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
}
