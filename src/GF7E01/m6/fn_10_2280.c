#include "types.h"

void* memcpy(void* dst, const void* src, u32 num);

extern u8* lbl_10_bss_0;
extern u8* lbl_80385B10;

void fn_10_2280(void* src, void* info, s16 value) {
    if (lbl_80385B10 != NULL) {
        *(s16*)(lbl_10_bss_0 + 0x12C) = value;
        memcpy(lbl_80385B10 + 0x40, src, 0xC);
        *(s32*)(lbl_80385B10 + 0x50) = *(u16*)((u8*)info + 0);
        *(s32*)(lbl_80385B10 + 0x54) = *(u16*)((u8*)info + 2);
        *(s32*)(lbl_80385B10 + 0x58) = *(u16*)((u8*)info + 4);
        if (*(s8*)(lbl_10_bss_0 + 0x78) == 0) {
            memcpy(lbl_10_bss_0 + 0x200, src, 0xC);
            *(s32*)(lbl_10_bss_0 + 0x230) = *(u16*)((u8*)info + 0);
            *(s32*)(lbl_10_bss_0 + 0x234) = *(u16*)((u8*)info + 2);
            *(s32*)(lbl_10_bss_0 + 0x238) = *(u16*)((u8*)info + 4);
        }
    }
}
