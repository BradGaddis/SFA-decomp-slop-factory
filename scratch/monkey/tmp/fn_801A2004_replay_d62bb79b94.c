#include "types.h"

typedef void (*code_t)();

extern void memset(void *, s32, u32);
extern void fn_801AA83C();

u32 fn_801A2004(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp10[2];
    s32 pad;
    s32 sp8;
    s32 stride;
    s32 len;
    u8 *obj;
    s32 n;
    s32 n2;
    u32 vt;
    u32 t;

    obj = M2C_FIELD(arg0, u8 **, 0x14);
    if (obj == NULL) {
        return 0U;
    }
    stride = arg1 * 0x12;
    len = ((s32) arg2 / 32) * stride;
    vt = M2C_FIELD(obj, u32 *, 0);
    (*(code_t *)(vt + 0x18))(obj, 0, len, sp10);
    n = stride * (sp10[1] / stride);
    memset((void *) sp10[0], 0, n);
    fn_801AA83C(sp10, n, sp10, &sp8);
    vt = M2C_FIELD(obj, u32 *, 0);
    (*(code_t *)(vt + 0x20))(obj, 1, sp10, vt);
    vt = M2C_FIELD(obj, u32 *, 0);
    (*(code_t *)(vt + 0x1C))(obj, 0, &sp8, vt);
    len = len - n;
    vt = M2C_FIELD(obj, u32 *, 0);
    (*(code_t *)(vt + 0x18))(obj, 0, len, sp10);
    n2 = stride * (sp10[1] / stride);
    memset((void *) sp10[0], 0, n2);
    fn_801AA83C(sp10, n2, sp10, &sp8);
    vt = M2C_FIELD(obj, u32 *, 0);
    (*(code_t *)(vt + 0x20))(obj, 1, sp10, vt);
    vt = M2C_FIELD(obj, u32 *, 0);
    (*(code_t *)(vt + 0x1C))(obj, 0, &sp8, vt);
    return ((s32) (n + n2) / stride) << 5;
}
