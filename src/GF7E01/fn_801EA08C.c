#include "types.h"

typedef struct {
    u32 length;          /* 0x00 */
    u8 command;          /* 0x04 */
    u8 pad05[3];
    u8 flag;             /* 0x08 */
    u8 pad09[0x0f];
    u8 type;             /* 0x18 */
    u8 pad19[3];
    u8 sub;              /* 0x1c */
    u32 lo;              /* 0x20 */
    u32 hi;              /* 0x24 */
    u8 pad28[0x18];
} Message;

extern void fn_801E9844(Message *, u32);
extern u32 fn_801EBF48(void);
extern s32 TRKTargetStopped(void);
extern void fn_801EDF88(Message *, u32);
extern u32 fn_801EC010(u32, u32);
extern u32 fn_801EBF58(u32, u32, u32);

u32 fn_801EA08C(Message *msg) {
    Message replyA;
    Message replyB;
    Message replyC;
    Message replyD;
    Message replyE;
    u32 type;
    u32 sub;
    u32 lo;
    u32 hi;
    u32 pc;

    fn_801E9844(msg, 0);
    type = msg->type;
    lo = msg->lo;
    hi = msg->hi;
    switch (type) {
    case 0:
    case 0x10:
        sub = msg->sub;
        if (sub < 1) {
            memset(&replyA, 0, 0x40);
            replyA.command = 0x80;
            replyA.length = 0x40;
            replyA.flag = 0x11;
            fn_801EDF88(&replyA, 0x40);
            return 0;
        }
        break;
    case 1:
    case 0x11:
        pc = fn_801EBF48();
        if (pc < lo || pc > hi) {
            memset(&replyB, 0, 0x40);
            replyB.command = 0x80;
            replyB.length = 0x40;
            replyB.flag = 0x11;
            fn_801EDF88(&replyB, 0x40);
            return 0;
        }
        break;
    default:
        memset(&replyC, 0, 0x40);
        replyC.command = 0x80;
        replyC.length = 0x40;
        replyC.flag = 0x12;
        fn_801EDF88(&replyC, 0x40);
        return 0;
    }
    if (!TRKTargetStopped()) {
        memset(&replyD, 0, 0x40);
        replyD.command = 0x80;
        replyD.length = 0x40;
        replyD.flag = 0x16;
        fn_801EDF88(&replyD, 0x40);
        return 0;
    }
    memset(&replyE, 0, 0x40);
    replyE.command = 0x80;
    replyE.length = 0x40;
    replyE.flag = 0x00;
    fn_801EDF88(&replyE, 0x40);
    {
    u32 r = 0;
    switch (type) {
    case 0:
    case 0x10:
        r = fn_801EC010(sub, type == 0x10);
        break;
    case 1:
    case 0x11:
        r = fn_801EBF58(lo, hi, type == 0x11);
        break;
    }
    return r;
    }
}
