#include "types.h"

typedef struct {
    u8 pad00[0xE7];
    u8 b[3];        /* 0xE7 */
    u8 pad01[0x1FA - 0xEA];
    s8 flag;        /* 0x1FA */
    u8 pad02[0x21A - 0x1FB];
    s16 arr[17];    /* 0x21A */
} UnkStruct800796A4;

typedef struct {
    s16 arr[17];    /* 0x00 */
    u8 b[3];        /* 0x22 */
} UnkStruct802BF8B8;

extern "C" u32 fn_800797EC(u32 arg0);
extern "C" void fn_80084D5C(void *, u32, u32);

__declspec(section ".data") extern u8 lbl_802A2B60;
__declspec(section ".data") extern UnkStruct802BF8B8 lbl_802BF8B8;
extern "C" s8 lbl_80385EB1;

extern "C" u32 fn_800796A4(u32 arg0) {
    UnkStruct800796A4 *s;
    s32 i;

    s = (UnkStruct800796A4 *) fn_800797EC(arg0);
    if ((*(u8 *) ((u8 *) &lbl_802A2B60 + 0x13D) == 0) && (lbl_80385EB1 != 0) &&
        (s->flag == 0)) {
        for (i = 0; i < 17; i++) {
            s->arr[i] = lbl_802BF8B8.arr[i];
        }
        for (i = 0; i < 3; i++) {
            s->b[i] = lbl_802BF8B8.b[i];
        }
        fn_80084D5C((void *) s, 3, 0);
    }
    return (u32) s;
}
