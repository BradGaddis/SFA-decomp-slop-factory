#include "types.h"

typedef struct {
    u8 pad[4];
    u32 length;
    u8 rest[0x888];
} MsgBuffer;

extern MsgBuffer lbl_80382010[3];
extern void fn_801EB6D0(MsgBuffer *);
extern void fn_801EB6C8(MsgBuffer *);
extern void fn_801EB6C0(MsgBuffer *);

s32 TRKInitializeMessageBuffers(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        fn_801EB6D0(&lbl_80382010[i]);
        fn_801EB6C8(&lbl_80382010[i]);
        lbl_80382010[i].length = 0;
        fn_801EB6C0(&lbl_80382010[i]);
    }
    return 0;
}
