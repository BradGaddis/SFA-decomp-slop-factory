#include "types.h"
typedef struct {
    u8 pad_000[0x100];
    s16 f_100;
    u8 pad_102[0xE];
    f32 f_110;
    u8 pad_114[4];
    f32 f_118;
} Obj;
__declspec(section ".data") extern f32 lbl_11_rodata_14B0;
__declspec(section ".data") extern f32 lbl_11_rodata_14B4;
__declspec(section ".data") extern const f32 lbl_11_rodata_14B8;
__declspec(section ".data") extern const f32 lbl_11_rodata_14C0;
__declspec(section ".data") extern f32 lbl_11_rodata_14CC;
__declspec(section ".data") extern f32 lbl_11_rodata_14E0;
__declspec(section ".data") extern const f32 lbl_11_rodata_14E4;
__declspec(section ".data") extern f32 lbl_11_rodata_14F0;
extern f32 lbl_80385B08;
void fn_11_381A0(Obj *self, s32 arg1, f32 a, f32 b, f32 c, f32 d);
void fn_8009145C(s32 a, void *b, s32 c, s32 d, f32 e, f32 f);
void fn_11_37854(Obj * __restrict self) {
    Obj *self_ = self;
    if (self_->f_110 > lbl_11_rodata_14E0) {
        fn_11_381A0(self_, 0, lbl_11_rodata_14CC, lbl_11_rodata_14B0, lbl_11_rodata_14F0, lbl_11_rodata_14E4);
    }
    (*self_).f_118 = self_->f_118 + lbl_80385B08;
    if (self_->f_118 >= lbl_11_rodata_14E0) {
        self_->f_118 = lbl_11_rodata_14C0;
        fn_8009145C(0x39, (u8 *) self_ + 0x80, 0, 0, lbl_11_rodata_14B8, lbl_11_rodata_14C0);
    }
    self_->f_110 = self_->f_110 - lbl_80385B08;
    if (self_->f_110 <= lbl_11_rodata_14C0) {
        self_->f_110 = lbl_11_rodata_14B4;
        self_->f_100 = self_->f_100 + 1;
    }
}
