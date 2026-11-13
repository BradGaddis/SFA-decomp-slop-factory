#include "types.h"


u32 fn_80105644(u32 arg0) {
    u8 sp_frame[12] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    fn_8015D1C4();
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + M2C_FIELD(arg0, s32 *, 0x140));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + M2C_FIELD(arg0, s32 *, 0x144));
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + M2C_FIELD(arg0, s32 *, 0x148));
    arg_sp20 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp24 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp28 = M2C_FIELD(arg0, f32 *, 0x88);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x151) == 0) {
        goto block_2;
    }
    fn_800FACA8(&arg_sp20, arg0 + 0x154, arg0 + 0x160, arg0 + 0x170);
block_2:
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp10 = M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp14 = M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB840(&arg_sp10);
    fn_8015D25C(arg0 + 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1B0) == 0) {
        goto block_4;
    }
    fn_800159AC(arg0 + 0xF0, arg0 + 0x40);
block_4:
    return fn_8008C92C((u32) &arg_sp20, arg0 + 0x1D0, arg0 + 0x1E8, arg0 + 0x1C0, 0U, 6U, 0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
}
