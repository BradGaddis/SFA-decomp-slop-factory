#include "types.h"

extern u32 lbl_80385DCC;
extern void *__restrict lbl_80385DD0;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern u32 lbl_80385DE4;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387E7C;
extern const f32 lbl_80387E80;

void fn_8006A510(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 __attribute__((aligned(16))) var_f31;
    void *__restrict temp_r31;
    f32 __attribute__((aligned(16))) temp_f2;

    if ((s32) arg0 != 2) {
        if ((s32) arg0 < 2) {

        }
    } else {
        temp_r31 = (void *)(M2C_FIELD(lbl_80385DD0, s32 *, 4) + (arg1 * 0x18));
        temp_f2 = M2C_FIELD(temp_r31, f32 *, 8);
        var_f31 = lbl_80385DD4 * temp_f2;
        if (temp_f2 > lbl_80387DE8) {
            var_f31 += lbl_80385DD8;
        }
        switch ((s32) arg1) {                       /* irregular */
        case 0x0:
            fn_80162610(1);
            fn_8008AD38(M2C_ERROR(/* Read from unset register $r3 */));
            fn_801625C0((s32) M2C_FIELD(lbl_80385DD0, void **, 0x1C), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
            fn_80075ACC(var_f31, M2C_FIELD(temp_r31, f32 *, 0xC), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
            fn_8008ABB4();
            return;
        case 0x34:
        case 0x37:
            fn_80160D18(1U, (f32) (((u32) lbl_80385DE4 >> 0xBU) & 7) * lbl_80387E7C, (f32) ((s32) (((u32) lbl_80385DE4 >> 0xBU) & 0x1F) >> 3) * lbl_80387E80);
            fn_8007017C(lbl_80385DCC, arg1, 0U, lbl_80387DE8);
            return;
        }
    }
}
