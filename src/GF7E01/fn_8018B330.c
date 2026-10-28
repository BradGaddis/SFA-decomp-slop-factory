#include "types.h"

typedef struct {
    f32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
} Entry;

extern Entry lbl_80325948[];
extern const f32 lbl_8038AFA4;

s32 fn_8018B330(s32 *idx) {
    if (idx == NULL || *idx >= 0x100) {
        return (s32)0x80000019;
    }
    lbl_80325948[*idx].f0 = lbl_8038AFA4;
    lbl_80325948[*idx].f4 = 0;
    lbl_80325948[*idx].f8 = 0;
    return 0;
}
