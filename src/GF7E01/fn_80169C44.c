#include "types.h"

typedef struct {
    u8 pad00[0x10];
    u32 f10;
    u8 pad14[7];
    u8 f1b;
    u8 pad1c[4];
    u8 *f20;
} Src;

typedef struct {
    u8 pad00[0x18];
    u8 f18;
    u8 pad19;
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
} Ent;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u8 pad2c[0x30];
    u32 f5c;
    u32 f60;
    u8 f64;
    u8 pad65[3];
    u32 f68;
    u32 f6c;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 *f84;
    u8 *f88;
    u8 *f8c;
    u32 f90;
    u32 f94[8];
    u32 fb4[20];
    u32 f104[20];
    u32 f154[16];
    u32 f194[4];
} State;

extern State lbl_802952B8;
extern u32 lbl_80386968;
extern u32 lbl_80386A94;
extern u8 lbl_80336728[];

extern u8 *fn_8016A574(u8 *, u32);
extern void fn_8016A5EC(State *);
extern void fn_8016A744(State *);
extern void fn_8016A76C(State *);
extern void fn_8016A9B0(State *);
extern void fn_8016AB60(State *);
extern void fn_8016B914(State *, void *);
extern void fn_8016B16C(void);
extern void fn_8016BCEC(State *);
extern void fn_8016C0A4(State *);
extern void fn_8016C580(State *);
extern void fn_8016C918(State *);
extern void fn_8016CB8C(State *);
extern void fn_8016D1EC(State *);
extern void fn_8016D684(State *);
extern void fn_8016DB14(State *);
extern void fn_8016DF60(State *);
extern void fn_8016E3A4(State *);
extern void fn_80184F1C(u32, u32, u32, u32);
extern void fn_80182604(u8, u8, u8, u8, u32);
extern void fn_80182C18(u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_80185830(u32, void *);
extern void fn_80185CE4(u32, u32, u32, u32, u32);
extern void fn_801861BC(u32, u32, u32, u32, u32);
extern void fn_801862C0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80188110(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void fn_8018916C(u32);
extern void fn_801899C8(u32);

u32 fn_80169C44(Src *arg0, u32 arg1, u32 arg2, u32 arg3, u32 *arg4) {
    u8 buf[4];
    u32 var_r6;
    u32 *var_r24;
    u32 packed;
    u32 var_r25;
    u32 temp_r4;
    s32 var_r23;
    u8 *temp_r3;
    u32 temp_r0;
    u32 bit;
    u32 word;
    u32 var_r4;
    Ent *ent;

    lbl_80386968 = 0x10;
    bit = (arg0->f10 >> 2) & 1;
    var_r6 = 0;
    lbl_802952B8.f00 = 0;
    lbl_802952B8.f04 = 0;
    lbl_802952B8.f70 = 0;
    lbl_802952B8.f74 = 0;
    lbl_802952B8.f20 = 0;
    lbl_802952B8.f24 = 0;
    lbl_802952B8.f28 = 0;
    lbl_802952B8.f5c = 0;
    lbl_802952B8.f60 = 0;
    lbl_802952B8.f64 = (u8) arg1;
    lbl_802952B8.f7c = arg3;
    var_r6 = (arg3 == 0) ? (arg0->f1b == 1)
                          : ((arg3 == 1) ? 0u : (u32)(arg3 == 3));
    lbl_802952B8.f08 = var_r6;
    lbl_802952B8.f8c = (u8 *) arg0;
    lbl_802952B8.f80 = arg2;
    lbl_802952B8.f88 = arg0->f20;
    var_r4 = 0;
    if ((u8) lbl_802952B8.f64 < 0xff
        || (arg0->f1b != 0 && arg0->f20[0x1e] <= 0xf)) {
        var_r4 = 1;
    }
    lbl_802952B8.f0c = var_r4 != 0;
    while (lbl_802952B8.f00 < arg0->f1b) {
        lbl_802952B8.f88 = arg0->f20 + (lbl_802952B8.f00 << 5);
        temp_r3 = fn_8016A574(lbl_802952B8.f88, 3);
        if (temp_r3 != NULL) {
            switch (*(u32 *) (temp_r3 + 4)) {
            case 0x1000:
                if (arg3 < 2) {
                    fn_8016D1EC(&lbl_802952B8);
                }
                break;
            case 0x1001:
                if (arg3 < 2) {
                    fn_8016DB14(&lbl_802952B8);
                }
                break;
            case 0x1002:
                if (arg3 < 2) {
                    fn_8016D684(&lbl_802952B8);
                }
                break;
            case 0x1003:
                if (arg3 < 2) {
                    fn_8016DF60(&lbl_802952B8);
                }
                break;
            case 0x1004:
                if (arg3 < 2) {
                    fn_8016E3A4(&lbl_802952B8);
                }
                break;
            }
        } else {
            temp_r4 = *(u32 *) lbl_802952B8.f88;
            switch (temp_r4 & 0xfffff00) {
            case 0x100:
                if (arg3 < 2) {
                    fn_8016BCEC(&lbl_802952B8);
                }
                break;
            case 0x200:
                if (arg3 < 2) {
                    fn_8016C0A4(&lbl_802952B8);
                }
                break;
            case 0x300:
                if (arg3 < 2) {
                    fn_8016CB8C(&lbl_802952B8);
                }
                break;
            case 0x400:
                if (arg3 < 2) {
                    fn_8016C580(&lbl_802952B8);
                }
                break;
            case 0x500:
                if (arg3 < 2) {
                    fn_8016C918(&lbl_802952B8);
                }
                break;
            case 0:
                if (lbl_802952B8.f5c == 0) {
                    switch (temp_r4 & 0x8000000f) {
                    case 0x80000007:
                        lbl_802952B8.f5c = 0x80000007;
                        break;
                    case 0x80000002:
                        lbl_802952B8.f5c = 0x80000002;
                        break;
                    case 0x80000003:
                        lbl_802952B8.f5c = 0x80000001;
                        break;
                    }
                }
                if (arg3 < 2) {
                    fn_8016A744(&lbl_802952B8);
                }
                break;
            }
        }
    }
    if (arg3 != 0) {
        lbl_802952B8.f84 = arg4;
        if (lbl_80336728[0x13] < 0xff && *arg4 != 0xffffffff) {
            buf[0] = lbl_80336728[0x10];
            buf[1] = lbl_80336728[0x11];
            buf[2] = lbl_80336728[0x12];
            buf[3] = lbl_80336728[0x13];
            packed = *(u32 *) buf;
            fn_80185830(lbl_802952B8.f28 + 1, &packed);
        }
        for (var_r23 = 0; var_r23 < 4; var_r23++) {
            temp_r0 = *lbl_802952B8.f84;
            if (temp_r0 == 0xffffffff) {
                break;
            }
            lbl_802952B8.f90 = (u32) (lbl_80336728 + temp_r0 * 0x120);
            fn_8016B914(&lbl_802952B8, (void *) fn_8016B16C);
            lbl_802952B8.f84 += 1;
        }
    }
    switch (lbl_802952B8.f5c) {
    case 0x80000007:
        lbl_802952B8.f60 = 1;
        fn_8016A76C(&lbl_802952B8);
        break;
    case 0x80000001:
        fn_8016AB60(&lbl_802952B8);
        break;
    case 0x80000002:
    default:
        fn_8016A9B0(&lbl_802952B8);
        break;
    }
    fn_8016A5EC(&lbl_802952B8);
    lbl_802952B8.f68 = lbl_802952B8.f00;
    fn_80182604((u8) lbl_802952B8.f00, (u8) lbl_802952B8.f6c, (u8) lbl_802952B8.f70,
                (u8) lbl_802952B8.f74, bit);
    var_r25 = 0;
    var_r24 = (u32 *) &lbl_802952B8;
    while (var_r25 < lbl_802952B8.f70) {
        fn_801862C0(var_r25, var_r24[0x2d], var_r24[0x41], var_r24[0x55],
                    var_r24[0x2e], var_r24[0x42], var_r24[0x56]);
        fn_80185CE4(var_r25, 0, var_r24[0x65], 0, var_r24[0x66]);
        var_r24 += 2;
        var_r25 += 2;
    }
    fn_80188110(0, lbl_802952B8.f94[0], lbl_802952B8.f94[1], lbl_802952B8.f94[2],
                lbl_802952B8.f94[3], lbl_802952B8.f94[4], lbl_802952B8.f94[5],
                lbl_802952B8.f94[6], lbl_802952B8.f94[7]);
    fn_80182C18(lbl_802952B8.fb4[16], lbl_802952B8.f104[16], lbl_802952B8.fb4[17],
                lbl_802952B8.f104[17], lbl_802952B8.fb4[18], lbl_802952B8.f104[18],
                lbl_802952B8.fb4[19], lbl_802952B8.f104[19]);
    ent = (Ent *) arg0->f20;
    if ((ent->f18 & 3) != 0) {
        fn_8018916C(0);
        if (lbl_80386A94 != 0) {
            switch (lbl_80386A94) {
            case 2:
                fn_801861BC(6, 0xff, 0, 6, 0xff);
                break;
            case 1:
                fn_801861BC(4, 0, 0, 4, 0);
                break;
            case 3:
                fn_801861BC(7, 0, 0, 7, 0);
                fn_801899C8(0);
                break;
            }
        } else {
            ent = (Ent *) arg0->f20;
            switch (ent->f18) {
            case 2:
                fn_801861BC(6, 0xff, 0, 6, 0xff);
                break;
            case 1:
                fn_801861BC(4, 0, 0, 4, 0);
                break;
            case 3:
                fn_801861BC(7, 0, 0, 7, 0);
                fn_801899C8(0);
                break;
            }
        }
    } else if (lbl_802952B8.f0c != 0) {
        fn_8018916C(0);
        switch (lbl_80386A94) {
        case 2:
            fn_801861BC(6, 0xff, 0, 6, 0xff);
            break;
        case 1:
            fn_801861BC(4, 0, 0, 4, 0);
            break;
        case 3:
            fn_801861BC(7, 0, 0, 7, 0);
            fn_801899C8(0);
            break;
        case 0:
            fn_801861BC(4, 0, 0, 4, 0);
            break;
        }
    } else {
        fn_8018916C(1);
        fn_801861BC(7, 0, 0, 7, 0);
    }
    if (lbl_802952B8.f0c == 0) {
        fn_80184F1C(0, 4, 5, 7);
    } else {
        ent = (Ent *) arg0->f20;
        word = (ent->f1a << 24) | (ent->f1b << 16) | (ent->f1c << 8) | ent->f1d;
        switch (ent->f1e) {
        case 0xff:
            fn_80184F1C(1, 4, 5, 7);
            break;
        case 0:
            switch (word) {
            case 0x8090f:
                fn_80184F1C(1, 4, 5, 7);
                break;
            case 0xf080900:
                fn_80184F1C(1, 4, 1, 7);
                break;
            case 0xf00090f:
                fn_80184F1C(1, 0, 4, 7);
                break;
            case 0x8010f:
                fn_80184F1C(1, 6, 7, 7);
                break;
            case 0xf080100:
                fn_80184F1C(1, 6, 1, 7);
                break;
            case 0xf08010f:
                fn_80184F1C(1, 6, 0, 7);
                break;
            }
            break;
        case 1:
            switch (word) {
            case 0xf080900:
                fn_80184F1C(3, 4, 5, 7);
                break;
            case 0xf080100:
                fn_80184F1C(3, 4, 5, 7);
                break;
            }
            break;
        }
    }
    return lbl_802952B8.f0c;
}
