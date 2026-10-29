/*
 * fn_801577B0   retail 0x801577B0..0x80157A30 (0x280)
 * src/sdk/gx/GXAttr.c
 */
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "__gx.h"

#define __GXSetMatrixIndex fn_8015C128

void fn_801577B0(GXTexCoordID dst_coord, GXTexGenType func, GXTexGenSrc src_param, u32 mtx, GXBool normalize, u32 pt_texmtx) {
    u32 reg = 0;
    u32 row;
    u32 form;
    GXAttr mtxIdAttr;

    form = 0;
    row = 5;
    switch (src_param) {
    case GX_TG_POS:     row = 0; form = 1; break;
    case GX_TG_NRM:     row = 1; form = 1; break;
    case GX_TG_BINRM:   row = 3; form = 1; break;
    case GX_TG_TANGENT: row = 4; form = 1; break;
    case GX_TG_COLOR0:  row = 2; break;
    case GX_TG_COLOR1:  row = 2; break;
    case GX_TG_TEX0:    row = 5; break;
    case GX_TG_TEX1:    row = 6; break;
    case GX_TG_TEX2:    row = 7; break;
    case GX_TG_TEX3:    row = 8; break;
    case GX_TG_TEX4:    row = 9; break;
    case GX_TG_TEX5:    row = 10; break;
    case GX_TG_TEX6:    row = 11; break;
    case GX_TG_TEX7:    row = 12; break;
    case GX_TG_TEXCOORD0:
    case GX_TG_TEXCOORD1:
    case GX_TG_TEXCOORD2:
    case GX_TG_TEXCOORD3:
    case GX_TG_TEXCOORD4:
    case GX_TG_TEXCOORD5:
    case GX_TG_TEXCOORD6:
    default:
        break;
    }

    switch (func) {
    case GX_TG_MTX2x4:
        SET_REG_FIELD(1069, reg, 1, 1, 0);
        SET_REG_FIELD(1069, reg, 1, 2, form);
        SET_REG_FIELD(1071, reg, 3, 4, 0);
        SET_REG_FIELD(1071, reg, 5, 7, row);
        break;
    case GX_TG_MTX3x4:
        SET_REG_FIELD(1076, reg, 1, 1, 1);
        SET_REG_FIELD(1076, reg, 1, 2, form);
        SET_REG_FIELD(1076, reg, 3, 4, 0);
        SET_REG_FIELD(1078, reg, 5, 7, row);
        break;
    case GX_TG_BUMP0:
    case GX_TG_BUMP1:
    case GX_TG_BUMP2:
    case GX_TG_BUMP3:
    case GX_TG_BUMP4:
    case GX_TG_BUMP5:
    case GX_TG_BUMP6:
    case GX_TG_BUMP7:
        SET_REG_FIELD(1093, reg, 1, 1, 0);
        SET_REG_FIELD(1093, reg, 1, 2, form);
        SET_REG_FIELD(1095, reg, 3, 4, 1);
        SET_REG_FIELD(1095, reg, 5, 7, row);
        SET_REG_FIELD(1096, reg, 3, 12, src_param - 12);
        SET_REG_FIELD(1097, reg, 3, 15, func - 2);
        break;
    case GX_TG_SRTG:
        SET_REG_FIELD(1102, reg, 1, 1, 0);
        SET_REG_FIELD(1102, reg, 1, 2, form);
        if (src_param == GX_TG_COLOR0) {
            SET_REG_FIELD(0, reg, 3, 4, 2);
        } else {
            SET_REG_FIELD(0, reg, 3, 4, 3);
        }
        SET_REG_FIELD(0, reg, 5, 7, 2);
        break;
    default:
        break;
    }

    GX_WRITE_XF_REG(dst_coord + 0x40, reg);
    reg = 0;
    SET_REG_FIELD(1132, reg, 6, 0, pt_texmtx - 64);
    SET_REG_FIELD(1133, reg, 1, 8, normalize);
    GX_WRITE_XF_REG(dst_coord + 0x50, reg);

    switch (dst_coord) {
    case GX_TEXCOORD0: SET_REG_FIELD(1147, __GXData->matIdxA, 6, 6, mtx);  break;
    case GX_TEXCOORD1: SET_REG_FIELD(1148, __GXData->matIdxA, 6, 12, mtx); break;
    case GX_TEXCOORD2: SET_REG_FIELD(1149, __GXData->matIdxA, 6, 18, mtx); break;
    case GX_TEXCOORD3: SET_REG_FIELD(1150, __GXData->matIdxA, 6, 24, mtx); break;
    case GX_TEXCOORD4: SET_REG_FIELD(1151, __GXData->matIdxB, 6, 0, mtx);  break;
    case GX_TEXCOORD5: SET_REG_FIELD(1152, __GXData->matIdxB, 6, 6, mtx);  break;
    case GX_TEXCOORD6: SET_REG_FIELD(1153, __GXData->matIdxB, 6, 12, mtx); break;
    default:           SET_REG_FIELD(1154, __GXData->matIdxB, 6, 18, mtx); break;
    }

    mtxIdAttr = dst_coord + 1;
    __GXSetMatrixIndex(mtxIdAttr);
}
