#include "types.h"
typedef struct { s16 a; s16 b; } Pair;
extern u8 lbl_21_bss_3F4[];
extern Pair lbl_21_bss_414[];
extern const u8 lbl_21_data_7708[];
void fn_21_8540(void) {
    u32 i;
    for (i = 0; i < 0x20; i++) {
        s16 v = (s8) lbl_21_data_7708[lbl_21_bss_3F4[i]];
        lbl_21_bss_414[i].a = v;
        lbl_21_bss_414[i].b = v;
    }
}
__declspec(section ".text") static const u8 pad[20] = {0};
