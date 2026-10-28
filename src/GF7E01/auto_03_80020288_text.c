#include "types.h"

void fn_80020288(u8* self, u32 n) {
    self[4] = n;

    switch (n) {
    case 0:
        self[5] = 0;
        break;
    case 1:
        self[5] = 1;
        break;
    case 2:
        self[5] = 3;
        break;
    case 3:
        self[5] = 7;
        break;
    case 5:
        self[5] = 0xF;
        break;
    case 6:
    case 7:
        self[5] = 0x1F;
        break;
    case 9:
        self[5] = 0x43;
        break;
    case 4:
        self[5] = 0x27;
        break;
    default:
        self[5] = 0;
        break;
    }
}
