#include "types.h"

typedef struct { f32 x; f32 y; u32 z; } E;
extern E lbl_80332640[8];
extern const f32 lbl_8038B034;
u32 fn_8018E7A8(s32 idx) {
    if (idx < 0 || idx >= 8) return 0x8000000A;
    lbl_80332640[idx].x = lbl_8038B034;
    lbl_80332640[idx].y = lbl_8038B034;
    lbl_80332640[idx].z = 0;
    return 0;
}
