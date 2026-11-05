#include "types.h"

extern f32 lbl_80389B80;
extern f32 lbl_80389B84;
extern void fn_8015D214(void *);
extern void fn_80019BE0(void);
extern void fn_80019A1C(s32);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern f32 fn_80070990(u32, void *, f32);
extern void fn_800A22B4(u32);
extern void fn_800198B8(void);
extern void fn_80019B90(void);

void fn_800F66DC(u8 *arg0) {
    fn_8015D214(arg0 + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019C50(arg0 + 0x1F0);
    fn_80019808(0, arg0 + 0x218, arg0 + 0x200);
    if (fn_80070990(M2C_FIELD(arg0, u32 *, 0x1D8), arg0 + 0x40, lbl_80389B80) > lbl_80389B84) {
        fn_800A22B4(M2C_FIELD(arg0, u32 *, 0x1D8));
    }
    fn_800198B8();
    fn_80019B90();
}
