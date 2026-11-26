#include "types.h"

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
    u8 _pad4[0x4];
} Vec;

typedef struct Mtx {
    f32 m[9];
} Mtx;

extern void fn_80011AE8(Mtx *, s32, Vec *);
extern void fn_800131C4(Vec *, void *, Mtx *);
extern f32 fn_800284DC(void *, Vec *, Vec *, s32);
extern void fn_800CF3D0(void *, s32, Vec *, void *, s32, f32);
extern void fn_8009145C(s32, u8 *, s32, void *, s32, s32, s32, f32, f32);
extern void *fn_80125C0C(void *, Vec *, Vec *, s32);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern u8 lbl_17_data_264[];
extern f32 lbl_17_rodata_C0;
extern f32 lbl_17_rodata_C8;
extern f32 lbl_17_rodata_E0;
extern f32 lbl_17_rodata_E4;
extern f32 lbl_17_rodata_E8;
extern f32 lbl_17_rodata_154;
extern f32 lbl_17_rodata_19C;
extern f32 lbl_17_rodata_1B4;
extern f32 lbl_17_rodata_1B8;
extern f32 lbl_17_rodata_21C;
extern f32 lbl_17_rodata_220;
extern f32 lbl_17_rodata_224;
extern f32 lbl_17_rodata_228;
extern f32 lbl_17_rodata_22C;
extern f32 lbl_17_rodata_230;
extern f32 lbl_80385B08;

void fn_17_ADFC(u8 * __restrict arg0) {
    u8 *self = arg0;
    Vec origin;
    Vec end;
    s32 index;
    u8 *p;
    s32 v;

    v = *(s32 *)(self + 0x34);
    switch (v) {
    case 0:
    p = *(u8 **)(self + 0x100) + *(s32 *)(self + 0x10C);
    if (*(u8 *)(p + 0x17E) != 6) {
        return;
    }
    *(f32 *)(self + 0x114) = lbl_17_rodata_C0;
    *(s32 *)(self + 0x34) = *(s32 *)(self + 0x34) + 1;
    return;

    case 1:
    *(f32 *)(self + 0x114) = *(f32 *)(self + 0x114) - lbl_80385B08;
    if (!(*(f32 *)(self + 0x114) <= lbl_17_rodata_C0)) {
        return;
    }
    p = *(u8 **)(self + 0x100) + *(s32 *)(self + 0x10C);
    index = *(u8 *)(p + 0x18A);
    origin.x = *(f32 *)(self + 0x70);
    origin.y = *(f32 *)(self + 0x74);
    origin.z = *(f32 *)(self + 0x78);
    end.x = *(f32 *)(*(u8 **)(self + 0x100) + 0x140);
    end.y = *(f32 *)(*(u8 **)(self + 0x100) + 0x144);
    end.z = *(f32 *)(*(u8 **)(self + 0x100) + 0x148);
    end.x -= origin.x;
    end.y -= origin.y;
    end.z -= origin.z;
    if (*(s32 *)(self + 0x110) == 0) {
        Mtx mat;
        Vec path;
        Vec out;
        s32 a;

        a = (s32)((lbl_17_rodata_E0 * (lbl_17_rodata_E4 * (f32)lbl_17_data_264[index])) /
                  lbl_17_rodata_E8);
        path.x = lbl_17_rodata_1B4 * fn_8015F068(a);
        path.y = lbl_17_rodata_1B4 * fn_8015EFD0(a);
        path.z = lbl_17_rodata_C0;
        if (6 <= index) {
            path.y -= lbl_17_rodata_21C;
        }
        fn_80011AE8(&mat, 0, (Vec *)(self + 0x40));
        fn_800131C4(&out, &path, &mat);
        origin.x += out.x;
        origin.y += out.y;
        origin.z += out.z;
        *(f32 *)(self + 0x114) =
            fn_800284DC(*(void **)(self + 0x10), &origin, &end, 0x70);
        fn_800CF3D0(self, 0x70, (Vec *)(self + 0x40), &path, 1, lbl_17_rodata_154);
    } else {
        Mtx mat;
        Vec path;
        Vec out;
        f32 f31;

        if (index < 6) {
            path.x = lbl_17_rodata_154 * (f32)(((index + 1) & 2) - 1);
            f31 = (f32)(((index + 1) & 2) - 1);
            path.y = lbl_17_rodata_220 * (f32)(index >> 1);
            path.z = lbl_17_rodata_C0;
        } else {
            s32 q;

            q = index % 6;
            path.z = lbl_17_rodata_228;
            path.x = lbl_17_rodata_1B8 * (f32)(((q + 1) & 2) - 1);
            f31 = lbl_17_rodata_19C * (f32)(((q + 1) & 2) - 1);
            path.y = (lbl_17_rodata_220 * (f32)(q >> 1)) - lbl_17_rodata_224;
        }
        path.z += lbl_17_rodata_C8;
        fn_80011AE8(&mat, 0, (Vec *)(self + 0x40));
        fn_800131C4(&out, &path, &mat);
        origin.x += out.x;
        origin.y += out.y;
        origin.z += out.z;
        {
            void *h;
            s32 r29;

            r29 = -(*(s32 *)(self + 0x10C) * 0x2AAA);
            end.x = f31 * fn_8015EFD0(r29);
            end.y = f31 * fn_8015F068(r29);
            end.z = lbl_17_rodata_19C;
            h = fn_80125C0C(*(void **)((u8 *)(*(void **)(self + 0x10)) + 0x10),
                            &origin, &end, 0x71);
            fn_8009145C(3, (u8 *)h + 0x80, 0, h, 0, 0, 0, lbl_17_rodata_C8,
                        lbl_17_rodata_C0);
            *(f32 *)(self + 0x114) = lbl_17_rodata_22C;
        }
        fn_800CF3D0(self, 0x71, (Vec *)(self + 0x40), &path, 1, lbl_17_rodata_230);
    }
    if (index + 1 >= 0xC) {
        p = *(u8 **)(self + 0x100) + *(s32 *)(self + 0x10C);
        *(u8 *)(p + 0x17E) = 7;
        *(s32 *)(self + 0x34) = 0;
    }
    p = *(u8 **)(self + 0x100) + *(s32 *)(self + 0x10C);
    *(u8 *)(p + 0x18A) = index + 1;
    }
}
