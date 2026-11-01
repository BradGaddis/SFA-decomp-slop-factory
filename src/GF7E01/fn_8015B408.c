/* GXPixel.c: shipped SDK source, reproduced as the retail object fn_8015B408.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

#define GXSetFog fn_8015B408
#include <math.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    u32 fogclr;
    u32 fog0;
    u32 fog1;
    u32 fog2;
    u32 fog3;
    f32 A;
    f32 B;
    f32 B_mant;
    f32 C;
    f32 a;
    f32 c;
    u32 B_expn;
    u32 b_m;
    u32 b_s;
    u32 a_hex;
    u32 c_hex;
    u32 fsel;
    u32 proj;
    u32 rgba;

    fogclr = 0;
    fog0 = 0;
    fog1 = 0;
    fog2 = 0;
    fog3 = 0;

    CHECK_GXBEGIN(138, "GXSetFog");

    ASSERTMSGLINE(140, farz >= 0.0f, "GXSetFog: The farz should be positive value");
    ASSERTMSGLINE(141, farz >= nearz, "GXSetFog: The farz should be larger than nearz");

    fsel = type & 7;
    proj = (type >> 3) & 1;
    
    if (proj) {
        if (farz == nearz || endz == startz) {
            a = 0.0f;
            c = 0.0f;
        } else {
            A = (1.0f / (endz - startz));
            a = A * (farz - nearz);
            c = A * (startz - nearz);
        }
    } else {
        if (farz == nearz || endz == startz) {
            A = 0.0f;
            B = 0.5f;
            C = 0.0f;
        } else {
            A = (farz * nearz) / ((farz - nearz) * (endz - startz));
            B = farz / (farz - nearz);
            C = startz / (endz - startz);
        }

        B_mant = B;
        B_expn = 0;
        while (B_mant > 1.0) {
            B_mant /= 2.0f;
            B_expn++;
        }
        while (B_mant > 0.0f && B_mant < 0.5) {
            B_mant *= 2.0f;
            B_expn--;
        }

        a = A / (f32) (1 << (B_expn + 1));
        b_m = 8.388638e6f * B_mant;
        b_s = B_expn + 1;
        c = C;

        SET_REG_FIELD(198, fog1, 24, 0, b_m);
        SET_REG_FIELD(198, fog1, 8, 24, 0xEF);

        SET_REG_FIELD(201, fog2, 5, 0, b_s);
        SET_REG_FIELD(201, fog2, 8, 24, 0xF0);
    }

    a_hex = *(u32 *)&a;
    c_hex = *(u32 *)&c;

    SET_REG_FIELD(209, fog0, 11, 0, (a_hex >> 12) & 0x7FF);
    SET_REG_FIELD(210, fog0, 8, 11, (a_hex >> 23) & 0xFF);
    SET_REG_FIELD(211, fog0, 1, 19, (a_hex >> 31));
    SET_REG_FIELD(211, fog0, 8, 24, 0xEE);

    SET_REG_FIELD(214, fog3, 11, 0, (c_hex >> 12) & 0x7FF);
    SET_REG_FIELD(215, fog3, 8, 11, (c_hex >> 23) & 0xFF);
    SET_REG_FIELD(216, fog3, 1, 19, (c_hex >> 31));

    SET_REG_FIELD(217, fog3, 1, 20, proj);
    SET_REG_FIELD(218, fog3, 3, 21, fsel);
    SET_REG_FIELD(218, fog3, 8, 24, 0xF1);

    rgba = *(u32*)&color;
    SET_REG_FIELD(222, fogclr, 24, 0, rgba >> 8);
    SET_REG_FIELD(222, fogclr, 8, 24, 0xF2);

    GX_WRITE_RAS_REG(fog0);
    GX_WRITE_RAS_REG(fog1);
    GX_WRITE_RAS_REG(fog2);
    GX_WRITE_RAS_REG(fog3);
    GX_WRITE_RAS_REG(fogclr);

    __GXData->bpSentNot = 0;
}
