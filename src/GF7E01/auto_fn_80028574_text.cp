#include "types.h"

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[0x1C];
} Table_802A3050;

typedef struct {
    u8 pad[0x18C];
    u32 f18C;
} Global_802A2B60;

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0xE0];
    u8 fE6;
} Obj_28574;

extern "C" {

__declspec(section ".data") extern u8 lbl_802A2B60;
__declspec(section ".data") extern Table_802A3050 lbl_802A3050[];
extern const f32 lbl_803870B8;
extern const f32 lbl_803870F4;

extern f32 fn_80028884(u32, void*, u32, void*, void*, s32);
extern void fn_80029F08(u32, u8);
extern void fn_8002A890(u32, u8);
extern void fn_80115770(f32*, void*, f32);
extern void fn_80117AFC(u32, u32, s32, u8);
extern void fn_80119314(u32, u32, u8);
extern void fn_8015E904(f32*, void*);

f32 fn_80028574(Obj_28574* arg0, u8* arg1, u32 arg2, s32 arg3) {
    f32 sp8[3];
    u32 var;

    if (arg3 < 0 || arg3 >= 0xA8) {
        return lbl_803870B8;
    }

    if (arg0 != NULL && (arg0->f5 & 8)) {
        var = arg0->fE6;
    } else if (arg0 != NULL && (arg0->f5 & 0x20)) {
        var = 5;
    } else {
        var = 4;
    }

    switch (arg3) {
    case 10:
        fn_80117AFC(((Global_802A2B60*) &lbl_802A2B60)->f18C, arg2, 0, var);
        return lbl_803870F4;
    case 14:
        fn_80119314(((Global_802A2B60*) &lbl_802A2B60)->f18C, arg2, var);
        return lbl_803870F4;
    case 12:
        fn_80029F08(arg2, var);
        return lbl_803870F4;
    case 7:
        fn_8002A890(arg2, var);
        return lbl_803870F4;
    case 8:
    case 9:
        fn_80115770(sp8, arg1 + 4, lbl_802A3050[arg3].f8);
        fn_8015E904(sp8, sp8);
        break;
    default:
        fn_8015E904(sp8, arg1 + 4);
        break;
    }

    return fn_80028884(((Global_802A2B60*) &lbl_802A2B60)->f18C, arg0, arg2, sp8,
                       arg1 + 0x10, arg3);
}

}
