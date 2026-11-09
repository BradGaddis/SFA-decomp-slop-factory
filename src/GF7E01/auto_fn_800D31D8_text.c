#include "types.h"

extern const f32 lbl_8038938C;
extern void fn_800D5654(void *arg0, s32 arg1);
extern void fn_800D59A0(void *arg0, s32 arg1, f32 arg2, f32 arg3);
extern void fn_800D3E08(void *arg0);

typedef struct {
    void *field_0;
    u32 field_4;
} Test_800D31D8;

void fn_800D31D8(Test_800D31D8 *arg0, u32 arg1, f32 farg0) {
    void *var_r31;
    void *temp_r3;
    u32 var_r0;
    u32 var_r30;
    u8 var_r4;
    u8 var_r4_2;

    var_r30 = arg1;
    if (arg0 != NULL) {
        var_r31 = arg0->field_0;
        var_r4 = 0;
        if ((var_r31 != NULL) && (*(u32 *)var_r31 == arg0->field_4)) {
            var_r4 = 1;
        }
        if (var_r4 != 0) {
            var_r4_2 = 0;
            if ((var_r31 != NULL) && (*(u32 *)var_r31 == arg0->field_4)) {
                var_r4_2 = 1;
            }
            if (var_r4_2 == 0) {
                var_r31 = NULL;
            }
            if (farg0 < lbl_8038938C) {
                fn_800D5654(var_r31, 1);
                var_r30 = 1;
            } else {
                fn_800D59A0(var_r31, 0, farg0, farg0);
            }
            if (var_r30 != 0) {
                fn_800D3E08(var_r31);
                arg0->field_0 = NULL;
                temp_r3 = arg0->field_0;
                if (temp_r3 != NULL) {
                    var_r0 = *(u32 *)temp_r3;
                } else {
                    var_r0 = 0xFFFFFFFF;
                }
                arg0->field_4 = var_r0;
            }
        }
    }
}
