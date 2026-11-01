/* AXAlloc.c: shipped SDK source, reproduced as the retail object fn_80146244.
 *
 * tools/sdk_match.py proved this unit's retail .text is byte-identical to this
 * function compiled from src/sdk; the #define gives the definition the retail
 * symbol name without touching the body.
 */

#define AXAcquireVoice fn_80146244

#include <dolphin.h>
#include <dolphin/ax.h>
#include "__ax.h"

AXVPB* __AXPopFreeStack(void);
AXVPB* __AXPopStackFromBottom(u32 priority);
void __AXPushStackHead(AXVPB* p, u32 priority);
AXVPB* __AXStackHead[AX_PRIORITY_STACKS];
AXVPB* __AXStackTail[AX_PRIORITY_STACKS];
AXVPB* __AXPopFreeStack(void) {
    AXVPB* p;

    p = (void*)(u32)&__AXStackHead[0]->next;
    if (p) {
        __AXStackHead[0] = p->next;
    }
    return p;
}

AXVPB* __AXPopStackFromBottom(u32 priority) {
    AXVPB* p;

    ASSERTLINE(287, priority);
    ASSERTLINE(288, priority < AX_PRIORITY_STACKS);

    p = NULL;
    if (__AXStackHead[priority]) {
        if (__AXStackHead[priority] == __AXStackTail[priority]) {
            p = __AXStackHead[priority];
            __AXStackHead[priority] = __AXStackTail[priority] = 0;
        } else if (__AXStackTail[priority]) {
            p = __AXStackTail[priority];
            __AXStackTail[priority] = p->prev;
            __AXStackTail[priority]->next = 0;
        }
    }

    return p;
}

void __AXPushStackHead(AXVPB* p, u32 priority) {
    ASSERTLINE(261, priority);
    ASSERTLINE(262, priority < AX_PRIORITY_STACKS);

    p->next = __AXStackHead[priority];
    p->prev = 0;

    if (p->next) {
        __AXStackHead[priority]->prev = p;
        __AXStackHead[priority] = p;
    } else {
        __AXStackTail[priority] = p;
        __AXStackHead[priority] = p;
    }

    p->priority = priority;
}


AXVPB* AXAcquireVoice(u32 priority, void (*callback)(void*), u32 userContext) {
    BOOL old;
    AXVPB* p;
    u32 i;

    ASSERTLINE(361, priority);
    ASSERTLINE(362, priority < AX_PRIORITY_STACKS);

    old = OSDisableInterrupts();
    p = __AXPopFreeStack();
    if (p == 0) {
        for (i = 1; i < priority; i++) {
            p = __AXPopStackFromBottom(i);
            if (p) {
                if (p->pb.state == 1) {
                    p->depop = 1;
                }
                if (p->callback != 0) {
                    p->callback(p);
                }
                break;
            }
        }
    }

    if (p) {
        __AXPushStackHead(p, priority);
        p->callback = callback;
        p->userContext = userContext;
        __AXSetPBDefault(p);
    }

    ASSERTMSGLINE(410, __AXCheckStacks() != 0, "Voice list is trashed!\n");
    OSRestoreInterrupts(old);
    return p;
}
