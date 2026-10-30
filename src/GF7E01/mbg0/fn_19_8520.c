#include "types.h"
typedef struct { s16 a; s16 b; } Pair;
extern u8 lbl_19_bss_3F4[];
extern Pair lbl_19_bss_414[];
extern const u8 lbl_19_data_B700[];
void fn_19_8520(void) {
    u32 i;
    for (i = 0; i < 0x20; i++) {
        s16 v = (s8) lbl_19_data_B700[lbl_19_bss_3F4[i]];
        lbl_19_bss_414[i].a = v;
        lbl_19_bss_414[i].b = v;
    }
}
__declspec(section ".text") static const u8 pad[20] = {0};
