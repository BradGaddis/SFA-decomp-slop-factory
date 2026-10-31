#include "types.h"

typedef struct Slot {
    u8 pad_00[0x4C];
    void (*callback)(s32, s32, s32);
    s32 user;
    s32 state;
    u8 pad_58[4];
} Slot;

extern Slot lbl_803358E8[16];

s32 DVDGetCommandBlockStatus(Slot *slot);
u32 fn_801978B8(void);
void fn_801978C0(void);

s32 fn_801954A4(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        Slot *slot = &lbl_803358E8[i];

        if (slot->state == 1) {
            s32 kind = DVDGetCommandBlockStatus(slot);
            s32 err = 0;

            switch (kind) {
            case -1: err = -7; break;
            case 4: err = -2; break;
            case 5: err = -3; break;
            case 6: err = -4; break;
            case 11: break;
            }

            if (err != 0 && slot->callback != NULL) {
                slot->callback(i, err, slot->user);
            }
        }
    }

    if (fn_801978B8() != 0) {
        fn_801978C0();
    }
    return 0;
}
