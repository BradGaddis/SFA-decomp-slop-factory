#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_80385B10;
extern u32 lbl_80385B14;
extern f32 lbl_803861C0;
extern s32 lbl_80386288;
extern s32 lbl_8038628C;
extern const f32 lbl_803899B0;
extern f32 lbl_803899DC;

void fn_800F2170(u32 arg0) {
    u32 temp_r3_2;
    u8 *temp_r3;
    void *temp_r31;

    __typeof__(fn_800D6CA0(arg0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw1;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x1C) == 0U) {
        if (lbl_803899B0 == lbl_803861C0) {
            return;
        }
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        temp_r31 = temp_r3 + 0x6C + M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x6C), u8 *, 8);
        if ((void *) lbl_80385B10 == NULL) {
            M2C_FIELD(temp_r31, f32 *, 0) = (f32) lbl_803899B0;
            M2C_FIELD(temp_r31, f32 *, 4) = (f32) lbl_803899B0;
            M2C_FIELD(temp_r31, f32 *, 8) = (f32) lbl_803899B0;
        } else {
            temp_r3_2 = fn_8001DB04(lbl_80385B14);
            if ((temp_r3_2 != 0) && ((u32) M2C_FIELD(temp_r3_2, u32 *, 0xF0) == 0U)) {
                M2C_FIELD(temp_r31, f32 *, 0) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x70);
                M2C_FIELD(temp_r31, f32 *, 4) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x74);
                M2C_FIELD(temp_r31, f32 *, 8) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x78);
            } else {
                M2C_FIELD(temp_r31, f32 *, 0) = (f32) M2C_FIELD(lbl_80385B10, f32 *, 0x40);
                M2C_FIELD(temp_r31, f32 *, 4) = (f32) M2C_FIELD(lbl_80385B10, f32 *, 0x44);
                M2C_FIELD(temp_r31, f32 *, 8) = (f32) M2C_FIELD(lbl_80385B10, f32 *, 0x48);
            }
        }
        fn_800D6DB4();
        fn_800D6D7C((s32) arg0, lbl_80386288, lbl_8038628C);
        __m2c_bw1 = (fn_800D6CA0(arg0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
        fn_800F194C(arg0, (*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        fn_800D6B68(lbl_803899DC);
    }
}
