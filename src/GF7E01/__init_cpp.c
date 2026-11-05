#include <stdlib.h>
#include <dolphin.h>
#include <dolphin/os.h>
#include "__os.h"
#define _dtors _ctors


__declspec(section ".dtors") extern void (* _dtors[])();

 void __init_cpp_801373EC(void) {
    void (* * destructor)();

	/*
	 *	call destructors
	 */
    for (destructor = _dtors; *destructor; destructor++) {
        (*destructor)();
    }
}
