#include "types.h"

typedef struct Obj Obj;
typedef struct Sub Sub;

struct Sub {
    u8 pad00[0x38];
    s16 s38;
    s16 s3A;
    f32 f3C;
    u8 pad40[4];
    s32 i44;
};

struct Obj {
    u8 pad00[0x158];
    s8 b158;
    u8 pad159[0x338 - 0x159];
    Sub *sub;
};

extern Obj *fn_800554C8(u32, s32, u32, u32);
extern void fn_80047C64(void *);
extern s32 fn_80106D18(Sub *);
extern void fn_80106FBC(void *);
extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802B2BE0;
extern const f32 lbl_803879E8;

Obj *fn_80055430(u32 arg0, u32 arg1) {
    Obj *obj;
    Sub *sub;

    obj = fn_800554C8(arg0, 2, arg1, 0);
    if (obj != NULL) {
        if (((u8 *)&lbl_802A2B60)[0x13C] == 0x16) {
            fn_80047C64(obj);
        }
        obj->sub->s3A = 0;
        obj->sub->s38 = 0;
        sub = obj->sub;
        sub->f3C = lbl_803879E8;
        obj->sub->i44 = fn_80106D18(sub);
        obj->b158 = 0;
        fn_80106FBC(&lbl_802B2BE0);
    }
    return obj;
}
