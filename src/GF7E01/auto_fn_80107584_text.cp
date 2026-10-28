#include "types.h"

typedef struct {
    u8 unk0[0x38];
    s16 unk38;
} Sp80107584;

extern "C" {

extern "C" void fn_8001A598(u32, Sp80107584 *);

u32 fn_80107584(u32 arg0) {
    Sp80107584 sp;

    fn_8001A598(arg0, &sp);
    return (u32) ((3 - sp.unk38) | (sp.unk38 - 3)) >> 0x1FU;
}

}
