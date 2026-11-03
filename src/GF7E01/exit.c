#include "types.h"

extern s32 __aborting;
extern s32 __atexit_curr_func;
extern void (*__stdio_exit)(void);
extern void (*__console_exit)(void);
__declspec(section ".data") extern void (*__atexit_funcs[])(void);
__declspec(section ".dtors") extern void (*_dtors[])();
void __begin_critical_region(int);
void __end_critical_region(int);
void __kill_critical_regions(void);
void __destroy_global_chain(void);
void _ExitProcess(void);

void exit(void) {
    void (**dtor)();
    void (*fn)();

    if (__aborting == 0) {
        __begin_critical_region(0);
        __end_critical_region(0);
        __destroy_global_chain();
        dtor = _dtors;
        while ((fn = *dtor) != 0) {
            fn();
            dtor++;
        }
        if (__stdio_exit != 0) {
            __stdio_exit();
            __stdio_exit = 0;
        }
    }
    __begin_critical_region(0);
    while (__atexit_curr_func > 0) {
        __atexit_curr_func--;
        (__atexit_funcs[__atexit_curr_func])();
    }
    __end_critical_region(0);
    __kill_critical_regions();
    if (__console_exit != 0) {
        __console_exit();
        __console_exit = 0;
    }
    _ExitProcess();
}
