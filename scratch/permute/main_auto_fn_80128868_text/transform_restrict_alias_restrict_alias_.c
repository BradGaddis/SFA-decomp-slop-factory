#include "types.h"

extern s32 lbl_80386470;
extern const f32 lbl_8038A92C;
extern u8 lbl_802B2900[];

extern s32 CARDProbeEx(s32 chan, s32 *size, s32 *sectorSize);
extern s32 CARDMountAsync(s32 chan, void *workArea, void *detach, void *attach);
extern s32 CARDCheckAsync(s32 chan, void *detach);
extern s32 CARDWriteAsync(void *dst, s32 src, s32 len, s32 offset, void *callback);
extern s32 CARDSetStatusAsync(s32 chan, s32 fileNo, void *stat, void *callback);
extern s32 CARDClose(void *card);

extern void fn_8012D110(void *arg0);
extern void fn_8012CDF8(void *arg0, s32 arg1);
extern void fn_8012CB64(void *arg0, s32 arg1);
extern void fn_80129128(void *arg0, s32 arg1);
extern s32 fn_80153EA8(s32 chan, void *arg1, void *arg2);
extern s32 fn_8014FA7C(s32 chan);
extern s32 fn_801531A4(s32 chan);
extern void fn_8003CFD0(void *arg0, void *arg1);

typedef void (*Cb68)(s32, void *);

typedef struct {
    u8 pad00[0x10];
    s32 m10;
    u8 pad14[0x20];
    s32 m34;
    u8 m38[0x20];
    s32 m58;
    u8 pad5C[0x8];
    s32 m64;
    Cb68 m68;
    s32 m6C;
    u8 pad70[0x4];
    s32 m74;
    s32 m78;
    s32 m7C;
    u8 pad80[0x8];
    u8 m88[0x4];
    s32 m8C;
    u8 pad90[0xC];
    u8 m9C[0xC];
    u8 padA8[0x22];
    u8 mCA;
    u8 padCB[0x1];
    s32 mCC;
    u16 mD0;
    u16 mD2;
    s32 mD4;
    u8 padD8[0x30];
    void *m108;
    u32 m10C;
    f32 m110;
} State;

