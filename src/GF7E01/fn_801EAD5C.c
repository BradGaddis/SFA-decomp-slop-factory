#include "types.h"

typedef struct {
    u32 field_0;
    u8 field_4;
    u8 pad_5[3];
    u8 field_8;
    u8 pad_9[0x37];
} UnkBuf;

extern void memset(void *dst, u8 val, u32 len);
extern void fn_801EDF88(void *buf, u32 len);
extern void fn_801EDC18(void);

s32 fn_801EAD5C(void) {
    UnkBuf buf;

    memset(&buf, 0, 0x40);
    buf.field_4 = 0x80;
    buf.field_0 = 0x40;
    buf.field_8 = 0;
    fn_801EDF88(&buf, 0x40);
    fn_801EDC18();
    return 0;
}
