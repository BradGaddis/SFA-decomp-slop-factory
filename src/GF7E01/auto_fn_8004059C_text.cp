#include "types.h"

extern "C" void fn_8003B898(void *arg0, void *arg1, void *arg2, f32 arg4, s32 arg3);
extern "C" const f32 lbl_80387540;

extern "C" void fn_8004059C(u32 arg0, u32 arg1) {
    f32 temp_f0;
    f32 var_f2;

    if (arg1 != 0U || *(f32 *)(arg0 + 0x130) < lbl_80387540) {
        var_f2 = lbl_80387540;
        *(f32 *)(arg0 + 0x130) = *(f32 *)(arg0 + 0x130) + *(f32 *)(arg0 + 0x134);
        temp_f0 = *(f32 *)(arg0 + 0x130);
        if (temp_f0 > var_f2) {
        } else {
            var_f2 = temp_f0;
        }
        *(f32 *)(arg0 + 0x130) = var_f2;
        fn_8003B898((void *)(arg0 + 0x04), (void *)(arg0 + 0xCC), (void *)(arg0 + 0x68),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
        fn_8003B898((void *)(arg0 + 0x10), (void *)(arg0 + 0xD8), (void *)(arg0 + 0x74),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
        fn_8003B898((void *)(arg0 + 0x1C), (void *)(arg0 + 0xE4), (void *)(arg0 + 0x80),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
        fn_8003B898((void *)(arg0 + 0x28), (void *)(arg0 + 0xF0), (void *)(arg0 + 0x8C),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
        fn_8003B898((void *)(arg0 + 0x34), (void *)(arg0 + 0xFC), (void *)(arg0 + 0x98),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
        fn_8003B898((void *)(arg0 + 0x40), (void *)(arg0 + 0x108), (void *)(arg0 + 0xA4),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
        fn_8003B898((void *)(arg0 + 0x4C), (void *)(arg0 + 0x114), (void *)(arg0 + 0xB0),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
        fn_8003B898((void *)(arg0 + 0x58), (void *)(arg0 + 0x120), (void *)(arg0 + 0xBC),
                    *(f32 *)(arg0 + 0x130), *(s32 *)(arg0 + 0x138));
    }
}
