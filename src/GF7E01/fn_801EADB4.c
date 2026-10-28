#include "types.h"

typedef struct {
    u32 f0;
    u8 f4;
    u8 pad5[3];
    u8 f8;
    u8 pad9[0x37];
} Buf;

extern void memset(void *, u32, u32);
extern void fn_801EDF88(void *, u32);
extern void fn_800053E0(void);

s32 fn_801EADB4(void) {
    Buf buf;
    memset(&buf, 0, 0x40);
    buf.f4 = 0x80;
    buf.f0 = 0x40;
    buf.f8 = 0;
    fn_801EDF88(&buf, 0x40);
    fn_800053E0();
    return 0;
}
