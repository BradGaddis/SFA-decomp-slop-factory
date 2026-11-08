#include "types.h"

typedef struct {
    u8 pad0[0x20];
    void (*fn)(void);
} Obj;

extern void fn_80040C8C(void*, void*, s32, f32);
extern void fn_800406C8(void*, void*, s32, f32);
extern void fn_800404F8(void*, void*);
extern void fn_800428C0(void);
extern const f32 lbl_80387620;
extern char lbl_80226D00[];

void fn_80042848(Obj* obj) {
    char* base = lbl_80226D00;
    fn_80040C8C((u8*)obj + 0x110, base + 0xb0, 0, lbl_80387620);
    fn_800406C8((u8*)obj + 0x17c, base + 0xd0, 0, lbl_80387620);
    fn_800404F8(obj, base);
    obj->fn = fn_800428C0;
}
