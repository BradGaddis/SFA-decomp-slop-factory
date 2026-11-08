#include "types.h"

extern void fn_8001EB38(void);
extern void fn_8002187C(void *);
extern void fn_80126650(void);
extern void memset(s32, s32, s32);
extern const f32 lbl_80386ECC;
extern const f32 lbl_80386ED0;
extern const f32 lbl_80386ED4;
extern const f32 lbl_80386ED8;
extern u8 lbl_802A2B60[];

s32 fn_8001D83C(f32 farg0, f32 farg1, f32 farg2) {
    s32 var_r31;
    u32 var_r25;
    u8 *temp_r26;

    var_r31 = 0;
    var_r25 = 0U;
    do {
        if (var_r25 < 4U) {
            temp_r26 = &lbl_802A2B60[var_r31];
            memset((s32) temp_r26, 0, 0x48);
            M2C_FIELD(temp_r26, s16 *, 8) = -1;
            M2C_FIELD(temp_r26, s8 *, 0xB) = 0;
            M2C_FIELD(temp_r26, s8 *, 0x10) = 0x3C;
            fn_8002187C(temp_r26 + 0x2C);
        }
        var_r25 += 1;
        var_r31 += 0x48;
    } while ((s32) var_r25 < 4);
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) {
        fn_8001EB38();
    } else {
        fn_80126650();
    }
    M2C_FIELD(lbl_802A2B60, f32 *, 0x198) = (f32) lbl_80386ECC;
    M2C_FIELD(lbl_802A2B60, f32 *, 0x19C) = (f32) lbl_80386ED0;
    M2C_FIELD(lbl_802A2B60, f32 *, 0x1A0) = (f32) lbl_80386ED4;
    M2C_FIELD(lbl_802A2B60, f32 *, 0x1A4) = (f32) lbl_80386ED8;
    return (s32) lbl_802A2B60;
}
