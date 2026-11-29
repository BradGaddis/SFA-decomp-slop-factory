#include "types.h"

extern "C" f32 fn_800317AC(s32 arg0, f32 arg1, f32 arg2, f32 arg3);

extern volatile f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern f32 lbl_803863D0;
extern const f32 lbl_8038A150;
extern const f32 lbl_8038A154;
extern volatile f32 lbl_8038A158;
extern const f32 lbl_8038A198;
extern const f32 lbl_8038A1B0;
extern const f32 lbl_8038A1C8;
extern volatile f32 lbl_8038A1CC;
extern const f32 lbl_8038A1D0;
extern const f32 lbl_8038A1D4;
extern const f32 lbl_8038A1D8;
extern const f32 lbl_8038A1DC;
extern const f32 lbl_8038A1E0;
extern const f32 lbl_8038A1E4;
extern const f32 lbl_8038A1E8;
extern const f32 lbl_8038A1EC;
extern const f32 lbl_8038A1F0;
extern const f32 lbl_8038A1F4;
extern const f32 lbl_8038A1F8;
extern const f32 lbl_8038A1FC;
extern f32 lbl_8038A200;
extern f32 lbl_8038A204;
extern f32 lbl_8038A208;
extern f32 lbl_8038A20C;

struct Unk8010B99C {
    u8 __attribute__((aligned(16))) pad[0x90];
    s32 unk90;
    s32 unk94;
    s32 unk98;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4;
    f32 unkA8;
    f32 unkAC;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    f32 unkC0;
};

