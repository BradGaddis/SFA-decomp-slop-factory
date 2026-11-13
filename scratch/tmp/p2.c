#include "types.h"

typedef struct {
    u8 pad[0xB0];
    u8 hi : 1;
    u8 rest : 7;
} B0;

extern u8 lbl_802B2900;
extern u32 fn_8003D1D4(void *a, u8 *b, s32 c, s32 d);
extern void fn_8002010C(void *a, s32 b, s32 c);
extern void fn_80020F44();

s32 fn_80020DB4(u32 *self, u8 *arg1, f32 f)
{
    u32 *p;
    u8 *obj;

    p = (u32 *)self[0];
    if (p == NULL) {
        goto nul;
    }
    if (p[0] != self[1]) {
        goto nul;
    }
    goto keep;
nul:
    p = NULL;
keep:
    if (p != NULL) {
        *(f32 *)((u8 *)p + 0xE4) = f;
        return 0;
    }
    obj = (u8 *)fn_8003D1D4(&lbl_802B2900, arg1, -1, 0x400);
    if (obj != NULL) {
        fn_8002010C(obj, 2, (arg1[4] == 6) ? 0xA : 7);
        *(u16 *)(obj + 0xC8) = 0x80;
        if (arg1[0xE6] < 4) {
            *(u16 *)(obj + 0xC8) = *(u16 *)(obj + 0xC8) | (1 << arg1[0xE6]);
        }
        *(u8 *)(obj + 0xCC) = 0x1D;
        *(u32 *)(obj + 0xC4) = 0;
        *(void **)(obj + 0x20) = (void *)&fn_80020F44;
        *(u32 *)(obj + 0x2C) = 0;
        *(u32 *)(obj + 0xE8) = (u32)arg1;
        if (arg1 != NULL) {
            *(u32 *)(obj + 0xEC) = *(u32 *)arg1;
        }
        *(u16 *)(obj + 6) = *(u16 *)(obj + 6) | 2;
        ((B0 *)obj)->hi = 1;
    } else {
        obj = NULL;
    }
    *(f32 *)(obj + 0xE4) = f;
    self[0] = (u32)obj;
    if (obj != NULL) {
        self[1] = *(u32 *)obj;
    }
    p = (u32 *)self[0];
    if (p == NULL) {
        goto nul2;
    }
    if (p[0] != self[1]) {
        goto nul2;
    }
    goto keep2;
nul2:
    p = NULL;
keep2:
    if (p != NULL) {
        return -1;
    }
    return 0;
}
