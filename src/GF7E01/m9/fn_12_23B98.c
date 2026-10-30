#include "types.h"

typedef struct { u8 pad[0x1C8]; s16 f1C8; } Self;

extern u8 lbl_802A2B60[];
extern u8 lbl_12_data_DE0[];
extern const f32 lbl_12_rodata_D54;

extern void fn_80162610(s32);
extern void fn_80016D70(s32, void*, f32);
extern void fn_8001FD28();
extern void fn_8001FCF0();

void fn_12_23B98(void* arg) {
    Self* s = (Self*)arg;
    if ((*(u16*)((u8*)lbl_802A2B60 + 0x14A) & 0x100) == 0) {
        fn_80162610(1);
        if (s->f1C8 == 0) {
            fn_80016D70(*(s16*)((u8*)lbl_12_data_DE0 + 0xE), (u8*)s + 0x15C, lbl_12_rodata_D54);
            fn_8001FD28(s);
            fn_80016D70(*(s16*)((u8*)lbl_12_data_DE0 + 0x1E), (u8*)s + 0x18C, lbl_12_rodata_D54);
            fn_8001FCF0(s);
        }
    }
}
