#include "types.h"

extern u8 lbl_8_data_1334[];
extern u8 lbl_8_data_128C[];
extern u8 lbl_8_data_11E4[];
extern u8 lbl_8_data_1778[];

void fn_8_49698(u8 *obj, s32 a, u8 b) {
    volatile u8 tmp[8];

    *(void **)obj = (void *)lbl_8_data_1334;
    *(void **)obj = (void *)lbl_8_data_128C;
    *(s32 *)(obj + 4) = 0;
    *(void **)obj = (void *)lbl_8_data_11E4;
    *(s32 *)(obj + 8) = 0;
    *(s32 *)(obj + 12) = 0;
    *(u8 *)(obj + 16) = tmp[0];
    *(void **)(obj + 20) = obj + 12;
    *(void **)obj = (void *)lbl_8_data_1778;
    *(s32 *)(obj + 24) = a;
    *(u8 *)(obj + 28) = b;
    *(s32 *)(obj + 32) = 0;
    *(s32 *)(obj + 36) = 0;
    *(s32 *)(obj + 40) = 0;
    *(s32 *)(obj + 44) = 0;
    *(s32 *)(obj + 48) = 0;
    *(u8 *)(obj + 52) = tmp[4];
    *(void **)(obj + 56) = obj + 48;
}
