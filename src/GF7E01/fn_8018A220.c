#include "types.h"

typedef struct {
    u8 pad0[0xC];
    s8 fC;
    u8 pad1[0x13];
} Entry;

__declspec(section ".data") extern Entry lbl_802FCB48[];

u32 fn_8018A220(s32 i) {
    if (lbl_802FCB48[i].fC == 0 || i >= 0x20 || i < 0) {
        return 0U;
    }
    return 1U;
}
