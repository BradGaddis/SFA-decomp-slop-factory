#include "types.h"

extern u8 lbl_9_data_0[];
extern s32 lbl_9_bss_270;
extern const f32 lbl_9_rodata_CC;
extern const f32 lbl_9_rodata_D0;
extern const f32 lbl_9_rodata_E8;
extern const f32 lbl_9_rodata_F0;
extern const f32 lbl_9_rodata_F4;
extern const f32 lbl_9_rodata_F8;
extern const f32 lbl_9_rodata_FC;
extern const f32 lbl_9_rodata_100;
extern const f32 lbl_9_rodata_104;

void fn_801775E4(void);
void fn_80177604(void);
void fn_8017703C(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_8018079C(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
f32 fn_80176098(f32 a, f32 b, f32 c, f32 d);
void fn_80176218(u32 a);
void fn_8015D1C4(void);
void fn_801800C4(void* a, void* b, void* c);
void fn_8_4DBC(u32 a);
void fn_9_F18(void* obj);
void fn_80180218(u32 id, f32 a, f32 b, f32 c);

void fn_9_D88(u8* obj) {
    u8* data = lbl_9_data_0;

    if (*(s32*)(obj + 0x34) < 1) {
        return;
    }
    if (*(u32*)(obj + 0xBC) != 0) {
        fn_801775E4();
        fn_8017703C(lbl_9_rodata_CC, lbl_9_rodata_CC, lbl_9_rodata_F4,
                    lbl_9_rodata_F8, lbl_9_rodata_CC, lbl_9_rodata_D0);
        fn_8018079C(lbl_9_rodata_CC, lbl_9_rodata_F4, lbl_9_rodata_F8,
                    lbl_9_rodata_CC, lbl_9_rodata_FC, lbl_9_rodata_100);
        fn_80176098(lbl_9_rodata_CC, lbl_9_rodata_CC, lbl_9_rodata_CC,
                    lbl_9_rodata_CC);
        fn_80176218(3);
        fn_8015D1C4();
        fn_801800C4(data + 0x530, data + 0x540, data + 0x550);
        lbl_9_bss_270 = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x08) = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x18) = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x28) = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x38) = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x48) = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x58) = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x68) = 0;
        *(u8*)(*(u8**)(obj + 0x190) + 0x78) = 0;
        fn_8_4DBC(*(u32*)(obj + 0xBC));
        fn_80177604();
    }
    fn_9_F18(obj);
    fn_8017703C(lbl_9_rodata_CC, lbl_9_rodata_CC, lbl_9_rodata_F4,
                lbl_9_rodata_F8, lbl_9_rodata_CC, lbl_9_rodata_D0);
    fn_80180218(0x18E3, lbl_9_rodata_E8, lbl_9_rodata_104, lbl_9_rodata_F0);
}
