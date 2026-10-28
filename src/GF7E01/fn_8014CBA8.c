#include "types.h"

typedef struct Elem_802F8020 {
    u32 f0;         /* 0x00 */
    u32 flags;      /* 0x04 */
    s32 value;      /* 0x08 */
    u8 pad[0x54];   /* 0x0C */
} Elem_802F8020;

__declspec(section ".data") extern Elem_802F8020 lbl_802F8020[];

void fn_8014CBA8(void *arg0, s32 arg1) {
    Elem_802F8020 *e = &lbl_802F8020[*(s32 *)((u8 *)arg0 + 0x18)];

    e->value = arg1;
    e->flags |= 0x10000000;
}
