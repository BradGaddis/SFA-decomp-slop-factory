#include "types.h"

__declspec(section ".data") extern u8 lbl_80297404[];

void fn_801AB718(void);
void fn_801AB6F8(void);
void fn_8014CBD0(void *arg0, void *arg1);

typedef struct {
    u8 pad0[2];
    s8 count;
    u8 pad3[5];
    void *ptr[32];
    s32 val[32];
} UnkAB768;

void fn_801AB768(UnkAB768 *arg0, s32 arg1, s32 arg2) {
    s32 value;
    s32 clamped;

    if (arg0 == NULL) {
        return;
    }
    if (arg1 >= arg0->count) {
        return;
    }
    value = 15;
    if (arg2 < 15) {
        value = arg2;
    }
    clamped = -15;
    if (value > -15) {
        clamped = value;
    }
    if (arg0->val[arg1] == clamped) {
        return;
    }
    arg0->val[arg1] = clamped;
    fn_801AB718();
    if (arg0->ptr[arg1] != NULL) {
        fn_8014CBD0(arg0->ptr[arg1], *(void **)(lbl_80297404 + 0x3C + clamped * 4));
    }
    fn_801AB6F8();
}
