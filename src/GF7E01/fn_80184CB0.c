/* GDSetFog */
#include <dolphin/gx/GXCommandList.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>
/* no GDBase.h: its checked write helpers conflict with the direct path */
#include <dolphin/gd/GDFile.h>
#include <dolphin/gd/GDGeometry.h>
#include <dolphin/gd/GDIndirect.h>
#include <dolphin/gd/GDLight.h>
#include <dolphin/gd/GDPixel.h>
#include <dolphin/gd/GDTev.h>
#include <dolphin/gd/GDTexture.h>
#include <dolphin/gd/GDTransform.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>

typedef struct {
    u8 unk0[8];
    u8* ptr;
} GDWriteByte;

typedef struct {
    u8 unk0[8];
    u32* ptr;
} GDWriteWord;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16* ptr;
} GDWriteHalf;

extern GDWriteByte* lbl_80386AF0;

static inline void GDWrite_u8(u8 data) {
    *lbl_80386AF0->ptr++ = data;
}

static inline void GDWrite_u16(u16 data) {
    *((GDWriteHalf*)lbl_80386AF0)->ptr++ = data;
}

static inline void GDWrite_u24(u32 data) {
    GDWrite_u8((u8)((data >> 16) & 0xFF));
    GDWrite_u8((u8)((data >> 8) & 0xFF));
    GDWrite_u8((u8)((data >> 0) & 0xFF));
}

static inline void GDWrite_u32(u32 data) {
    *((GDWriteWord*)lbl_80386AF0)->ptr++ = data;
}

static inline void GDWrite_f32(f32 data) {
    union {
        f32 f;
        u32 u;
    } fid;
    fid.f = data;
    GDWrite_u32(fid.u);
}

static inline void GDWriteBPCmd(u32 regval) {
    GDWrite_u8(GX_LOAD_BP_REG);
    GDWrite_u32(regval);
}

static inline void GDWriteCPCmd(u8 addr, u32 val) {
    GDWrite_u8(GX_LOAD_CP_REG);
    GDWrite_u8(addr);
    GDWrite_u32(val);
}

static inline void GDWriteXFCmdHdr(u16 addr, u8 len) {
    GDWrite_u8(GX_LOAD_XF_REG);
    GDWrite_u16(len - 1);
    GDWrite_u16(addr);
}

static inline void GDWriteXFCmd(u16 addr, u32 val) {
    GDWrite_u8(GX_LOAD_XF_REG);
    GDWrite_u16(0);
    GDWrite_u16(addr);
    GDWrite_u32(val);
}

#define GDSetFog fn_80184CB0
void GDSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    f32 A;
    f32 B;
    f32 B_mant;
    f32 C;
    f32 A_f;
    u32 b_expn;
    u32 b_m;
    u32 a_hex;
    u32 c_hex;
    u32 fsel;
    u32 proj;

    ASSERTMSGLINE(62, farz >= 0.0f, "GDSetFog: The farz should be positive value");
    ASSERTMSGLINE(63, farz >= nearz, "GDSetFog: The farz should be larger than nearz");

    fsel = type & 7;
    proj = (type >> 3) & 1;

    if (proj != 0) {
        if (farz == nearz || endz == startz) {
            A_f = 0.0f;
            C = 0.0f;
        } else {
            A = 1.0f / (endz - startz);
            A_f = (farz - nearz) * A;
            C = (startz - nearz) * A;
        }

        b_expn = 0;
        b_m = 0;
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
        b_expn = 1;
    
        while (B_mant > 1.0) {
            B_mant *= 0.5f;
            b_expn++;
        }
    
        while (B_mant > 0.0f && B_mant < 0.5) {
            B_mant *= 2.0f;
            b_expn--;
        }
    
        A_f = A / (1 << b_expn);
        b_m = (u32) (8388638.0f * B_mant);
    }

    a_hex = *(u32*)&A_f;
    c_hex = *(u32*)&C;

    GDWriteBPCmd(BP_FOG_UNK0(a_hex >> 12, 0xEE));
    GDWriteBPCmd(BP_FOG_UNK1(b_m, 0xEF));
    GDWriteBPCmd(BP_FOG_UNK2(b_expn, 0xF0));
    GDWriteBPCmd(BP_FOG_UNK3(c_hex >> 12, proj, fsel, 0xF1));
    GDWriteBPCmd(BP_FOG_COLOR(color.r, color.g, color.b, 0xF2));
}