extern "C" void fn_8010B99C(Unk8010B99C* arg0) {
    s32 state = arg0->unk90;

    if (state == 0xC) {
        goto case12;
    }
    if (state >= 0xC) {
        goto ge12;
    }
    if (state >= 0xB) {
        goto case11;
    }
    if (state >= 1) {
        goto def_1_10;
    }
    return;

ge12:
    if (state == 0xE) goto case14;
    if (state > 0xE) goto r_ret;
    goto case13;

def_1_10:
    {
        s32 sub = arg0->unk94;
        if (sub == 3) goto def3;
        if (sub >= 3) goto def_ge3;
        if (sub == 1) goto def1;
        if (sub >= 1) goto def2;
        if (sub >= 0) goto def0;
        return;
    def_ge3:
        if (sub == 5) goto def5;
        if (sub >= 5) goto r_ret;
        goto def4;

    def0:
        if (!arg0->unk98) {
            f32 f150 = lbl_8038A150;
            f32 f154 = lbl_8038A154;
            arg0->unkA4 = f150;
            f32 f158 = lbl_8038A158;
            arg0->unkA8 = f154;
            arg0->unkAC = lbl_803863D0;
            arg0->unkB0 = f150;
            arg0->unkB4 = f158;
            arg0->unkB8 = f158;
            arg0->unkBC = f158;
            arg0->unkC0 = f158;
            arg0->unk98 = 1;
        }
        arg0->unkA4 = fn_800317AC(0x44C, arg0->unkA4, lbl_8038A1C8, lbl_8038A158);
        arg0->unkA8 = fn_800317AC(0x44C, arg0->unkA8, lbl_8038A1CC, lbl_8038A158);
        if ((arg0->unkA4 <= lbl_8038A1C8)) {
            arg0->unkA4 = lbl_8038A1C8;
            arg0->unkA8 = lbl_8038A1CC;
            arg0->unk94 = arg0->unk94 + 1;
            arg0->unk98 = 0;
        }
        return;

    def1:
        if ((((((((arg0->unk98 == 0)))))))) {
            arg0->unk9C = lbl_8038A1D0;
            arg0->unk98 = 1;
        }
        arg0->unk9C = arg0->unk9C - lbl_80385B08;
        if ((arg0->unk9C <= lbl_8038A1D4)) {
            arg0->unk94 = arg0->unk94 + 1;
            arg0->unk98 = 0;
        }
        return;

    def2:
        {
            f32 f3 = lbl_8038A1D8;
            f32 f2 = lbl_80385B00;
f32 v = arg0->unkA4;
 f32 lim = lbl_8038A1DC;
            arg0->unkA4 = v - (f3 * f2);
            f32 f2b = lbl_80385B00;
            f32 w = arg0->unkA8;
            arg0->unkA8 = w - (f3 * f2b);
            if ((arg0->unkA4 <= lim)) {
                arg0->unkA4 = lim;
            }
            if ((arg0->unkA8 <= lbl_8038A1E0)) {
                arg0->unk94 = arg0->unk94 + 1;
                arg0->unk98 = 0;
            }
        }
        return;

    def3:
        arg0->unkAC = fn_800317AC(0x44C, arg0->unkAC, lbl_8038A198, lbl_8038A158);
        if ((arg0->unkAC <= lbl_8038A198)) {
            arg0->unkAC = lbl_8038A198;
            arg0->unk94 = arg0->unk94 + 1;
            arg0->unk98 = 0;
        }
        return;

    def4:
        if (arg0->unk98 == 0) {
            arg0->unk9C = lbl_8038A1D0;
            arg0->unk98 = 1;
        }
        arg0->unk9C = arg0->unk9C - lbl_80385B08;
        if ((arg0->unk9C <= lbl_8038A1D4)) {
            arg0->unk94 = arg0->unk94 + 1;
            arg0->unk98 = 0;
        }
        return;

    def5:
        {
            f32 f3 = lbl_8038A1D8;
            f32 f2 = lbl_80385B00;
            f32 v = arg0->unkA4;
            f32 lim = lbl_8038A1B0;
            arg0->unkA4 = v - (f3 * f2);
            f32 f2b = lbl_80385B00;
            f32 w = arg0->unkAC;
            arg0->unkAC = w - (f3 * f2b);
            if ((arg0->unkA4 <= lim)) {
                arg0->unk90 = 0;
                arg0->unk94 = 0;
                arg0->unk98 = 0;
            }
        }
        return;
    }

case11:
    {
        s32 sub = arg0->unk94;
        if (sub == 1) goto c11_1;
        if (sub >= 1) goto c11_ge1;
        if (sub >= 0) goto c11_0;
        return;
    c11_ge1:
        if (sub >= 3) goto r_ret;
        goto c11_2;

    c11_0:
        if (arg0->unk98 == 0) {
            arg0->unkA4 = lbl_8038A1DC;
            arg0->unkA8 = lbl_8038A1E4;
            arg0->unk98 = 1;
        }
        arg0->unkA8 = fn_800317AC(0x44C, arg0->unkA8, lbl_8038A198, lbl_8038A158);
        if ((arg0->unkA8 <= lbl_8038A198)) {
            arg0->unkA4 = lbl_8038A1DC;
            arg0->unkA8 = lbl_8038A198;
            arg0->unk94 = arg0->unk94 + 1;
            arg0->unk98 = 0;
        }
        return;

    c11_1:
        if (arg0->unk98 == 0) {
            arg0->unk9C = lbl_8038A1E8;
            arg0->unk98 = 1;
        }
        arg0->unk9C = arg0->unk9C - lbl_80385B08;
        if ((arg0->unk9C <= lbl_8038A1D4)) {
            arg0->unk94 = arg0->unk94 + 1;
            arg0->unk98 = 0;
        }
        return;

    c11_2:
        {
            f32 f3 = lbl_8038A1D8;
            f32 f2 = lbl_80385B00;
            f32 v = arg0->unkA4;
            f32 lim = lbl_8038A1B0;
            arg0->unkA4 = v - (f3 * f2);
            f32 f2b = lbl_80385B00;
            f32 w = arg0->unkA8;
            arg0->unkA8 = w - (f3 * f2b);
            if ((arg0->unkA4 <= lim)) {
                arg0->unk90 = 0;
                arg0->unk94 = 0;
                arg0->unk98 = 0;
            }
        }
        return;
    }

case12:
    {
        s32 sub = arg0->unk94;
        switch (sub) {
        case 0:
            if (arg0->unk98 == 0) {
                arg0->unk9C = arg0->unkA0;
                arg0->unk98 = 1;
            }
            arg0->unk9C = arg0->unk9C - lbl_80385B08;
            if ((arg0->unk9C <= lbl_8038A1D4)) {
                arg0->unk94 = arg0->unk94 + 1;
                arg0->unk98 = 0;
            }
            return;
        case 1:
            if (arg0->unk98 == 0) {
                arg0->unkA4 = lbl_8038A150;
                arg0->unkA8 = lbl_8038A1EC;
                arg0->unkAC = lbl_8038A1EC;
                arg0->unkB4 = lbl_8038A1F0;
                arg0->unkB8 = lbl_8038A1F0;
                arg0->unkBC = lbl_8038A1D4;
                arg0->unkC0 = lbl_8038A1D4;
                arg0->unk98 = 1;
            }
            arg0->unkA4 = fn_800317AC(0x44C, arg0->unkA4, lbl_8038A1F4, lbl_8038A158);
            if ((arg0->unkA4 <= lbl_8038A1F4)) {
                arg0->unkA4 = lbl_8038A1F4;
                arg0->unk94 = arg0->unk94 + 1;
                arg0->unk98 = 0;
            }
            return;
        case 2:
            {
                f32 z = lbl_8038A158;
                arg0->unkB4 = arg0->unkB4 - (lbl_8038A1F8 * lbl_80385B08);
                arg0->unkBC = (lbl_80385B08 * lbl_8038A1FC) + arg0->unkBC;
                if (arg0->unkB4 <= z) {
                    arg0->unkB4 = z;
                    arg0->unkBC = z;
                    arg0->unk94 = arg0->unk94 + 1;
                }
            }
            return;
        case 3:
            if (arg0->unk98 == 0) {
                arg0->unk9C = lbl_8038A200;
                arg0->unk98 = 1;
            }
            arg0->unk9C = arg0->unk9C - lbl_80385B08;
            if ((arg0->unk9C <= lbl_8038A1D4)) {
                arg0->unk94 = arg0->unk94 + 1;
                arg0->unk98 = 0;
            }
            return;
        case 4:
            {
                f32 z = lbl_8038A158;
                arg0->unkB8 = arg0->unkB8 - (lbl_8038A1F8 * lbl_80385B08);
                arg0->unkC0 = (lbl_80385B08 * lbl_8038A1FC) + arg0->unkC0;
                if (arg0->unkB8 <= z) {
                    arg0->unkB8 = z;
                    arg0->unkC0 = z;
                    arg0->unk94 = arg0->unk94 + 1;
                }
            }
            return;
        case 5:
            if (arg0->unk98 == 0) {
                arg0->unk9C = lbl_8038A204;
                arg0->unk98 = 1;
            }
            arg0->unk9C = arg0->unk9C - lbl_80385B08;
            if ((arg0->unk9C <= lbl_8038A1D4)) {
                arg0->unk9C = lbl_8038A158;
                arg0->unk94 = arg0->unk94 + 1;
            }
            return;
        case 6:
            arg0->unk9C = arg0->unk9C - lbl_80385B08;
            if ((arg0->unk9C <= lbl_8038A1D4)) {
                arg0->unk90 = 0;
                arg0->unk94 = 0;
                arg0->unk98 = 0;
            }
            arg0->unkBC = arg0->unk9C;
            return;
        }
    }

case13:
    {
        s32 sub = arg0->unk94;
        if (sub == 2) goto c13_2;
        if (sub >= 2) goto c13_ge2;
        if (sub == 0) goto c13_0;
        if (sub >= 0) goto c13_1;
        return;
    c13_ge2:
        if (sub == 4) goto c13_4;
        if (sub >= 4) goto r_ret;
        goto c13_3;

    c13_0:
        if (arg0->unk98 == 0) {
            arg0->unk9C = arg0->unkA0;
            arg0->unkBC = lbl_8038A1D4;
            arg0->unk98 = 1;
        }
        arg0->unk9C = arg0->unk9C - lbl_80385B08;
        if ((arg0->unk9C <= lbl_8038A1D4)) {
            arg0->unk94 = arg0->unk94 + 1;
            arg0->unk9C = lbl_8038A1D4;
            arg0->unk98 = 0;
        }
        return;

    c13_1:
        f32 limC131 = lbl_8038A208;
        arg0->unk9C = arg0->unk9C + lbl_80385B08;
        if ((arg0->unk9C >= limC131)) {
            arg0->unk94 = arg0->unk94 + 1;
        }
        arg0->unkBC = arg0->unk9C * lbl_8038A20C;
        return;

    c13_2:
        f32 loC132 = lbl_8038A1D4;
        f32 hiC132 = lbl_8038A158;
        arg0->unk9C = loC132;
        arg0->unkBC = hiC132;
        arg0->unk94 = arg0->unk94 + 1;
        /* fallthrough */
    c13_3:
        f32 limC133 = *(volatile f32*)&lbl_8038A158;
        f32 tempC133 = arg0->unk9C + lbl_80385B08;
        arg0->unk9C = tempC133;
        if (arg0->unk9C > limC133) {
            arg0->unk9C = lbl_8038A208;
            arg0->unk94 = arg0->unk94 + 1;
        }
        return;

    c13_4:
        arg0->unk9C = arg0->unk9C - lbl_80385B08;
        if (arg0->unk9C < lbl_8038A1D4) {
            arg0->unk90 = 0;
            arg0->unk94 = 0;
            arg0->unk98 = 0;
        }
        arg0->unkBC = arg0->unk9C * lbl_8038A20C;
        return;
    }

case14:
    {
        s32 sub = arg0->unk94;
        switch (sub) {
            case 0:
                if (arg0->unk98 == 0) {
                    f32 d = lbl_8038A1D4;
                    arg0->unk9C = d;
                    arg0->unkBC = d;
                    arg0->unkC0 = d;
                    arg0->unk98 = 1;
                    arg0->unkA4 = d;
                    arg0->unkAC = d;
                }
                arg0->unk94 = arg0->unk94 + 1;
                /* fallthrough */
            case 1: {
                f32 limC141 = lbl_8038A158;
                f32 temp_f0 = arg0->unk9C + lbl_80385B08;
                arg0->unk9C = temp_f0;
                if ((arg0->unk9C >= limC141)) {
                    arg0->unk9C = lbl_8038A1D4;
                    arg0->unkBC = limC141;
                    arg0->unk94 = arg0->unk94 + 1;
                } else {
                    arg0->unkBC = arg0->unk9C;
                }
                return;
            }
            case 2:
                arg0->unkA4 = (lbl_8038A1D8 * lbl_80385B00) + arg0->unkA4;
                if (arg0->unkA4 > lbl_8038A150) {
                    arg0->unk9C = lbl_8038A1D4;
                    arg0->unk94 = arg0->unk94 + 1;
                }
                return;
            case 3: {
                f32 limC133 = lbl_8038A208;
                f32 temp_f1 = arg0->unk9C + lbl_80385B08;
                arg0->unk9C = temp_f1;
                if ((arg0->unk9C >= limC133)) {
                    f32 hiC133 = lbl_8038A158;
                    arg0->unk9C = lbl_8038A1D4;
                    arg0->unkC0 = hiC133;
                    arg0->unk94 = arg0->unk94 + 1;
                } else {
                    arg0->unkC0 = temp_f1 * lbl_8038A20C;
                }
                return;
            }
            case 4:
                f32 limC144 = *(volatile f32*)&lbl_8038A158;
                arg0->unk9C = arg0->unk9C + lbl_80385B08;
                if (arg0->unk9C > limC144) {
                    arg0->unk9C = lbl_8038A208;
                    arg0->unk94 = arg0->unk94 + 1;
                }
                return;
            case 5:
                arg0->unk9C = arg0->unk9C - lbl_80385B08;
                if ((arg0->unk9C <= lbl_8038A1D4)) {
                    arg0->unk9C = lbl_8038A1D4;
                    arg0->unk94 = arg0->unk94 + 1;
                }
                arg0->unkC0 = arg0->unk9C * lbl_8038A20C;
                return;
            case 6:
                f32 limC146 = *(volatile f32*)&lbl_8038A158;
                arg0->unk9C = arg0->unk9C + lbl_80385B08;
                if ((arg0->unk9C >= limC146)) {
                    arg0->unk9C = lbl_8038A1D4;
                    arg0->unk90 = 0;
                    arg0->unk94 = 0;
                    arg0->unk98 = 0;
                }
                return;
            }
r_ret:
        return;
    }
}