#define GDSetTexCached fn_8018687C
#define GDOverflowed fn_8018199C
#define GDTexImage1Ids lbl_80385A10
#define GDTexImage2Ids lbl_80385A18
#define __GDCurrentDL lbl_80386AF0
#include <dolphin/gd.h>
#include <dolphin/os.h>

extern u8 GD2HWFiltConv[] ;

extern u8 GDTexMode0Ids[8] ;
extern u8 GDTexMode1Ids[8] ;
extern u8 GDTexImage0Ids[8] ;
extern u8 GDTexImage1Ids[8] ;
extern u8 GDTexImage2Ids[8] ;
extern u8 GDTexImage3Ids[8] ;
extern u8 GDTexTlutIds[8] ;

void GDSetTexCached(GXTexMapID id, u32 tmem_even, GXTexCacheSize size_even,
                    u32 tmem_odd, GXTexCacheSize size_odd) {
    GDWriteBPCmd(BP_TEX_CACHE_EVEN(tmem_even >> 5, size_even + 3, size_even + 3, 0, GDTexImage1Ids[id]));

    if (size_odd != 3 && tmem_odd < 0x100000) {
        GDWriteBPCmd(BP_TEX_CACHE_ODD(tmem_odd >> 5, size_odd + 3, size_odd + 3, GDTexImage2Ids[id]));
    }
}
