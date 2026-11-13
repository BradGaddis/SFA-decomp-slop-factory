#include "types.h"

extern "C" {
extern int __register_fragment(void *info, void *r2);
extern void __unregister_fragment(int id);
extern u8 _eti_init_info[];
extern void *GetR2__Fv_801F02AC(void);
extern int fragmentID_80385A80;
}

void __fini_cpp_exceptions(void) {
    if (fragmentID_80385A80 != -2) {
        __unregister_fragment(fragmentID_80385A80);
        fragmentID_80385A80 = -2;
    }
}

void __init_cpp_exceptions(void) {
    if (fragmentID_80385A80 == -2) {
        fragmentID_80385A80 = __register_fragment(_eti_init_info, GetR2__Fv_801F02AC());
    }
}

__declspec(section ".ctors") void (*const __init_cpp_exceptions_reference)(void) = __init_cpp_exceptions;
__declspec(section ".dtors") void (*const __fini_cpp_exceptions_reference)(void) = __fini_cpp_exceptions;

extern "C" void __destroy_global_chain(void);
__declspec(section ".dtors") void (*const __destroy_global_chain_reference)(void) = __destroy_global_chain;
