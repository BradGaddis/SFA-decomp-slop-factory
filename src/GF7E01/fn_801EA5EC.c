#include "types.h"

typedef struct {
    u32 f0;
    u8 f4;
    u8 pad[3];
    u8 f8;
    u8 rest[0x37];
} Pkt;

extern u8 lbl_8021C270[];
extern void MWTRACE(u32 level, ...);
extern void *memset(void *, int, u32);
extern s32 TRKResetBuffer(void *, s32);
extern s32 fn_801E95B0(void *, Pkt *, s32);
extern s32 fn_801ECEBC(u32, u32, void *, u32 *, u32);
extern s32 fn_801EC9B0(u32, u32, void *, u32 *, u32);
extern s32 fn_801EC840(u32, u32, void *, u32 *, u32);
extern s32 fn_801EC408(u32, u32, void *, u32 *, u32);
extern s32 fn_801EDF88(void *, s32);
extern s32 TRKMessageSend(void *);

s32 fn_801EA5EC(u8 *msg) {
    u32 result;
    Pkt big;
    Pkt er;
    Pkt st;
    s32 err;
    u8 code;
    const char *trace = (const char *) lbl_8021C270;

    if (*(u16 *) (msg + 0x1C) > *(u16 *) (msg + 0x20)) {
        memset(&er, 0, 0x40);
        er.f4 = 0x80;
        er.f0 = 0x40;
        er.f8 = 0x14;
        fn_801EDF88(&er, 0x40);
        return 0;
    }
    big.f4 = 0x80;
    big.f0 = 0x468;
    TRKResetBuffer(msg, 0);
    MWTRACE(4, trace + 0x98, *(u32 *) (msg + 0x8));
    fn_801E95B0(msg, &big, 0x40);
    MWTRACE(4, trace + 0x98, *(u32 *) (msg + 0x8));
    err = fn_801ECEBC(0, 0x24, msg, &result, 1);
    MWTRACE(4, trace + 0xC0, err);
    MWTRACE(4, trace + 0x98, *(u32 *) (msg + 0x8));
    if (err == 0) {
        err = fn_801EC9B0(0, 0x21, msg, &result, 1);
    }
    MWTRACE(4, trace + 0xF8, err);
    MWTRACE(4, trace + 0x98, *(u32 *) (msg + 0x8));
    if (err == 0) {
        err = fn_801EC840(0, 0x60, msg, &result, 1);
    }
    MWTRACE(4, trace + 0x120, err);
    MWTRACE(4, trace + 0x98, *(u32 *) (msg + 0x8));
    if (err == 0) {
        err = fn_801EC408(0, 0x1F, msg, &result, 1);
    }
    MWTRACE(4, trace + 0x150, err);
    MWTRACE(4, trace + 0x98, *(u32 *) (msg + 0x8));
    if (err != 0) {
        switch (err) {
        case 0x703:
            code = 0x12;
            break;
        case 0x701:
            code = 0x14;
            break;
        case 0x702:
            code = 0x15;
            break;
        case 0x704:
            code = 0x21;
            break;
        case 0x705:
            code = 0x22;
            break;
        case 0x706:
            code = 0x20;
            break;
        default:
            code = 3;
            break;
        }
        memset(&st, 0, 0x40);
        st.f4 = 0x80;
        st.f0 = 0x40;
        st.f8 = code;
        fn_801EDF88(&st, 0x40);
        return 0;
    }
    MWTRACE(1, trace + 0x60);
    err = TRKMessageSend(msg);
    MWTRACE(1, trace + 0x80, err);
    return err;
}
