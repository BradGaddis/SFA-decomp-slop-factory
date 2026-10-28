#include "types.h"

typedef struct {
    f32 f0;
    u32 f4;
} Entry;

typedef struct {
    u32 count;
    u8 pad[0x18];
    Entry *entries;
} Table;

extern Table lbl_802FBAC0;
extern u32 lbl_80386A44;
extern u32 fn_80175858(u32);

void fn_80176BF0(f32 v) {
    u32 r;

    if (lbl_802FBAC0.count < lbl_80386A44) {
        r = fn_80175858(lbl_802FBAC0.count);
        if (r != 0) {
            lbl_802FBAC0.entries[lbl_802FBAC0.count].f0 = v;
            lbl_802FBAC0.entries[lbl_802FBAC0.count].f4 = r;
            lbl_802FBAC0.count++;
        }
    }
}
