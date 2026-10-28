#include "types.h"

u32 fn_8015FD9C(u32 arg0) {
    if (arg0 < 0x824FU) {
        return (((u8) arg0 + (((arg0 >> 8U) - 0x81) * 0xBC)) - ((arg0 >> 7U) & 1)) - 0x40;
    }
    if (arg0 < 0x8260U) {
        return (((u8) arg0 + (((arg0 >> 8U) - 0x81) * 0xBC)) - ((arg0 >> 7U) & 1)) - 0x78;
    }
    if (arg0 < 0x8281U) {
        return (((u8) arg0 + (((arg0 >> 8U) - 0x81) * 0xBC)) - ((arg0 >> 7U) & 1)) - 0x7F;
    }
    if (arg0 < 0x829FU) {
        return (((u8) arg0 + (((arg0 >> 8U) - 0x81) * 0xBC)) - ((arg0 >> 7U) & 1)) - 0x85;
    }
    if (arg0 < 0x8340U) {
        return (((u8) arg0 + (((arg0 >> 8U) - 0x81) * 0xBC)) - ((arg0 >> 7U) & 1)) - 0x89;
    }
    return (((u8) arg0 + (((arg0 >> 8U) - 0x81) * 0xBC)) - ((arg0 >> 7U) & 1)) - 0x94;
}
