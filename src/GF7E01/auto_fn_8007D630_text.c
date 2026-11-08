#include "types.h"

typedef struct { u8 pad0[0x14]; s16 f14; u8 pad1[0xBC - 0x16]; } Elem7D;
__declspec(section ".data") extern Elem7D lbl_8029B2F0[];
extern f32 lbl_80385B00;
extern const f32 lbl_80388228;
extern const f32 lbl_80388240;
extern f32 lbl_80388250;
extern f32 lbl_8038825C;
extern const f32 lbl_80388264;
extern const f32 lbl_8038826C;
extern const f32 lbl_80388270;
extern const f32 lbl_80388274;
extern f32 lbl_80388278;
extern f32 lbl_8038827C;
extern f32 lbl_80388280;

void fn_8007D630(void *arg0) {
    f32 dt = lbl_80385B00;
    f32 temp_f6;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r6;
    s16 temp_r8;
    s16 *pf;
    s16 var_r4;
    s16 var_r4_2;
    s16 var_r5;
    s16 var_r5_2;
    s32 var_r5_3;
    s16 var_r6;

    if (((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x115) == 0)) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x117) != 0) {
            temp_r5 = M2C_FIELD(arg0, s16 *, 0x1E0);
            M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) -((dt * (lbl_80388250 * (f32) (temp_r5 - M2C_FIELD(arg0, s16 *, 0x39E)))) - (f32) temp_r5);
        } else {
            temp_r0 = M2C_FIELD(arg0, s16 *, 0x1E0);
            M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((dt * (lbl_80388270 * (((lbl_80388274 * (f32) M2C_FIELD(arg0, s16 *, 0x122)) + (f32) M2C_FIELD(arg0, s16 *, 0x39E)) - (f32) temp_r0))) + (f32) temp_r0);
        }
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x1E0);
        if (temp_r0_2 > 0x3000) {
            M2C_FIELD(arg0, s16 *, 0x1E0) = 0x3000;
        } else if (temp_r0_2 < -0x3000) {
            M2C_FIELD(arg0, s16 *, 0x1E0) = -0x3000;
        }
        M2C_FIELD(arg0, s16 *, 0x1E2) = (s16) ((lbl_80388278 * (lbl_8038827C * ((f32) M2C_FIELD(arg0, s16 *, 0x120) * dt))) + (f32) M2C_FIELD(arg0, s16 *, 0x1E2));
        M2C_FIELD(arg0, s16 *, 0x1E4) = 0;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
        pf = (s16 *)(void *)arg0;
        temp_f6 = dt * (lbl_8038825C * (f32) lbl_8029B2F0[(s8) M2C_FIELD(arg0, u8 *, 0x1FA)].f14);
        var_r4 = (s16) (((f32) M2C_FIELD(arg0, s16 *, 0x122) * temp_f6) + (f32) M2C_FIELD(arg0, s16 *, 0x1E6));
        temp_r8 = M2C_FIELD(arg0, s16 *, 0x1E6);
        if (var_r4 < -0x3000) {
            var_r4 = -0x3000;
        }
        if (var_r4 > 0x3000) {
            var_r4 = 0x3000;
        }
        M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) ((lbl_80388264 * (dt * (f32) (var_r4 - temp_r8))) + (f32) pf[0x1E6 / 2]);
        temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x156);
        M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388264 * (dt * (f32) (s16) ((s32) (((f32) M2C_FIELD(arg0, s16 *, 0x120) * temp_f6) + (f32) temp_r5_2) - temp_r5_2)));
        temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x1EA);
        M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) ((lbl_8038826C * ((f32) -temp_r0_3 * dt)) + (f32) temp_r0_3);
        M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) M2C_FIELD(arg0, s16 *, 0x1E6);
        M2C_FIELD(arg0, s16 *, 0x1E2) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x1E8));
        M2C_FIELD(arg0, s16 *, 0x398) = (s16) M2C_FIELD(arg0, s16 *, 0x154);
        M2C_FIELD(arg0, s16 *, 0x39A) = (s16) M2C_FIELD(arg0, s16 *, 0x156);
        M2C_FIELD(arg0, s16 *, 0x39C) = (s16) M2C_FIELD(arg0, s16 *, 0x158);
    } else {
        var_r4_2 = (M2C_FIELD(arg0, s16 *, 0x1E0) - M2C_FIELD(arg0, s16 *, 0x154)) - M2C_FIELD(arg0, s16 *, 0x1E6);
        if (var_r4_2 > 0x1800) {
            var_r4_2 = 0x1800;
        }
        if (var_r4_2 < -0x1800) {
            var_r4_2 = -0x1800;
        }
        M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) ((lbl_80388280 * ((f32) var_r4_2 * dt)) + (f32) *((volatile s16 *)((u8 *)arg0 + 0x1E6)));
        var_r5 = M2C_FIELD(arg0, s16 *, 0x1E2) - M2C_FIELD(arg0, s16 *, 0x156);
        if (var_r5 > 0x3000) {
            var_r5 = 0x3000;
        }
        if (var_r5 < -0x3000) {
            var_r5 = -0x3000;
        }
        temp_r6 = M2C_FIELD(arg0, s16 *, 0x1E8);
        M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) ((lbl_80388228 * (lbl_80388250 * (dt * (f32) (var_r5 - temp_r6)))) + (f32) temp_r6);
        temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x1EA);
        M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) ((lbl_8038826C * ((f32) -temp_r0_4 * dt)) + (f32) temp_r0_4);
    }
    var_r5_2 = M2C_FIELD(arg0, s16 *, 0x1E2) - M2C_FIELD(arg0, s16 *, 0x156);
    if (((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) || ((s8) M2C_FIELD(arg0, u8 *, 0x115) != 0)) {
        var_r5_2 = 0;
        var_r6 = 0;
    } else if (M2C_FIELD(arg0, s16 *, 0x11E) != 0) {
        var_r6 = 0;
    } else {
        var_r6 = (s16) __fabs((f64) (M2C_FIELD(arg0, s16 *, 0x120) * 4));
    }
    if (var_r5_2 > var_r6) {
        var_r5_3 = var_r5_2 - var_r6;
    } else if (var_r5_2 < -var_r6) {
        var_r5_3 = var_r5_2 + var_r6;
    } else {
        var_r5_3 = 0;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0) {
        M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388240 * ((f32) (s16) var_r5_3 * dt));
    }
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) (lbl_80388228 * ((f32) -M2C_FIELD(arg0, s16 *, 0x154) * dt));
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) (lbl_80388228 * ((f32) -M2C_FIELD(arg0, s16 *, 0x158) * dt));
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) (M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x15A));
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x15C));
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) (M2C_FIELD(arg0, s16 *, 0x158) + M2C_FIELD(arg0, s16 *, 0x15E));
}
