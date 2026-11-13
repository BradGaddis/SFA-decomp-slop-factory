#include "types.h"

extern u8 lbl_19_bss_8500[];
extern s32 fn_801437F4(void);
extern void fn_80143B14(s32);
extern void fn_19_9160(void);
extern void fn_19_9700(u8 *, u32);
extern s32 fn_80143700(void (*)(void));
extern void fn_19_97E0(void);
extern s32 fn_801437CC(void);
extern void fn_80143744(u8 *, u32);
extern void fn_801437DC(void);
void fn_19_98A0(void) {
    u8 *p = lbl_19_bss_8500;
    if (fn_801437F4() == 0) fn_80143B14(0);
    fn_19_9160();
    fn_19_9700((u8 *)((u32 *)p + 8), 0xC80);
    fn_19_9700((u8 *)(((u32 *)p + 8) + (0xC80 / 4)), 0xC80);
    *(u32 *) p = 0;
    *(u32 *) (p + 4) = fn_80143700(fn_19_97E0);
    if (fn_801437CC() == 0) {
        fn_80143744((u8 *)((u32 *)p + 8), 0x80);
        fn_801437DC();
    }
}
