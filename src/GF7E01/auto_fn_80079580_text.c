#include "types.h"

extern u8 lbl_802A2E54[];
extern u8 lbl_802B2900[];
extern const f32 lbl_803881C0;

void fn_80094D18(s32, s32);

void fn_80079580(void)
{
    u8 *p;
    s32 i;
    s32 n;
    s8 c;

    p = *(u8 **) lbl_802B2900;
    switch (lbl_802A2E54[5]) {
    case 1:
        return;
    case 3:
        return;
    case 2:
    case 5:
        return;
    default:
        n = 0;
        n += *(s32 *) (lbl_802B2900 + 0x20);
        n += *(s32 *) (lbl_802B2900 + 0x3C);
        n += *(s32 *) (lbl_802B2900 + 0x58);
        n += *(s32 *) (lbl_802B2900 + 0x74);
        for (i = 0; i < n; i++) {
            if (*(u8 *) (p + 4) == 5) {
                c = *(s8 *) (p + 0x1FE);
                if (c != 0 && c != 0x15 && c != 0x17) {
                    fn_80094D18(*(s32 *) (p + 0x32C), 1);
                    fn_80094D18((s32) (p + 0x330), 1);
                    *(s16 *) (p + 0x360) = 1;
                    *(s16 *) (p + 0x362) = 1;
                    *(u8 *) (p + 0x1FE) = 9;
                    *(s8 *) (p + 0x1FF) = 0;
                    *(s8 *) (p + 0x367) = 1;
                    *(f32 *) (p + 0x260) = lbl_803881C0;
                }
            }
            p = *(u8 **) (p + 0x18);
        }
        break;
    }
}
