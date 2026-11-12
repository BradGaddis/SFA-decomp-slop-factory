#include "types.h"

typedef struct { u32 a, b; } Pair;
typedef struct { f32 x, y, z; } Vec3;

extern const f32 lbl_803871EC;
extern const f32 lbl_8038721C;
extern const f32 lbl_80387220;
extern const f32 lbl_80387224;
extern const f32 lbl_80387228;
extern Vec3 lbl_8020A214;
extern Vec3 lbl_8020A220;

extern u8* fn_8002B934(u8* a);
extern void fn_800D32DC(void* dst, s32 a, f32 b, f32 c);
extern void fn_800D335C(void* dst, void* a, void* b, s32 c, void* d, s32 e, s32 f, s32 g, f32 h);
extern void fn_800D2EF8(void* dst, void* src);
extern void fn_800D245C(void* dst, f32 a);
extern void fn_800D1D54(void* dst, s32 a);

void fn_8002B2DC(u8* arg0) {
    Vec3 v9C;
    Vec3 v90;
    Pair b88;
    Pair b80;
    Pair b78;
    Pair b70;
    Pair b68;
    Pair b60;
    Pair b58;
    Pair b50;
    Pair b48;
    Pair b40;
    Pair b38;
    Pair b30;
    Pair b28;
    Pair b20;
    Pair b18;
    Pair b10;
    Pair b8;
    u8* r30;

    r30 = fn_8002B934(arg0);
    if (r30 == 0) {
        return;
    }
    if ((s8)r30[0x30F] != 0) {
        b88 = *(Pair*)(arg0 + 0x140);
        fn_800D32DC(&b88, 0, lbl_803871EC, lbl_8038721C);
        b80 = *(Pair*)(arg0 + 0x148);
        fn_800D32DC(&b80, 0, lbl_803871EC, lbl_8038721C);
        b78 = *(Pair*)(arg0 + 0x150);
        fn_800D32DC(&b78, 0, lbl_803871EC, lbl_8038721C);
    }
    if (((s8*)r30)[0x30F] != 1) {
        return;
    }
    v9C = lbl_8020A214;
    fn_800D335C(&b70, arg0 + 0x140, arg0, 0x2E, &v9C, 0, 0, 1, lbl_80387220);
    b68 = *(Pair*)(arg0 + 0x140);
    fn_800D2EF8(&b68, arg0 + 0x40);
    b60 = *(Pair*)(arg0 + 0x140);
    fn_800D245C(&b60, lbl_80387220);
    b58 = *(Pair*)(arg0 + 0x140);
    fn_800D32DC(&b58, 0, lbl_80387224, lbl_8038721C);
    b50 = *(Pair*)(arg0 + 0x140);
    fn_800D1D54(&b50, 4);
    v9C.x = v9C.x * lbl_80387228;
    fn_800D335C(&b48, arg0 + 0x148, arg0, 0x2E, &v9C, 0, 0, 1, lbl_80387220);
    b40 = *(Pair*)(arg0 + 0x148);
    fn_800D2EF8(&b40, arg0 + 0x40);
    b38 = *(Pair*)(arg0 + 0x148);
    fn_800D245C(&b38, lbl_80387220);
    b30 = *(Pair*)(arg0 + 0x148);
    fn_800D32DC(&b30, 0, lbl_80387224, lbl_8038721C);
    b28 = *(Pair*)(arg0 + 0x148);
    fn_800D1D54(&b28, 4);
    v90 = lbl_8020A220;
    fn_800D335C(&b20, arg0 + 0x150, arg0, 0x2F, &v90, 0, 0, 1, lbl_80387220);
    b18 = *(Pair*)(arg0 + 0x150);
    fn_800D2EF8(&b18, arg0 + 0x40);
    b10 = *(Pair*)(arg0 + 0x150);
    fn_800D32DC(&b10, 0, lbl_80387224, lbl_8038721C);
    b8 = *(Pair*)(arg0 + 0x150);
    fn_800D1D54(&b8, 4);
}
