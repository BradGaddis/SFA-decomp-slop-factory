#include "types.h"

typedef struct {
    s16 f00;               /* 0x00 */
    s16 f02;               /* 0x02 */
    u8 pad04[8];           /* 0x04 */
    s16 f0C;               /* 0x0C */
    u8 pad0E[0x0C];        /* 0x0E */
    s16 f1A;               /* 0x1A */
    u8 pad1C[2];           /* 0x1C */
    s16 f1E;               /* 0x1E */
    u8 pad20[8];           /* 0x20 */
} Def;                     /* 0x28 */

typedef struct {
    u8 pad00[0x1C];        /* 0x00 */
    f32 f1C;               /* 0x1C */
    f32 f20;               /* 0x20 */
    u32 f24;               /* 0x24 */
    u8 pad28[0x18];        /* 0x28 */
    f32 f40;               /* 0x40 */
    u8 f44;                /* 0x44 */
    u8 pad45[3];           /* 0x45 */
    u32 f48;               /* 0x48 */
    s16 f4C;               /* 0x4C */
    u8 f4E;                /* 0x4E */
    u8 pad4F[0x25];        /* 0x4F */
    u32 f74;               /* 0x74 */
    s16 f78;               /* 0x78 */
} Inst;

__declspec(section ".data") extern Def lbl_802A3050[];
extern "C" const f32 lbl_803870BC;
extern "C" const f32 lbl_803870E8;

extern "C" void fn_8015E874(void *, void *, void *);
extern "C" void fn_8015E8DC(void *, void *, f32);
extern "C" void fn_8015E904(void *, void *);

extern "C" void fn_80027AD4(Inst *obj, u32 arg1, u32 arg2, void *arg3, void *arg4, s32 arg5) {
    Def *d;
    s32 idx;

    if ((idx = arg5) < 0 || idx >= 0xA8) {
        idx = 0;
    }
    d = &lbl_802A3050[idx];
    fn_8015E8DC(obj, arg4, (f32)d->f1E / lbl_803870E8);
    fn_8015E874(obj, obj, arg3);
    obj->f74 = idx;
    fn_8015E904((u8 *)obj + 0x10, arg4);
    obj->f1C = (f32)d->f00 / lbl_803870BC;
    obj->f20 = (f32)d->f02 / obj->f1C;
    obj->f78 = (s16)arg2;
    obj->f24 = arg1;
    obj->f4C = (s16)idx;
    obj->f4E = (s8)arg2;
    obj->f44 = 3;
    obj->f40 = (f32)d->f0C / lbl_803870E8;
    obj->f48 = ~(d->f1A | d->f1A) & 0x7F0;
    if ((u16)arg2 < 4) {
        obj->f48 &= ~(1 << (u16)arg2);
        return;
    }
    if ((u16)arg2 == 5) {
        obj->f48 &= 0xFFFFFEFF;
    }
}
