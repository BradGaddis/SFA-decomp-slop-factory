#include "types.h"

extern f32 fn_80020650();
extern void fn_8015CD34();
extern void fn_8015CD98();
extern s32 fn_80023914();
extern s32 fn_80023E60();
extern u8 lbl_802A65A0[];
extern const f32 lbl_80387088;
extern const f32 lbl_8038708C;
extern const f32 lbl_80387098;
extern const f32 lbl_803870A0;

u32 fn_800259EC(u8 *arg0, u8 *arg1, f32 farg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp10 (*(f32 *)(sp_frame + 0x0))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))
#define arg_sp30 (*(f32 *)(sp_frame + 0x20))
#define arg_sp34 (*(f32 *)(sp_frame + 0x24))
#define arg_sp38 (*(f32 *)(sp_frame + 0x28))

    s16 count;
    u32 var_r3;
    u16 mask;
    u16 flags;
    u8 kind;
    u8 found_flag;
    u8 *found;
    u8 *it;
    u8 *p;
    u8 *obj;
    s32 i;
    u8 sel;

    found = NULL;
    M2C_FIELD(arg1, void **, 0) = NULL;
    M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_80387088;
    count = M2C_FIELD(lbl_802A65A0, s16 *, 8);
    it = M2C_FIELD(lbl_802A65A0, u8 **, 0);
    if (fn_80020650(arg0 + 4, arg0 + 0x10, &lbl_802A65A0) < lbl_8038708C) {
        return 0U;
    }
    fn_8015CD34();
    sel = M2C_FIELD(arg0, u8 *, 0x2A);
    found_flag = 0;
    arg_sp10 = lbl_80387098;
    mask = (u16)((u16)((1u << sel) & -(u32)(sel < 4u)) | 0x2000);
    for (i = 0; i < count; i++, it += 0xA0) {
        p = M2C_FIELD(it, u8 **, 0);
        if (p == NULL) continue;
        if (M2C_FIELD(p, u32 *, 0) != M2C_FIELD(it, u32 *, 4)) continue;
        if (M2C_FIELD(arg0, u32 *, 0) == (u32) p) continue;
        flags = M2C_FIELD(p, u16 *, 0xC8);
        if ((mask & flags) != 0) continue;
        if ((M2C_FIELD(arg0, u32 *, 0x24) & flags) == 0) continue;
        var_r3 = 0;
        obj = M2C_FIELD(p, u8 **, 0xC0);
        kind = M2C_FIELD(obj, u8 *, 0x1C);
        if ((s32) kind == 2) {
            var_r3 = fn_80023E60((u32) &arg_sp10, (u32) &arg_sp30, (u32) &arg_sp20, arg0 + 4, (u32) (it + 0x10), (u32) obj, (u32) (it + 0x50), 0);
        } else if ((s32) kind == 1) {
            var_r3 = fn_80023914((u32) &arg_sp10, (u32) &arg_sp30, (u32) &arg_sp20, arg0 + 4, (u32) (it + 0x10), (u32) obj, (u32) (it + 0x50), 0);
        }
        if (var_r3 != 0) {
            found = it;
            M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(it, u32 *, 0);
            found_flag = M2C_FIELD(p, u8 *, 0xCC);
        }
    }
    fn_8015CD98();
    if (arg_sp10 <= lbl_803870A0) {
        M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(found, u32 *, 0);
        M2C_FIELD(arg1, f32 *, 8) = arg_sp30;
        M2C_FIELD(arg1, f32 *, 0xC) = arg_sp34;
        M2C_FIELD(arg1, f32 *, 0x10) = arg_sp38;
        M2C_FIELD(arg1, f32 *, 0x14) = arg_sp20;
        M2C_FIELD(arg1, f32 *, 0x18) = arg_sp24;
        M2C_FIELD(arg1, f32 *, 0x1C) = arg_sp28;
        M2C_FIELD(arg1, f32 *, 4) = arg_sp10;
        M2C_FIELD(arg1, u8 *, 0x20) = found_flag;
        return M2C_FIELD(found, u32 *, 0);
    }
    return 0U;
}
