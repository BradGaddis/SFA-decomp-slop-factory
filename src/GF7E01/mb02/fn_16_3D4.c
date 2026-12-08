#include "types.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct Obj3D4 {
    u8 pad0[0x20];
    u8 *vtbl;
    s32 unk24;
    u8 pad28[0x18];
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[0x4];
    s32 s50;
    s32 s54;
    s32 s58;
    f32 f5C;
    f32 f60;
    u8 pad64[0x1C];
    u32 unk80;
    u8 *unk84;
    u8 *unk88;
    u8 pad8C[0x84];
    u8 unk110[0x18];
    f32 unk128;
    f32 unk12C;
} Obj3D4;

typedef struct Data3D4 {
    u8 pad0[0x4A0];
    f32 c4A0;
    u8 pad[0x1C];
    f32 c4C0;
    s32 c4C4;
    s32 c4C8;
    s32 c4CC;
    s32 c4D0;
} Data3D4;

extern void fn_80040C8C(u8 *, u8 *, s32, f32);
extern void fn_16_384();
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern void fn_8015E8A8(Vec3 *, Vec3 *, Vec3 *);
extern f32 fn_80020510(Vec3 *, Vec3 *);
extern f32 fn_80061F84(Vec3 *, Vec3 *, Vec3 *, u32, s32, f32, f32);
extern Data3D4 lbl_16_data_0;
extern u8 lbl_16_rodata_234[];
extern f32 lbl_16_rodata_23C;
extern const f32 lbl_16_rodata_264;
extern const f32 lbl_16_rodata_268;
extern f32 lbl_16_rodata_26C;

void fn_16_3D4(Obj3D4 *arg0) {
    Vec3 v78;
    Vec3 v44;
    Vec3 v38;
    Vec3 v2C;
    Vec3 v20;
    Vec3 v14;
    Vec3 v8;
    f32 f26;
    f32 f27;
    f32 f28;
    f32 f31;
    f32 f30;
    f32 f29;
    s32 d;
    s32 i;
    s32 r24;
    s32 r22;
    s32 r23;
    u32 r27;
    Data3D4 *data;
    u8 *p84;
    u8 *p88;

    data = &lbl_16_data_0;
    fn_80040C8C(arg0->unk110, (u8 *)data + 0x4A0, 1, lbl_16_rodata_23C);
    arg0->vtbl = (u8 *)fn_16_384;
    i = 0;
    arg0->unk24 = i = 0;
    p84 = arg0->unk84;
    p88 = arg0->unk88;
    r27 = arg0->unk80;
    v20.x = *(f32 *)(p84 + 0);
    v20.y = *(f32 *)(p84 + 4);
    v20.z = *(f32 *)(p84 + 8);
    v2C.x = *(f32 *)(p84 + 0);
    v2C.y = *(f32 *)(p84 + 4);
    v2C.z = *(f32 *)(p84 + 8);
    v20.y = lbl_16_rodata_264;
    v2C.y = f26;
    f28 = lbl_16_rodata_23C;
    f26 = lbl_16_rodata_268;
    for (; i < 8; i++) {
        d = (*(s32 *)(p88 + 4) - data->c4C4) + (lbl_16_rodata_234[i] << 13);
        v38.y = f26;
        v38.x = *(f32 *)(p84 + 0) - data->c4C0 * fn_8015F068(d);
        v38.y = data->c4C0 * fn_8015EFD0(d) + *(f32 *)(p84 + 8);
        fn_8015E8A8(&v8, &v38, &v2C);
        f27 = fn_80061F84(&v2C, &v8, &v44, r27, 0x10, lbl_16_rodata_26C, fn_80020510(&v8, &v8));
        fn_8015E8A8(&v14, &v38, &v20);
        if ((f27 > f28) + (fn_80061F84(&v20, &v14, &v78, r27, 0x10, lbl_16_rodata_26C, fn_80020510(&v14, &v14)) > f28) == 0 || i == 7) {
            f31 = v38.x;
            f30 = v38.z;
            f29 = v38.y;
            r23 = data->c4CC - d;
            r24 = data->c4C8;
            r22 = data->c4D0;
            break;
        }
    }
    arg0->f40 = f31;
    arg0->f44 = f30;
    arg0->f48 = f29;
    arg0->s50 = r24;
    arg0->s54 = r23;
    arg0->s58 = r22;
    arg0->f5C = arg0->unk128;
    arg0->f60 = arg0->unk12C;
}
