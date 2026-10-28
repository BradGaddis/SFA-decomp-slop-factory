#include "types.h"

void fn_801BCF9C(void) {
    asm {
        li r0, 4
        oris r0, r0, 4
        mtspr GQR4, r0
        li r0, 4
        oris r0, r0, 7
        mtspr GQR3, r0
        li r0, 0x3f04
        oris r0, r0, 0x3f07
        mtspr GQR5, r0
    }
}
