#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
    s32 f3;
} D020;

extern s32 fn_801CC9E8(void *, s32);
extern s32 fn_801D946C(void *, s32);
extern void fn_801B1EAC(s32, s32, s32);
extern s32 fn_801CD020(void *, s32, D020 *);
extern s32 fn_801D027C(void *, s32, s32, s32 *, s32 *, s32);
extern s32 fn_801CCCC0(void *, s32, s32);
extern void fn_801CC770(s32, s32 *, s32 *);
extern u64 fn_801CC744(s32, s32, s32);
extern void fn_801CF374(void *);

u32 fn_801D08F0(u32 arg0) {
    D020 d020;
    s32 sp14;
    s32 sp10;
    s32 sp0C;
    s32 sp08;
    s32 var_r27;
    s32 var_r31;
    s32 var_r29;
    s32 var_r26;
    s32 var_r28;
    s32 var_r30;
    s32 temp_r3;
    u64 temp_ret;

    var_r27 = fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F84));
    var_r31 = fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F80));
    temp_r3 = fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F88));
    if ((temp_r3 & (var_r27 & var_r31)) == 1) {
        return 0U;
    }
    var_r27 = M2C_FIELD(M2C_FIELD(arg0, u32 *, 0x1F74), s32 *, 0);
    var_r26 = fn_801D946C((void *) arg0, 0x56);
    fn_801B1EAC(var_r27, fn_801D946C((void *) arg0, 0x55), var_r26);
    var_r27 = 0;
    var_r31 = 0;
    var_r29 = 0;
    goto loop_13;
block_3:
    temp_r3 = fn_801CD020((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F7C), &d020);
    if (temp_r3 == 0) {
        temp_r3 = 0;
        var_r26 = d020.f1;
        var_r28 = d020.f0;
        var_r30 = var_r26 + d020.f3;
    }
    var_r27 = temp_r3;
    if (var_r27 != 0) {
        goto block_14;
    }
    var_r27 = fn_801D027C((void *) arg0, var_r28, var_r26, &sp10, &sp14, var_r30);
    if (var_r27 != 0) {
        goto block_14;
    }
    if (sp10 == 0) {
        goto block_14;
    }
    temp_r3 = fn_801CCCC0((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1F7C), sp10);
    var_r27 = 0;
    if (temp_r3 != 0) {
        var_r27 = temp_r3;
    }
    if (var_r27 != 0) {
        goto block_14;
    }
    var_r31 += sp14;
    var_r29 += sp10;
loop_13:
    if (var_r29 < 0x7FFFFFFF) {
        goto block_3;
    }
block_14:
    fn_801CC770(M2C_FIELD(arg0, s32 *, 0x131C), &sp08, &sp0C);
    /* add `extern f32 fn_801CC744(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_801CC744(M2C_FIELD(arg0, s32 *, 0x980), M2C_FIELD(arg0, s32 *, 0x984), sp08);
    *(u64 *) (void *) ((u8 *) (void *) arg0 + 0x980) = temp_ret;
    *(s64 *) (void *) ((u8 *) (void *) arg0 + 0x988) = *(s64 *) (void *) ((u8 *) (void *) arg0 + 0x988) + var_r29;
    *(s64 *) (void *) ((u8 *) (void *) arg0 + 0x990) = *(s64 *) (void *) ((u8 *) (void *) arg0 + 0x990) + var_r31;
    if (M2C_FIELD(arg0, s32 *, 0x48) == 2) {
        fn_801CF374((void *) arg0);
    }
    return (u32) var_r27;
}
