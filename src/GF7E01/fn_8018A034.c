#include "types.h"
extern const f64 lbl_8038AF90;
extern u8 lbl_802FCB48[];
typedef struct { u8 pad00[4]; f32 f04; u8 pad08[4]; u8 state; u8 pad0D[3]; s32 timer; f32 reset; f32 rate; u8 pad1C[4]; } Entry;
s32 fn_8018A034(s32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if ((s32) ((Entry *) lbl_802FCB48)[i].state == 2) {
            ((Entry *) lbl_802FCB48)[i].timer -= arg0;
            if (((Entry *) lbl_802FCB48)[i].timer <= 0) {
                ((Entry *) lbl_802FCB48)[i].f04 = ((Entry *) lbl_802FCB48)[i].reset;
                ((Entry *) lbl_802FCB48)[i].state = 1;
            } else {
                ((Entry *) lbl_802FCB48)[i].f04 = ((Entry *) lbl_802FCB48)[i].rate * (f32)arg0 + ((Entry *) lbl_802FCB48)[i].f04;
            }
        }
    }
    return 0;
}
