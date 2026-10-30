#include "types.h"

extern u32 fn_801E9844(u8 *, u32);
extern void MWTRACE(u32, const char *, ...);
extern u8 lbl_8021C230[];
extern u8 lbl_8021C24C[];

extern s32 fn_801EAE84(u8 *);
extern s32 fn_801EAE0C(u8 *);
extern s32 fn_801EADB4(u8 *);
extern s32 fn_801EAD5C(u8 *);
extern s32 fn_801EAD54(u8 *);
extern s32 fn_801EAD4C(u8 *);
extern s32 fn_801EAB08(u8 *);
extern s32 fn_801EA8CC(u8 *);
extern s32 fn_801EA5EC(u8 *);
extern s32 fn_801EA35C(u8 *);
extern s32 fn_801EA2AC(u8 *);
extern s32 fn_801EA08C(u8 *);
extern s32 fn_801E9FE4(u8 *);
extern s32 fn_801E9F3C(u8 *);

s32 TRKDispatchMessage(u8 *msg) {
    s32 result = 0x500;

    fn_801E9844(msg, 0);
    MWTRACE(1, (const char *) lbl_8021C230, msg[0x14]);
    switch (msg[0x14]) {
    case 1:
        result = fn_801EAE84(msg);
        break;
    case 2:
        result = fn_801EAE0C(msg);
        break;
    case 3:
        result = fn_801EADB4(msg);
        break;
    case 7:
        result = fn_801EAD5C(msg);
        break;
    case 4:
        result = fn_801EAD54(msg);
        break;
    case 5:
        result = fn_801EAD4C(msg);
        break;
    case 16:
        result = fn_801EAB08(msg);
        break;
    case 17:
        result = fn_801EA8CC(msg);
        break;
    case 18:
        result = fn_801EA5EC(msg);
        break;
    case 19:
        result = fn_801EA35C(msg);
        break;
    case 24:
        result = fn_801EA2AC(msg);
        break;
    case 25:
        result = fn_801EA08C(msg);
        break;
    case 26:
        result = fn_801E9FE4(msg);
        break;
    case 23:
        result = fn_801E9F3C(msg);
        break;
    }
    MWTRACE(1, (const char *) lbl_8021C24C, result);
    return result;
}
