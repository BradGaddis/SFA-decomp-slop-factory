#include "types.h"

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct Mtx {
    f32 m[9];
} Mtx;

extern void fn_80011AE8(Mtx *, s32, Vec *);
extern void fn_800131C4(Vec *, void *, Mtx *);
extern void fn_800293D0(void *, Vec *, Vec *, void *, s32);
extern void fn_800CF3D0(void *, s32, Vec *, void *, s32, f32);
extern u8 lbl_17_data_280[];
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_F4;
extern const f32 lbl_80385B08;

void fn_17_6448(u8 *arg0) {
    u8 *state;
    u32 flags;
    u32 mode;
    s32 v;

    v = *(s32 *)(arg0 + 0x34);
    switch (v) {
    case 0:
    state = *(u8 **)(arg0 + 0x100) + *(s32 *)(arg0 + 0x10C);
    flags = *(u8 *)(state + 0x21D);
    if (!(flags & 8)) {
        return;
    }
    mode = flags & 3;
    *(u8 *)(state + 0x21D) = flags & ~8;
    switch (mode) {
    case 1:
        {
            Mtx mat;
            Vec out;
            Vec end;
            Vec origin;

            if (*(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x100) + 0x12C)) !=
                *(u32 *)(*(u8 **)(arg0 + 0x100) + 0x130)) {
                return;
            }
            origin.x = *(f32 *)(arg0 + 0x70);
            origin.y = *(f32 *)(arg0 + 0x74);
            origin.z = *(f32 *)(arg0 + 0x78);
            end.x = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x140);
            end.y = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x144);
            end.z = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x148);
            end.x -= origin.x;
            end.y -= origin.y;
            end.z -= origin.z;
            fn_80011AE8(&mat, 0, (Vec *)(arg0 + 0x40));
            fn_800131C4(&out, lbl_17_data_280, &mat);
            origin.x += out.x;
            origin.y += out.y;
            origin.z += out.z;
            fn_800293D0(arg0, &origin, &end,
                        *(void **)(*(u8 **)(arg0 + 0x100) + 0x12C), 0x72);
            fn_800CF3D0(arg0, 0x72, (Vec *)(arg0 + 0x40), lbl_17_data_280, 1,
                        lbl_17_rodata_C8);
        }
        return;
    case 2:
        {
            Mtx mat;
            Vec out;
            Vec end;
            Vec origin;

            if (*(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x100) + 0x12C)) !=
                *(u32 *)(*(u8 **)(arg0 + 0x100) + 0x130)) {
                return;
            }
            origin.x = *(f32 *)(arg0 + 0x70);
            origin.y = *(f32 *)(arg0 + 0x74);
            origin.z = *(f32 *)(arg0 + 0x78);
            end.x = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x140);
            end.y = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x144);
            end.z = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x148);
            end.x -= origin.x;
            end.y -= origin.y;
            end.z -= origin.z;
            fn_80011AE8(&mat, 0, (Vec *)(arg0 + 0x40));
            fn_800131C4(&out, lbl_17_data_280 + 0xC, &mat);
            origin.x += out.x;
            origin.y += out.y;
            origin.z += out.z;
            fn_800293D0(arg0, &origin, &end,
                        *(void **)(*(u8 **)(arg0 + 0x100) + 0x12C), 0x72);
            fn_800CF3D0(arg0, 0x72, (Vec *)(arg0 + 0x40), lbl_17_data_280 + 0xC,
                        1, lbl_17_rodata_C8);
        }
        return;
    case 3:
        {
            Mtx mat;
            Vec out;
            Vec end;
            Vec origin;

            if (*(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x100) + 0x12C)) !=
                *(u32 *)(*(u8 **)(arg0 + 0x100) + 0x130)) {
                goto block17;
            }
            origin.x = *(f32 *)(arg0 + 0x70);
            origin.y = *(f32 *)(arg0 + 0x74);
            origin.z = *(f32 *)(arg0 + 0x78);
            end.x = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x140);
            end.y = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x144);
            end.z = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x148);
            end.x -= origin.x;
            end.y -= origin.y;
            end.z -= origin.z;
            fn_80011AE8(&mat, 0, (Vec *)(arg0 + 0x40));
            fn_800131C4(&out, lbl_17_data_280, &mat);
            origin.x += out.x;
            origin.y += out.y;
            origin.z += out.z;
            fn_800293D0(arg0, &origin, &end,
                        *(void **)(*(u8 **)(arg0 + 0x100) + 0x12C), 0x72);
            fn_800CF3D0(arg0, 0x72, (Vec *)(arg0 + 0x40), lbl_17_data_280, 1,
                        lbl_17_rodata_C8);
        }
    block17:
        *(f32 *)(arg0 + 0x110) = lbl_17_rodata_F4;
        *(s32 *)(arg0 + 0x34) = 1;
        goto ret;
    default:
        goto ret;
    }
    case 1:
    *(f32 *)(arg0 + 0x110) = *(f32 *)(arg0 + 0x110) - lbl_80385B08;
    if (!(*(f32 *)(arg0 + 0x110) <= lbl_17_rodata_C0)) {
        return;
    }
    {
        Mtx mat;
        Vec out;
        Vec end;
        Vec origin;

        if (*(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x100) + 0x12C)) ==
            *(u32 *)(*(u8 **)(arg0 + 0x100) + 0x130)) {
            origin.x = *(f32 *)(arg0 + 0x70);
            origin.y = *(f32 *)(arg0 + 0x74);
            origin.z = *(f32 *)(arg0 + 0x78);
            end.x = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x140);
            end.y = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x144);
            end.z = *(f32 *)(*(u8 **)(arg0 + 0x100) + 0x148);
            end.x -= origin.x;
            end.y -= origin.y;
            end.z -= origin.z;
            fn_80011AE8(&mat, 0, (Vec *)(arg0 + 0x40));
            fn_800131C4(&out, lbl_17_data_280 + 0xC, &mat);
            origin.x += out.x;
            origin.y += out.y;
            origin.z += out.z;
            fn_800293D0(arg0, &origin, &end,
                        *(void **)(*(u8 **)(arg0 + 0x100) + 0x12C), 0x72);
            fn_800CF3D0(arg0, 0x72, (Vec *)(arg0 + 0x40), lbl_17_data_280 + 0xC,
                        1, lbl_17_rodata_C8);
        }
    }
    *(s32 *)(arg0 + 0x34) = 0;
}
ret:;
}
