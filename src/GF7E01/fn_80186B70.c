#define GDSetTexCoordScale2 fn_80186B70
#define GDOverflowed fn_8018199C
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>
#include <dolphin/os.h>

void GDSetTexCoordScale2(GXTexCoordID coord, u16 s_scale, u8 s_bias,
                         u8 s_wrap, u16 t_scale, u8 t_bias, u8 t_wrap) {
    GDWriteBPCmd(0xFE03FFFF);
    GDWriteBPCmd(BP_TEXCOORD_S_SCALE(s_scale - 1, s_bias, s_wrap, 0, 0, coord * 2 + 0x30));
    GDWriteBPCmd(BP_TEXCOORD_T_SCALE(t_scale - 1, t_bias, t_wrap, coord * 2 + 0x31));
}
