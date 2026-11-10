#include "types.h"

s32 fn_801DA44C(void *);
s32 fn_801A2E28(u32);
void fn_801A2934(u32, s32 *, s32 *);
s64 fn_801DF824(void);
s64 fn_801DF7B4(void);
void fn_801DBDE8(void *, s64 *, s64 *, s64 *);
extern u8 lbl_8036C1A8[];

s32 fn_801CB000(u8 *arg0, s32 *arg1, s32 *arg2) {
    u32 *obj;
    u32 field0;
    u8 *sub;
    s64 res[2];
    s64 w[2];
    s64 v[2];
    s32 b;
    s32 a;
    s32 v0;
    s32 v1;

    sub = arg0 + 0x1018;
    obj = *(u32 **)(arg0 + 0x1ffc);
    field0 = obj[0];
    if (fn_801DA44C(arg0) == 0) {
        return 0;
    }
    if (*(s32 *)(arg0 + 0x48) == 4) {
        *(s32 *)lbl_8036C1A8 = fn_801A2E28(field0);
        fn_801A2934(field0, &a, &b);
        v[0] = a;
        v[1] = b;
        w[0] = fn_801DF824();
        w[1] = fn_801DF7B4();
        fn_801DBDE8(sub, v, w, res);
        v0 = (s32)res[0];
        v1 = (s32)res[1];
        if (*(s32 *)((u8 *)obj + 0x24) < v0) {
            *(s32 *)((u8 *)obj + 0x24) = v0;
            *(s32 *)((u8 *)obj + 0x28) = v1;
        }
    }
    *arg1 = *(s32 *)((u8 *)obj + 0x24);
    *arg2 = *(s32 *)((u8 *)obj + 0x28);
    return 0;
}
