#include "types.h"

typedef struct { f32 x, y, z; } Vec3;

extern const f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F8;
extern const f32 lbl_80387200;
extern const f32 lbl_8038726C;
extern const f32 lbl_80387270;
extern const f32 lbl_80387274;
extern const f32 lbl_80387278;

extern void fn_8015D214(void *);
extern void fn_8015EAE8(f32 *, f32 *);
extern f32 fn_8015ECE4(f32 *);
extern s32 fn_80031F94(f32, f32);
extern f32 fn_8015F068(s32);
extern void fn_8015D1C4(void);
extern void fn_8015D484(s32);

u32 fn_8002D2D0(u32 arg0, Vec3 *arg1) {
    u8 sp_frame[0x30] __attribute__((aligned(16)));
#define v10 (*(Vec3 *) (sp_frame + 0x00))
#define v20 (*(Vec3 *) (sp_frame + 0x10))
#define v30 (*(Vec3 *) (sp_frame + 0x20))
    f32 f0, f1, f2, f3, f4, f5, f6, f7;
    f32 f31;
    s32 r31;

    f7 = lbl_803871EC;
    f2 = arg1->x;
    f1 = arg1->z;
    v30.x = f2;
    f0 = lbl_80387200;
    v30.y = f7;
    f6 = lbl_8038726C;
    f4 = f7 * f0;
    v30.z = f1;
    f5 = f2 * f0;
    f3 = f1 * f0;
    f2 = lbl_80385B08;
    f0 = M2C_FIELD(arg0, f32 *, 0x2B4) * f6;
    f1 = f7 - f4;
    f0 = f0 * f2;
    v10.y = f7;
    v10.x = f0;
    f2 = f0 - f5;
    f6 = M2C_FIELD(arg0, f32 *, 0x2B0);
    f0 = f6 - f3;
    v10.z = f6;
    v30.x = f5;
    v30.y = f4;
    v30.z = f3;
    v10.x = f2;
    v10.y = f1;
    v10.z = f0;
    fn_8015D214((u8 *) arg0 + 0x40);
    fn_8015EAE8(&v10.x, &v10.x);
    f1 = fn_8015ECE4(&v10.x);
    if (f1 >= lbl_80387200) {
        f3 = lbl_80387200 / f1;
        v10.x *= f3;
        v10.y *= f3;
        v10.z *= f3;
    }
    f2 = arg1->x;
    M2C_FIELD(arg0, f32 *, 0x20C) += v10.x;
    M2C_FIELD(arg0, f32 *, 0x210) += v10.y;
    f4 = M2C_FIELD(arg0, f32 *, 0x214);
    f3 = f4 + v10.z;
    M2C_FIELD(arg0, f32 *, 0x214) = f3;
    v30.x = f2;
    v30.y = lbl_803871EC;
    v30.z = arg1->z;
    f1 = fn_8015ECE4(&v30.x);
    if (f1 > lbl_803871F8) {
        r31 = fn_80031F94(v30.x, v30.z) - M2C_FIELD(arg0, s32 *, 0x2E0);
        f31 = fn_8015F068(r31);
        fn_8015D1C4();
        if (r31 <= 0x4000 && r31 >= -0x4000) {
            fn_8015D484(0x4000);
        } else {
            fn_8015D484(-0x4000);
        }
        fn_8015EAE8(&v20.x, &v30.x);
        f3 = lbl_80387270 * -f31;
        if (f3 < lbl_80387274) {
            f3 = lbl_80387274;
        } else if (f3 > lbl_80387278) {
            f3 = lbl_80387278;
        }
        v20.x *= f3;
        v20.y *= f3;
        v20.z *= f3;
        f1 = fn_8015ECE4(&v20.x);
        if (f1 > lbl_80387278) {
            f3 = lbl_80387278 / f1;
            v20.x *= f3;
            v20.y *= f3;
            v20.z *= f3;
        }
        fn_8015D214((u8 *) arg0 + 0x40);
        fn_8015EAE8(&v30.x, &v20.x);
        v30.x *= lbl_80385B08;
        v30.y *= lbl_80385B08;
        v30.z *= lbl_80385B08;
        M2C_FIELD(arg0, f32 *, 0x20C) += v30.x;
        M2C_FIELD(arg0, f32 *, 0x210) += v30.y;
        M2C_FIELD(arg0, f32 *, 0x214) += v30.z;
    }
    return 0;
}
