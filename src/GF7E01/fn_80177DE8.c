#include "types.h"

typedef struct {
    u8 pad[0xBC];
    u32 field_BC;
} Unk802FBAE0;   /* size 0xC0 */

extern Unk802FBAE0 lbl_802FBAE0[];

void fn_80177DE8(u32 arg0, u32 arg1) {
    if (arg0 < 8U) {
        if (arg1 == 0) {
            lbl_802FBAE0[arg0].field_BC = arg1;
            return;
        }
        lbl_802FBAE0[arg0].field_BC = 1;
    }
}
