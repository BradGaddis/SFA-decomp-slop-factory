#include "types.h"

typedef struct {
    u8 pad0[0xDC];
    f32 fDC;
    u8 padE0[0x114 - 0xE0];
} Ent;

__declspec(section ".data") extern Ent lbl_80328460[];
extern s32 lbl_80386B30;
extern const f32 lbl_8038B034;

u32 fn_8018E754(u32 arg0, f32 farg0) {
    f32 var_f1;

    var_f1 = farg0;
    if ((s32) arg0 >= lbl_80386B30 || (s32) arg0 < 0) {
        return 0x8000000AU;
    }
    if (var_f1 < lbl_8038B034) {
        var_f1 = lbl_8038B034;
    }
    lbl_80328460[arg0].fDC = var_f1;
    return 0U;
}
