#include "types.h"

typedef struct { u8 pad[0x326]; s16 f326; s16 f328; } Self;

extern u8 lbl_802A2B60[];
extern u8 lbl_12_data_D70[];
extern const f32 lbl_12_rodata_D54;

extern void fn_80162610(s32);
extern void fn_80016D70(s32, void*, f32);
extern void fn_8001FD28();
extern void fn_8001FCF0();

void fn_12_24658(void* arg) {
    Self* s = (Self*)arg;
    s32 i;
    if ((*(u16*)((u8*)lbl_802A2B60 + 0x14A) & 0x100) == 0) {
        fn_80162610(1);
        if (s->f328 == 0) {
            fn_80016D70(*(s16*)((u8*)lbl_12_data_D70 + 0xE), (u8*)s + 0x1C4, lbl_12_rodata_D54);
        }
        fn_8001FD28(s);
        for (i = 1; i < 7; i++) {
            if (s->f326 == 0) {
                fn_80016D70(*(s16*)((u8*)lbl_12_data_D70 + 0xE + i * 0x10),
                            (u8*)s + 0x1C4 + i * 0x30, lbl_12_rodata_D54);
            }
        }
        fn_8001FCF0(s);
    }
}
