#include "types.h"

typedef struct {
    u8 pad[0x88];
    u32 count;
} Mgr;

extern Mgr lbl_8029E460;
extern u32 lbl_80385C80;

void *memcpy(void *, void *, u32);
void *memset(void *, int, u32);

void fn_8001CAF8(s32 arg0) {
    s32 n;
    s32 i;
    u8 *dst;

    if (lbl_8029E460.count == 0) {
        return;
    }
    if (arg0 < 0 || arg0 >= 0x14) {
        return;
    }
    n = 0x13 - arg0;
    dst = (u8 *)(lbl_80385C80 + arg0 * 0x1B4);
    memcpy(dst, dst + 0x1B4, n * 0x1B4);
    lbl_8029E460.count = lbl_8029E460.count - 1;
    memset((u8 *)(lbl_80385C80 + lbl_8029E460.count * 0x1B4), 0,
           (0x14 - lbl_8029E460.count) * 0x1B4);
    for (i = 0; i < lbl_8029E460.count; i++) {
        memcpy((u8 *)(lbl_80385C80 + i * 0x1B4 + arg0 * 4 + 0x78),
               (u8 *)(lbl_80385C80 + i * 0x1B4 + arg0 * 4 + 0x7C), n * 4);
        memset((u8 *)(lbl_80385C80 + i * 0x1B4 + 0xC4), 0, 4);
    }
}
