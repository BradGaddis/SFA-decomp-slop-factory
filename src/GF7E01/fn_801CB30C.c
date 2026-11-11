#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

extern s32 fn_801D946C(void *, s32);
extern s32 fn_801CB0FC(s32, void *);
extern s32 fn_801D7024();
extern u32 fn_801A35D4(u32, u32, u32);
extern void fn_801A2644(u32, s32);
extern void fn_801A5460(u32, s32);
extern u32 fn_801CEB3C(s32, s32);
extern u32 fn_801AA304(u32, u32, u32);
extern f32 fn_801A2F64(s32, s32);
extern void fn_801A2408(u32, u32, f32);
extern void fn_801DC8C0(u32, s32);
extern void fn_801DA274(s32, s32, s32);
extern void fn_801D950C(s32, s32, s32);
extern void fn_801CB000();
extern void fn_801CC124();
extern void fn_801CC0FC();
extern void fn_801CC0D4();
extern void fn_801CC0AC();
extern u32 fn_801CBFF0();

u32 fn_801CB30C(u32 arg0) {
    u8 *base;
    u32 obj;
    s32 handle;
    f32 f1;
    u8 *p;

    if (fn_801D946C((void *)arg0, 6) == 0) {
        return 0;
    }
    base = (u8 *)(arg0 + 0x33C0);
    *(u8 **)(arg0 + 0x1FFC) = base;
    handle = fn_801CB0FC((s32)arg0, base);
    if (handle != 0) {
        return handle;
    }
    if (fn_801D7024() != 1) {
        obj = fn_801A35D4(*(u32 *)(base + 0x14), *(u32 *)(base + 0x20), *(u32 *)(base + 0x1C));
    } else {
        obj = *(u32 *)((u8 *)&lbl_8036C3E8 + 0x200);
    }
    if (obj == 0) {
        obj = 0;
    } else {
        fn_801A2644(obj, 0);
        fn_801A5460(obj, 1);
    }
    if (obj == 0) {
        return fn_801CEB3C(0, -0xFFF3FC);
    }
    handle = fn_801AA304(*(u32 *)(base + 0x10), *(u32 *)(base + 8), *(u32 *)(base + 0xC));
    if (handle == 0) {
        return fn_801CEB3C(0, -0xFFF3FB);
    }
    *(u32 *)base = obj;
    *(u32 *)(base + 4) = handle;
    *(u32 *)(arg0 + 0x210C) = arg0 + 0x3474;
    *(u32 *)(arg0 + 0x3474) = *(u32 *)(obj + 0xC);
    *(void **)(arg0 + 0x3478) = (void *)&fn_801CC124;
    *(void **)(arg0 + 0x347C) = (void *)&fn_801CC0FC;
    *(void **)(arg0 + 0x3480) = (void *)&fn_801CC0D4;
    *(void **)(arg0 + 0x3484) = (void *)&fn_801CC0AC;
    *(void **)(arg0 + 0x3488) = (void *)&fn_801CBFF0;
    f1 = fn_801A2F64((s32)obj, (s32)handle);
    p = *(u8 **)(arg0 + 0x1FFC);
    handle = *(u32 *)p;
    *(s32 *)(p + 0x2C) = 1;
    fn_801A2408(handle, 1, f1);
    fn_801DC8C0(arg0 + 0x1018, 1);
    fn_801DA274((s32)arg0, (s32)&fn_801CB000, 2);
    fn_801D950C((s32)arg0, 0xF, 2);
    return 0;
}
