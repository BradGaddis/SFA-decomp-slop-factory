#include "types.h"


extern "C" {
__declspec(section ".data") extern u8 lbl_802A2B50[];
__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") typedef struct { u8 pad0[8]; f32 f8; u8 pad1[0x1C]; } Rec28700;
extern Rec28700 lbl_802A3050[];
extern const f32 lbl_803870B8;
extern const f32 lbl_803870F4;

extern void fn_80117AFC(s32 arg0, u32 arg1, s32 arg2, u32 arg3);
extern void fn_80119314(s32 arg0, u32 arg1, u32 arg2);
extern void fn_80029F08(u32 arg0, u32 arg1);
extern void fn_8002A890(u32 arg0, u32 arg1);
extern void fn_80115770(void *arg0, u32 arg1, f32 arg2);
extern void fn_8015E904(void *arg0, void *arg1);
extern f32 fn_80028884(s32 arg0, u32 arg1, u32 arg2, void *arg3, u8 *arg4,
                       u32 arg5);

f32 fn_80028700(u32 arg0, u32 arg1, u32 arg2, s32 arg3) {
    f32 sp8[3];
    u8 mode;

    if (arg3 < 0 || arg3 >= 0xA8) {
        return lbl_803870B8;
    }
    if (arg0 != 0 && (*(u8 *) (arg0 + 5) & 8) != 0) {
        mode = *(u8 *) (arg0 + 0xE6);
    } else if (arg0 != 0 && (*(u8 *) (arg0 + 5) & 0x20) != 0) {
        mode = 5;
    } else {
        mode = 4;
    }
    switch (arg3) {
    case 10:
        fn_80117AFC(*(s32 *) (lbl_802A2B60 + 0x18C), arg1, 0, mode);
        return lbl_803870F4;
    case 14:
        fn_80119314(*(s32 *) (lbl_802A2B60 + 0x18C), arg1, mode);
        return lbl_803870F4;
    case 12:
        fn_80029F08(arg1, mode);
        return lbl_803870F4;
    case 7:
        fn_8002A890(arg1, mode);
        return lbl_803870F4;
    case 8:
    case 9:
        fn_80115770(sp8, arg2, lbl_802A3050[arg3].f8);
        fn_8015E904(sp8, sp8);
        break;
    default:
        fn_8015E904(sp8, (void *) arg2);
        break;
    }
    return fn_80028884(*(s32 *) (lbl_802A2B60 + 0x18C), arg0, arg1, sp8,
                       lbl_802A2B50, arg3);
}
}
