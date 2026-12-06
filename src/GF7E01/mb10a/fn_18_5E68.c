#include "types.h"

extern s16 lbl_18_data_8;
extern f32 lbl_18_rodata_160;
extern f32 lbl_18_rodata_16C;
extern f32 lbl_18_rodata_74;

extern u32 fn_8015F1BC(f32 a, f32 b);
extern void fn_8003C754(void *out, void *in);
extern u32 fn_80099F6C(void *self, void *p1, void *p2, void *p3, u32 a4, f32 f1, f32 f2);

typedef struct {
    s32 a;
    s32 b;
    f32 c;
} In3;

typedef struct {
    s32 x;
    f32 y;
    s32 z;
} Out3;

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 pad;
} S8;

typedef struct {
    f32 a;
    f32 b;
    f32 c;
} F3;

void fn_18_5E68(u8 *arg0) {
    In3 in;
    Out3 out;
    F3 f3;
    S8 s8;
    u8 *cur;
    s16 *tbl;
    u32 *slot;
    s32 made;
    s32 i;
    s32 v;
    f32 temp_f1;
    f32 temp_f2;

    for (i = 0; i < 5; i++) {
        slot = *(u32 **) (arg0 + 0x3C + i * 4);
        if (slot != NULL && *slot != *(u32 *) (arg0 + 0x50 + i * 4)) {
            *(u32 **) (arg0 + 0x3C + i * 4) = NULL;
        }
    }

    if (*(u8 *) (*(u8 **) (arg0 + 0x38) + 0xE9) != 0) {
        tbl = &lbl_18_data_8;
        cur = arg0;
        made = 0;
        for (i = 0; i < 5; i++) {
            if (*(u32 **) (cur + 0x3C) == NULL) {
                v = fn_8015F1BC(*(f32 *) (*(u8 **) (arg0 + 0x38) + 0xC8),
                                *(f32 *) (*(u8 **) (arg0 + 0x38) + 0xD0)) + 0x10000;
                in.a = v + *tbl - 0x8000;
                in.b = 0;
                in.c = lbl_18_rodata_16C;
                fn_8003C754(&out, &in);
                temp_f2 = out.y;
                temp_f1 = temp_f2 - lbl_18_rodata_160;
                out.y = temp_f1;
                s8.a = 0;
                s8.b = (s16) in.a;
                s8.c = 0;
                f3.a = lbl_18_rodata_74;
                f3.b = lbl_18_rodata_74;
                f3.c = lbl_18_rodata_74;
                *(u32 **) (cur + 0x3C) =
                    (u32 *) fn_80099F6C(arg0, &out, &s8, &f3, 0, temp_f1, temp_f2);
                made += 1;
                tbl += 1;
                *(u32 *) (cur + 0x50) = **(u32 **) (cur + 0x3C);
                if (made >= 5) {
                    break;
                }
            }
            cur += 4;
        }
        *(u8 *) (*(u8 **) (arg0 + 0x38) + 0xE9) = 0;
    }
}
