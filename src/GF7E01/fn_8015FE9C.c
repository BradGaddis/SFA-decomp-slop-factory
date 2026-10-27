#include "types.h"

u32 fn_8015FE9C(u32 arg0, u32 arg1, u32 arg2) {
    return (((u8) arg0 + (((arg0 >> 8U) - 0x81) * 0xBC)) - ((arg0 >> 7U) & 1)) - 0x5C2;
}
