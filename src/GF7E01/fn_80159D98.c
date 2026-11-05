#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

extern u8 lbl_803858F0[6];
typedef struct __GXTexObjInt_struct {
    u32 mode0;
    u32 mode1;
    u32 image0;
    u32 image3;
    void* userData;
    GXTexFmt fmt;
    u32 tlutName;
    u16 loadCnt;
    u8 loadFmt;
    u8 flags;
} __GXTexObjInt;

void fn_80159D98(GXTexObj* obj, GXTexFilter min_filt, GXTexFilter mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, GXAnisotropy max_aniso) {
    u8 lbias;
    u8 lmin;
    u8 lmax;
    __GXTexObjInt* t = (__GXTexObjInt*)obj;

    ASSERTMSGLINE(776, obj, "Texture Object Pointer is null");
    CHECK_GXBEGIN(778, "fn_80159D98");

    if (lod_bias < -4.0f) {
        lod_bias = -4.0f;
    } else if (lod_bias >= 4.0f) {
        lod_bias = 3.99f;
    }

    lbias = 32.0f * lod_bias;
    SET_REG_FIELD(788, t->mode0, 8, 9, lbias);
    ASSERTMSG1LINE(791, (u32)mag_filt <= 1, "%s: invalid mag_filt value", "fn_80159D98");
    SET_REG_FIELD(792, t->mode0, 1, 4, (mag_filt == GX_LINEAR) ? 1 : 0);
    ASSERTMSG1LINE(795, (u32)min_filt <= 5, "%s: invalid min_filt value", "fn_80159D98");
    SET_REG_FIELD(796, t->mode0, 3, 5, lbl_803858F0[min_filt]);
    SET_REG_FIELD(798, t->mode0, 1, 8, do_edge_lod ? 0 : 1);
    SET_REG_FIELD(801, t->mode0, 1, 17, 0);
    SET_REG_FIELD(801, t->mode0, 1, 18, 0);
    SET_REG_FIELD(801, t->mode0, 2, 19, max_aniso);
    SET_REG_FIELD(802, t->mode0, 1, 21, bias_clamp);

    if (min_lod < 0.0f) {
        min_lod = 0.0f;
    } else if (min_lod > 10.0f) {
        min_lod = 10.0f;
    }
    lmin = 16.0f * min_lod;
    if (max_lod < 0.0f) {
        max_lod = 0.0f;
    } else if (max_lod > 10.0f) {
        max_lod = 10.0f;
    }
    lmax = 16.0f * max_lod;
    SET_REG_FIELD(816, t->mode1, 8, 0, lmin);
    SET_REG_FIELD(817, t->mode1, 8, 8, lmax);
}
