#include "types.h"

typedef struct Msg {
    u8 pad_00[0x14];
    u8 unk_14;
} Msg;

extern char lbl_8021C230[];
extern char lbl_8021C24C[];

void TRKSetBufferPosition(Msg *msg, s32 x);
void MWTRACE(s32 level, char *fmt, ...);
s32 fn_801E9F3C(Msg *msg);
s32 TRKDoStop(Msg *msg);
s32 fn_801EA08C(Msg *msg);
s32 TRKDoContinue(Msg *msg);
s32 fn_801EA35C(Msg *msg);
s32 fn_801EA5EC(Msg *msg);
s32 fn_801EA8CC(Msg *msg);
s32 fn_801EAB08(Msg *msg);
s32 fn_801EAD4C(Msg *msg);
s32 fn_801EAD54(Msg *msg);
s32 fn_801EAD5C(Msg *msg);
s32 fn_801EADB4(Msg *msg);
s32 fn_801EAE0C(Msg *msg);
s32 fn_801EAE84(Msg *msg);

s32 TRKDispatchMessage(Msg *msg) {
    s32 err = 0x500;

    TRKSetBufferPosition(msg, 0);
    MWTRACE(1, lbl_8021C230, msg->unk_14);

    switch (msg->unk_14) {
    case 1:
        err = fn_801EAE84(msg);
        break;
    case 2:
        err = fn_801EAE0C(msg);
        break;
    case 3:
        err = fn_801EADB4(msg);
        break;
    case 7:
        err = fn_801EAD5C(msg);
        break;
    case 4:
        err = fn_801EAD54(msg);
        break;
    case 5:
        err = fn_801EAD4C(msg);
        break;
    case 16:
        err = fn_801EAB08(msg);
        break;
    case 17:
        err = fn_801EA8CC(msg);
        break;
    case 18:
        err = fn_801EA5EC(msg);
        break;
    case 19:
        err = fn_801EA35C(msg);
        break;
    case 24:
        err = TRKDoContinue(msg);
        break;
    case 25:
        err = fn_801EA08C(msg);
        break;
    case 26:
        err = TRKDoStop(msg);
        break;
    case 23:
        err = fn_801E9F3C(msg);
        break;
    }

    MWTRACE(1, lbl_8021C24C, err);
    return err;
}