void fn_80128868(State * __restrict p) {
    State *self = p;
    s32 ret;
    s32 v;
    s32 state;

    switch (self->m34) {
    case 1:
        self->m6C = 1;
        ret = CARDProbeEx(self->m6C, &self->m78, &self->m7C);
        if (ret != -1) {
            self->m34 = 0;
        }
        switch (ret) {
        case 0:
            self->m10C |= 1;
            break;
        }
        return;

    case 0:
        fn_8012D110(self);
        if (self->m74 != 0) {
            self->m74 = 0xB;
        }
        return;

    case 2:
        if (CARDMountAsync(self->m6C, self->m108, 0, 0) == -1) {
            return;
        }
        self->m34 = 3;
        return;

    case 3:
        fn_8012CDF8(self, 6);
        if (self->m74 != 0) {
            self->m74 = 0xB;
        }
        return;

    case 6:
        if (CARDCheckAsync(self->m6C, 0) == -1) {
            return;
        }
        self->m34 = 7;
        return;

    case 7:
        fn_8012CB64(self, 9);
        if (self->m74 != 0) {
            self->m74 = 0xB;
        }
        return;

    case 9:
        ret = fn_80153EA8(self->m6C, self->m38, self->m88);
        switch (ret) {
        case -6:
        case -3:
            self->m74 = 0xB;
            state = self->m34;
            if (state >= 0xA) goto s9_upper;
            if (state == 1) goto s9_end;
            if (state >= 1) goto s9_1a;
            if (state >= 0) goto s9_1b;
            goto s9_end;
        s9_upper:
            if (state == 0x1A) goto s9_1b2;
            if (state >= 0x1A) goto s9_end;
            if (state >= 0x19) goto s9_1a2;
            goto s9_19;
        s9_1b:
            self->m34 = 0x1B;
            goto s9_end;
        s9_1a:
            self->m34 = 0x1A;
            goto s9_end;
        s9_19:
            self->m34 = 0x19;
            goto s9_end;
        s9_1a2:
            self->m34 = 0x1A;
            goto s9_end;
        s9_1b2:
            self->m34 = 0x1B;
        s9_end:
            break;
        case -4:
            self->m74 = 6;
            state = self->m34;
            if (state >= 0xA) goto s9f_upper;
            if (state == 1) goto s9f_end;
            if (state >= 1) goto s9f_1a;
            if (state >= 0) goto s9f_1b;
            goto s9f_end;
        s9f_upper:
            if (state == 0x1A) goto s9f_1b2;
            if (state >= 0x1A) goto s9f_end;
            if (state >= 0x19) goto s9f_1a2;
            goto s9f_19;
        s9f_1b:
            self->m34 = 0x1B;
            goto s9f_end;
        s9f_1a:
            self->m34 = 0x1A;
            goto s9f_end;
        s9f_19:
            self->m34 = 0x19;
            goto s9f_end;
        s9f_1a2:
            self->m34 = 0x1A;
            goto s9f_end;
        s9f_1b2:
            self->m34 = 0x1B;
        s9f_end:
            break;
        case 0:
            self->m34 = 0x10;
            break;
        case -1:
            break;
        case -5:
        case -2:
        case -0xA:
        case -0x80:
        default:
            self->m74 = 0xB;
            state = self->m34;
            if (state >= 0xA) goto s9a_upper;
            if (state == 1) goto s9a_end;
            if (state >= 1) goto s9a_1a;
            if (state >= 0) goto s9a_1b;
            goto s9a_end;
        s9a_upper:
            if (state == 0x1A) goto s9a_1b2;
            if (state >= 0x1A) goto s9a_end;
            if (state >= 0x19) goto s9a_1a2;
            goto s9a_19;
        s9a_1b:
            self->m34 = 0x1B;
            goto s9a_end;
        s9a_1a:
            self->m34 = 0x1A;
            goto s9a_end;
        s9a_19:
            self->m34 = 0x19;
            goto s9a_end;
        s9a_1a2:
            self->m34 = 0x1A;
            goto s9a_end;
        s9a_1b2:
            self->m34 = 0x1B;
        s9a_end:
            break;
        }
        return;

    case 0x10:
        v = self->m64 + 0x2027;
        CARDWriteAsync(self->m88, self->m58 + 0x2000, (v / 8192) << 0xD,
                       ((lbl_80386470 & 1) * ((v / 8192) << 0xD)) + 0x2000, 0);
        self->m74 = 9;
        self->m68(self->m10, &self->m6C);
        self->m34 = 0x11;
        return;

    case 0x11:
        fn_80129128(self, 0xE);
        return;

    case 0xE:
        self->mD4 = 0;
        self->mCC = 0x40;
        self->mCA = (self->mCA & ~0x3) | 0x1;
        self->mCA = (self->mCA & ~0x4) | 0x4;
        self->mD0 = (self->mD0 & ~0x3) | 0x1;
        self->mD2 = (self->mD2 & ~0x3) | 0x3;
        self->mD0 = (self->mD0 & ~0xC) | 0x4;
        self->mD2 = (self->mD2 & ~0xC) | 0xC;
        self->mD0 = (self->mD0 & ~0x30) | 0x10;
        self->mD2 = (self->mD2 & ~0x30) | 0x30;
        self->mD2 = self->mD2 & ~0xC0;
        CARDWriteAsync(self->m88, self->m58, 0x2000, 0, 0);
        self->m74 = 9;
        self->m68(self->m10, &self->m6C);
        self->m34 = 0xF;
        return;

    case 0xF:
        fn_80129128(self, 0x12);
        return;

    case 0x12:
        if (CARDSetStatusAsync(self->m6C, self->m8C, self->m9C, 0) == -1) {
            return;
        }
        self->m34 = 0x13;
        return;

    case 0x13:
        ret = fn_8014FA7C(self->m6C);
        switch (ret) {
        case -3:
            self->m74 = 0xB;
            state = self->m34;
            if (state >= 0xA) goto s13_upper;
            if (state == 1) goto s13_end;
            if (state >= 1) goto s13_1a;
            if (state >= 0) goto s13_1b;
            goto s13_end;
        s13_upper:
            if (state == 0x1A) goto s13_1b2;
            if (state >= 0x1A) goto s13_end;
            if (state >= 0x19) goto s13_1a2;
            goto s13_19;
        s13_1b:
            self->m34 = 0x1B;
            goto s13_end;
        s13_1a:
            self->m34 = 0x1A;
            goto s13_end;
        s13_19:
            self->m34 = 0x19;
            goto s13_end;
        s13_1a2:
            self->m34 = 0x1A;
            goto s13_end;
        s13_1b2:
            self->m34 = 0x1B;
        s13_end:
            break;
        case -4:
            self->m74 = 0xB;
            state = self->m34;
            if (state >= 0xA) goto s13d_upper;
            if (state == 1) goto s13d_end;
            if (state >= 1) goto s13d_1a;
            if (state >= 0) goto s13d_1b;
            goto s13d_end;
        s13d_upper:
            if (state == 0x1A) goto s13d_1b2;
            if (state >= 0x1A) goto s13d_end;
            if (state >= 0x19) goto s13d_1a2;
            goto s13d_19;
        s13d_1b:
            self->m34 = 0x1B;
            goto s13d_end;
        s13d_1a:
            self->m34 = 0x1A;
            goto s13d_end;
        s13d_19:
            self->m34 = 0x19;
            goto s13d_end;
        s13d_1a2:
            self->m34 = 0x1A;
            goto s13d_end;
        s13d_1b2:
            self->m34 = 0x1B;
        s13d_end:
            break;
        case -5:
            self->m74 = 0xB;
            state = self->m34;
            if (state >= 0xA) goto s13e_upper;
            if (state == 1) goto s13e_end;
            if (state >= 1) goto s13e_1a;
            if (state >= 0) goto s13e_1b;
            goto s13e_end;
        s13e_upper:
            if (state == 0x1A) goto s13e_1b2;
            if (state >= 0x1A) goto s13e_end;
            if (state >= 0x19) goto s13e_1a2;
            goto s13e_19;
        s13e_1b:
            self->m34 = 0x1B;
            goto s13e_end;
        s13e_1a:
            self->m34 = 0x1A;
            goto s13e_end;
        s13e_19:
            self->m34 = 0x19;
            goto s13e_end;
        s13e_1a2:
            self->m34 = 0x1A;
            goto s13e_end;
        s13e_1b2:
            self->m34 = 0x1B;
        s13e_end:
            break;
        case 0:
            self->m34 = 0x19;
            self->m10C |= 2;
            break;
        case -1:
            break;
        case -2:
        case -0xA:
        case -0x80:
        default:
            self->m74 = 0xB;
            state = self->m34;
            if (state >= 0xA) goto s13a_upper;
            if (state == 1) goto s13a_end;
            if (state >= 1) goto s13a_1a;
            if (state >= 0) goto s13a_1b;
            goto s13a_end;
        s13a_upper:
            if (state == 0x1A) goto s13a_1b2;
            if (state >= 0x1A) goto s13a_end;
            if (state >= 0x19) goto s13a_1a2;
            goto s13a_19;
        s13a_1b:
            self->m34 = 0x1B;
            goto s13a_end;
        s13a_1a:
            self->m34 = 0x1A;
            goto s13a_end;
        s13a_19:
            self->m34 = 0x19;
            goto s13a_end;
        s13a_1a2:
            self->m34 = 0x1A;
            goto s13a_end;
        s13a_1b2:
            self->m34 = 0x1B;
        s13a_end:
            break;
        }
        return;

    case 0x19:
        ret = CARDClose(self->m88);
        if (self->m74 == 0) {
            if (ret == -2) goto s25_skip;
            if (ret >= -2) goto s25_zero;
            if (ret == -0x80) goto s25_skip;
            if (ret < -0x80) goto s25_skip;
            if (ret >= -3) goto s25_body;
            goto s25_skip;
        s25_zero:
            switch (ret) {
            case 0:
                goto s25_body;
            }
            goto s25_skip;
        s25_body:
            self->m34 = 0x1A;
        s25_skip:
            ;
        }
        if (ret == -1) {
            return;
        }
        self->m34 = 0x1A;
        return;

    case 0x1A:
        ret = fn_801531A4(self->m6C);
        if (ret == -2) goto s26_skip;
        if (ret >= -2) goto s26_zero;
        if (ret == -0x80) goto s26_skip;
        if (ret < -0x80) goto s26_skip;
        if (ret >= -3) goto s26_body;
        goto s26_skip;
    s26_zero:
        if (ret == 0) goto s26_body;
        if (ret >= 0) goto s26_skip;
        return;
    s26_body:
        self->m34 = 0x1B;
        return;
    s26_skip:
        self->m34 = 0x1B;
        return;

    case 4:
    case 5:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    default:
        break;
    }

    if (self->m10C & 2) {
        self->m74 = 0xA;
        state = self->m34;
        if (state >= 0xA) goto t_upper;
        if (state == 1) goto t_end;
        if (state >= 1) goto t_1a;
        if (state >= 0) goto t_1b;
        goto t_end;
    t_upper:
        if (state == 0x1A) goto t_1b2;
        if (state >= 0x1A) goto t_end;
        if (state >= 0x19) goto t_1a2;
        goto t_19;
    t_1b:
        self->m34 = 0x1B;
        goto t_end;
    t_1a:
        self->m34 = 0x1A;
        goto t_end;
    t_19:
        self->m34 = 0x19;
        goto t_end;
    t_1a2:
        self->m34 = 0x1A;
        goto t_end;
    t_1b2:
        self->m34 = 0x1B;
    t_end:
        self->m68(self->m10, &self->m6C);
        if (self->m110 <= lbl_8038A92C) {
            fn_8003CFD0(lbl_802B2900, self);
        }
    } else {
        self->m68(self->m10, &self->m6C);
        fn_8003CFD0(lbl_802B2900, self);
    }
}
