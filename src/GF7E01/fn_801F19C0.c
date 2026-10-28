#include "types.h"

extern s32 __aborting;
extern s32 __atexit_curr_func;
extern void (*__console_exit)(void);
extern void (*__atexit_funcs[])(void);
extern void fn_801FA568(s32);
void __begin_critical_region(int);
void __end_critical_region(int);
void __kill_critical_regions(void);
void _ExitProcess(void);

void fn_801F19C0(void) {
    fn_801FA568(1);
    __aborting = 1;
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
