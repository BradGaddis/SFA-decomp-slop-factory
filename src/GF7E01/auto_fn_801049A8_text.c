#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    u8 pad38[0x48];
    u8 f80[0x70];
    u8 fF0[0x40];
    s32 f130;
    u8 pad134[0xC];
    f32 f140;
    f32 f144;
    f32 f148;
    u8 pad14C[4];
    Vec3 v150;
    f32 f15C;
    u8 pad160[0x10];
    u8 f170[0x44];
    f32 f1B4;
    s32 f1B8;
    f32 f1BC;
    s32 f1C0;
} Obj;

extern u8 lbl_802B2900[];
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_80389F28;
extern const f32 lbl_80389F34;
extern const f32 lbl_80389F38;
extern const f32 lbl_80389F3C;
extern const f32 lbl_80389F40;
extern const f32 lbl_80389F44;
extern const f32 lbl_80389F48;

extern f32 fn_8015F068(s32);
extern s32 fn_8015F430(void);
extern void fn_8015D1C4(void);
extern void fn_8015D484(s32);
extern void fn_8015D25C(void *);
extern void fn_8015EAE8(Vec3 *, Vec3 *);
extern void fn_8015D840(f32, f32, f32);
extern void fn_800FB800(void *);
extern void fn_800159AC(void *, void *);
extern void fn_800969D0(s32, Vec3 *, f32, f32);
extern void fn_800CA340(s32, s32, s32, Vec3 *, s32, s32, s32, f32);
extern void fn_800D335C(void *, s32, s32, s32, void *, s32, s32, s32, f32);
extern void fn_8003CFD0(u8 *, Obj *);

void fn_801049A8(Obj *obj) {
    Vec3 v40 __attribute__((aligned(16)));
    Vec3 v30;
    Vec3 v24;
    Vec3 v18;
    s32 buf[2];
    s32 t;
    f32 f3;

    switch (obj->f34) {
    case 0:
        obj->f1B4 = obj->f1B4 + lbl_80385B08;
        if (obj->f1B4 > obj->f1BC) {
            obj->f34++;
        }
        break;
    case 1:
        switch (obj->f130) {
        default:
            obj->f1B8 = 0x4000;
            obj->f1B4 = lbl_80389F28;
            obj->f130++;
            /* fallthrough */
        case 1:
            f3 = lbl_80389F34 + fn_8015F068(obj->f1B8);
            f3 = f3 * lbl_80389F38;
            obj->f1B8 = obj->f1B8 + lbl_80385AFC * 2;
            if (obj->f1B8 >= 0xC000) {
                obj->f130++;
            }
            break;
        case 2:
            f3 = lbl_80389F28;
            obj->f1B4 = obj->f1B4 + lbl_80385B08;
            if (obj->f1B4 > lbl_80389F34) {
                obj->f130++;
            }
            break;
        case 3:
            obj->f1B8 = -0x4000;
            obj->f1B4 = lbl_80389F28;
            obj->f130++;
            /* fallthrough */
        case 4:
            f3 = lbl_80389F34 + fn_8015F068(obj->f1B8);
            f3 = f3 * lbl_80389F38;
            obj->f1B8 = obj->f1B8 + lbl_80385AFC / 2;
            if (obj->f1B8 >= 0x4000) {
                obj->f130++;
            }
            break;
        case 5:
            f3 = lbl_80389F34;
            obj->f1B4 = obj->f1B4 + lbl_80385B08;
            if (obj->f1B4 > lbl_80389F38) {
                obj->f130 = 0;
            }
            break;
        }
        v40.y = obj->f15C * f3 + lbl_80389F3C;
        v40.x = lbl_80389F28;
        v40.z = lbl_80389F28;
        fn_8015D1C4();
        v30 = obj->v150;
        fn_800FB800(&v30);
        fn_8015EAE8(&v40, &v40);
        v40.x += obj->f140;
        v40.y += obj->f144;
        v40.z += obj->f148;
        fn_8015D1C4();
        fn_8015D840(v40.x, v40.y, v40.z);
        v24 = obj->v150;
        fn_800FB800(&v24);
        fn_8015D25C(obj->pad00 + 0x40);
        fn_800159AC(obj->fF0, obj->pad00 + 0x40);
        if (obj->f1C0 > 5) {
            fn_800D335C(&buf, 0, 0, 0x18, obj->f80, 0, 0, 1, lbl_80389F40);
            obj->f34++;
        }
        break;
    case 2:
        t = fn_8015F430() * 2;
        fn_8015D1C4();
        fn_8015D484(t);
        fn_8015D25C(obj->f170);
        v40.x = lbl_80389F28;
        v40.y = lbl_80389F44;
        v40.z = lbl_80389F28;
        fn_8015D1C4();
        v18 = obj->v150;
        fn_800FB800(&v18);
        fn_8015EAE8(&v40, &v40);
        v40.x += obj->f140;
        v40.y += obj->f144;
        v40.z += obj->f148;
        fn_800969D0(7, &v40, v40.z, v40.y);
        fn_800CA340(0, 0, 0x1A, &v40, 0, 0, 1, lbl_80389F48);
        obj->f1B4 = lbl_80389F28;
        fn_8003CFD0(lbl_802B2900, obj);
        break;
    }
}
