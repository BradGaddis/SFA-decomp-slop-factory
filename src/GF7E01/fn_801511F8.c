#include "types.h"

u32 memcpy(void *, void *, u32);
M2C_UNK *__CARDPutControlBlock(u32, u32);
__declspec(section ".data") extern M2C_UNK lbl_802F9820;

typedef struct {
    u8 pad[0x80];
    s32 f80;
    u32 pad84;
    u32 f88;
    u8 pad2[0xD0-0x8C];
    u32 fd0;
    u32 padD4;
    void (*fd8)(u32, u32);
} Ent;

void fn_801511F8(u32 arg0, s32 arg1) {
    Ent *base = (Ent *) ((u8 *) &lbl_802F9820 + (arg0 * 0x110));
    void (*temp_r0)(u32, u32);
    u32 temp_r4;
    u32 temp_r5;

    if (arg1 >= 0) {
        temp_r4 = base->f80 + 0x6000;
        temp_r5 = base->f80 + 0x8000;
        if ((u32) base->f88 == temp_r4) {
            base->f88 = temp_r5;
            memcpy((void *) temp_r5, (void *) temp_r4, 0x2000);
        } else {
            base->f88 = temp_r4;
            memcpy((void *) temp_r4, (void *) temp_r5, 0x2000);
        }
    }
    if (base->fd0 == 0U) {
        __CARDPutControlBlock((u32) base, arg1);
    }
    temp_r0 = base->fd8;
    if (temp_r0 != NULL) {
        base->fd8 = NULL;
        temp_r0(arg0, arg1);
    }
}
