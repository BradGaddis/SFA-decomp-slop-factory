#include "types.h"

typedef struct {
    u8 pad[0x90];
    s32 unk90;
    s32 unk94;
    u32 unk98;
    s32 unk9C;
    f32 unkA0;
    f32 unkA4;
    f32 unkA8;
    f32 unkAC;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    f32 unkC0;
} Unk80113B30;


__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A4D8;
extern const f32 lbl_8038A4DC;
extern f32 lbl_8038A52C;
extern const f32 lbl_8038A530;
extern const f32 lbl_8038A534;
extern const f32 lbl_8038A538;
extern const f32 lbl_8038A53C;
extern const f32 lbl_8038A540;
extern const f32 lbl_8038A544;
extern const f32 lbl_8038A548;
extern const f32 lbl_8038A54C;
extern const f32 lbl_8038A550;

extern M2C_UNK jumptable_8025F564;
extern M2C_UNK jumptable_8025F548;
extern "C" f32 fn_800317AC(s32, f32, f32, f32);

extern "C" void fn_80113B30(Unk80113B30 *arg0) {
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        return;
    }
    switch (arg0->unk90) {
    case 2:
        switch (arg0->unk98) {
        case 0:
            arg0->unkA0 = (f32) lbl_8038A4D8;
            arg0->unkBC = (f32) lbl_8038A4D8;
            arg0->unkC0 = (f32) lbl_8038A4D8;
            arg0->unk9C = 1;
            arg0->unkA8 = (f32) lbl_8038A4D8;
            arg0->unkB0 = (f32) lbl_8038A4D8;
            arg0->unk98 = arg0->unk98 + 1;
            /* fallthrough */
        case 1:
            arg0->unkA0 = (f32) (arg0->unkA0 + lbl_80385B08);
            if (arg0->unkA0 >= lbl_8038A4DC) {
                arg0->unkA0 = (f32) lbl_8038A4D8;
                arg0->unkBC = (f32) lbl_8038A4DC;
                arg0->unk98 = arg0->unk98 + 1;
            } else {
                arg0->unkBC = (f32) arg0->unkA0;
            }
            break;
        case 2:
            arg0->unkA8 = (f32) ((lbl_8038A52C * lbl_80385B00) + arg0->unkA8);
            if (arg0->unkA8 > (f32) lbl_8038A530) {
                arg0->unkA0 = (f32) lbl_8038A4D8;
                arg0->unk98 = arg0->unk98 + 1;
            }
            break;
        case 3:
            arg0->unkA0 = (f32) (arg0->unkA0 + lbl_80385B08);
            if (arg0->unkA0 >= lbl_8038A534) {
                arg0->unkA0 = (f32) lbl_8038A4D8;
                arg0->unkC0 = (f32) lbl_8038A4DC;
                arg0->unk98 = arg0->unk98 + 1;
            } else {
                arg0->unkC0 = (f32) (arg0->unkA0 * lbl_8038A538);
            }
            break;
        case 4:
            arg0->unkA0 = (f32) (arg0->unkA0 + lbl_80385B08);
            if (arg0->unkA0 > lbl_8038A4DC) {
                arg0->unkA0 = (f32) lbl_8038A4DC;
                arg0->unk98 = arg0->unk98 + 1;
            }
            break;
        case 5:
            arg0->unkA0 = (f32) (arg0->unkA0 - lbl_80385B08);
            if (arg0->unkA0 <= lbl_8038A4D8) {
                arg0->unkA0 = (f32) lbl_8038A4D8;
                arg0->unk94 = 0;
                arg0->unk98 = arg0->unk98 + 1;
            }
            arg0->unkC0 = (f32) arg0->unkA0;
            break;
        case 6:
            arg0->unkA0 = (f32) (arg0->unkA0 + lbl_80385B08);
            if (arg0->unkA0 >= lbl_8038A4DC) {
                arg0->unkA0 = (f32) lbl_8038A4D8;
                arg0->unk90 = 0;
                arg0->unk98 = 0U;
                arg0->unk9C = 0;
            }
            break;
        }
        break;
    case 1:
        switch (arg0->unk98) {
        case 0:
            if ((s32) arg0->unk9C == 0) {
                arg0->unkA0 = (f32) arg0->unkA4;
                arg0->unk9C = 1;
            }
            arg0->unkA0 = (f32) (arg0->unkA0 - lbl_80385B08);
            if (arg0->unkA0 <= lbl_8038A4D8) {
                arg0->unk98 = arg0->unk98 + 1;
                arg0->unk9C = 0;
            }
            break;
        case 1:
            if ((s32) arg0->unk9C == 0) {
                arg0->unkA8 = (f32) lbl_8038A530;
                arg0->unkAC = (f32) lbl_8038A53C;
                arg0->unkB0 = (f32) lbl_8038A53C;
                arg0->unkB4 = (f32) lbl_8038A540;
                arg0->unkB8 = (f32) lbl_8038A540;
                arg0->unkBC = (f32) lbl_8038A4D8;
                arg0->unkC0 = (f32) lbl_8038A4D8;
                arg0->unk9C = 1;
            }
            arg0->unkA8 = fn_800317AC(0x44C, arg0->unkA8, lbl_8038A544, lbl_8038A4DC);
            if (arg0->unkA8 <= lbl_8038A544) {
                arg0->unkA8 = (f32) lbl_8038A544;
                arg0->unk98 = arg0->unk98 + 1;
                arg0->unk9C = 0;
            }
            break;
        case 2:
            arg0->unkB4 = (f32) -((lbl_8038A548 * lbl_80385B08) - arg0->unkB4);
            arg0->unkBC = (f32) ((lbl_8038A54C * lbl_80385B08) + arg0->unkBC);
            if (arg0->unkB4 <= lbl_8038A4DC) {
                arg0->unkB4 = (f32) lbl_8038A4DC;
                arg0->unkBC = (f32) lbl_8038A4DC;
                arg0->unk98 = arg0->unk98 + 1;
            }
            break;
        case 3:
            if ((s32) arg0->unk9C == 0) {
                arg0->unkA0 = (f32) lbl_8038A550;
                arg0->unk9C = 1;
            }
            arg0->unkA0 = (f32) (arg0->unkA0 - lbl_80385B08);
            if (arg0->unkA0 <= lbl_8038A4D8) {
                arg0->unk98 = arg0->unk98 + 1;
                arg0->unk9C = 0;
            }
            break;
        case 4:
            arg0->unkB8 = (f32) -((lbl_8038A548 * lbl_80385B08) - arg0->unkB8);
            arg0->unkC0 = (f32) ((lbl_8038A54C * lbl_80385B08) + arg0->unkC0);
            if (arg0->unkB8 <= lbl_8038A4DC) {
                arg0->unkB8 = (f32) lbl_8038A4DC;
                arg0->unkC0 = (f32) lbl_8038A4DC;
                arg0->unk98 = arg0->unk98 + 1;
            }
            break;
        case 5:
            if ((s32) arg0->unk9C == 0) {
                arg0->unkA0 = (f32) lbl_8038A534;
                arg0->unk9C = 1;
            }
            arg0->unkA0 = (f32) (arg0->unkA0 - lbl_80385B08);
            if (arg0->unkA0 <= lbl_8038A4D8) {
                arg0->unkA0 = (f32) lbl_8038A4DC;
                arg0->unk98 = arg0->unk98 + 1;
            }
            break;
        case 6:
            arg0->unkA0 = (f32) (arg0->unkA0 - lbl_80385B08);
            if (arg0->unkA0 <= lbl_8038A4D8) {
                arg0->unk90 = 0;
                arg0->unk94 = 0;
                arg0->unk98 = 0U;
                arg0->unk9C = 0;
            }
            arg0->unkBC = (f32) arg0->unkA0;
            break;
        }
        break;
    case 3:
        switch (arg0->unk98) {
        case 0:
            if ((s32) arg0->unk9C == 0) {
                arg0->unkA0 = (f32) arg0->unkA4;
                arg0->unkBC = (f32) lbl_8038A4D8;
                arg0->unk9C = 1;
            }
            arg0->unkA0 = (f32) (arg0->unkA0 - lbl_80385B08);
            if (arg0->unkA0 <= lbl_8038A4D8) {
                arg0->unk98 = arg0->unk98 + 1;
                arg0->unkA0 = (f32) lbl_8038A4D8;
                arg0->unk9C = 0;
            }
            break;
        case 1:
            arg0->unkA0 = (f32) (arg0->unkA0 + lbl_80385B08);
            if (arg0->unkA0 >= lbl_8038A534) {
                arg0->unk98 = arg0->unk98 + 1;
            }
            arg0->unkBC = (f32) (arg0->unkA0 * lbl_8038A538);
            break;
        case 2:
            arg0->unkA0 = (f32) lbl_8038A4D8;
            arg0->unkBC = (f32) lbl_8038A4DC;
            arg0->unk98 = arg0->unk98 + 1;
            /* fallthrough */
        case 3:
            arg0->unkA0 = (f32) (arg0->unkA0 + lbl_80385B08);
            if (arg0->unkA0 > lbl_8038A4DC) {
                arg0->unkA0 = (f32) lbl_8038A534;
                arg0->unk98 = arg0->unk98 + 1;
            }
            break;
        case 4:
            arg0->unkA0 = (f32) (arg0->unkA0 - lbl_80385B08);
            if (arg0->unkA0 < lbl_8038A4D8) {
                arg0->unk90 = 0;
                arg0->unk94 = 0;
                arg0->unk98 = 0U;
                arg0->unk9C = 0;
            }
            arg0->unkBC = (f32) (arg0->unkA0 * lbl_8038A538);
            break;
        }
        break;
    }
}
