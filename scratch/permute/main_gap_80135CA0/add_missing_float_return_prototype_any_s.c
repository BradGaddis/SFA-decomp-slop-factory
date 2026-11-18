#include "types.h"

#define AT_ADDRESS(addr) : (addr)

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;

struct OSMutex {
    OSThreadQueue queue;   /* 0x00 */
    OSThread *thread;      /* 0x08 */
    s32 count;             /* 0x0c */
    OSMutex *next;         /* 0x10 */
    OSMutex *prev;         /* 0x14 */
};

typedef struct OSContext {
    u32 gpr[32];           /* 0x000 */
    u32 cr;                /* 0x080 */
    u32 lr;                /* 0x084 */
    u32 ctr;               /* 0x088 */
    u32 xer;               /* 0x08c */
    f64 fpr[32];           /* 0x090 */
    u32 fpscr_pad;         /* 0x190 */
    u32 fpscr;             /* 0x194 */
    u32 srr0;              /* 0x198 */
    u32 srr1;              /* 0x19c */
    u16 mode;              /* 0x1a0 */
    u16 state;             /* 0x1a2 */
    u32 gqr[8];            /* 0x1a4 */
    f64 psf[32];           /* 0x1c4 */
} OSContext;

struct OSThread {
    OSContext context;     /* 0x000 */
    u16 state;             /* 0x2c8 */
    u16 attr;              /* 0x2ca */
    s32 suspend;           /* 0x2cc */
    s32 priority;          /* 0x2d0 */
    s32 base;              /* 0x2d4 */
    void *val;             /* 0x2d8 */
    OSThreadQueue *queue;  /* 0x2dc */
    OSThread *next;        /* 0x2e0 */
    OSThread *prev;        /* 0x2e4 */
    OSThreadQueue joinQueue;   /* 0x2e8 */
    OSMutex *mutex;        /* 0x2f0 */
    OSMutexQueue queueMutex;   /* 0x2f4 */
    OSThread *activeNext;  /* 0x2fc */
    OSThread *activePrev;  /* 0x300 */
    u32 *stackBase;        /* 0x304 */
    u32 *stackEnd;         /* 0x308 */
    u32 unk30c;            /* 0x30c */
    u32 unk310;            /* 0x310 */
    u32 unk314;            /* 0x314 */
};

typedef struct {
    OSThreadQueue runQueue[32];   /* 0x000 */
    OSThread idleThread;          /* 0x100 */
    OSThread defaultThread;       /* 0x418 */
    OSContext idleContext;        /* 0x730 */
    OSContext defaultContext;     /* 0x9f8 */
} OSGlobal;

extern OSGlobal RunQueue_802DD8F8;
extern u32 * _stack_addr[];
extern u32 * _stack_end[];
extern u8 __OSErrorTable[];
extern s32 RunQueueBits_80386540;
extern s32 RunQueueHint_80386544;
extern s32 Reschedule_80386548;
extern void (*SwitchThreadCallback_803857C0)(OSThread *from, OSThread *to);
extern u32 lbl_803857A0;

#define __OSCurrentContext (*(OSContext **)0x800000D8)
#define __OSActiveThreadQueue (*(OSThreadQueue *)0x800000DC)
#define __OSCurrentThread (*(OSThread **)0x800000E4)

extern void OSClearContext(OSContext *context);
extern void OSSetCurrentContext(OSContext *context);
extern void OSLoadContext(OSContext *context);
extern BOOL OSDisableInterrupts(void);
extern void OSRestoreInterrupts(BOOL level);
extern void OSEnableInterrupts(void);
extern OSThread *fn_8012F7D8(void);
extern BOOL fn_8012F7E4(void);
extern u32 *fn_8012F93C(void);
extern void fn_8012F998(OSThread *thread, void *func, void *stack);
extern void fn_80134520(OSThread *thread);

extern s32 __cntlzw(u32);

static OSThread *SelectThread(s32 yield);

static void OSInitThreadQueue(OSThreadQueue *queue);
void OSClearStack(u8 val);
void fn_801365AC(OSThread *thread);
void fn_80135ECC(OSThread *thread);
void fn_80136D30(OSThreadQueue *queue);
OSThread *fn_80135F70(OSThread *thread, s32 priority);

void fn_80135CA0(void) {
}

void __OSThreadInit(void) {
    OSThread *thread = &RunQueue_802DD8F8.defaultThread;
    s32 i;

    RunQueue_802DD8F8.defaultThread.state = 2;
    RunQueue_802DD8F8.defaultThread.attr = 1;
    RunQueue_802DD8F8.defaultThread.priority = 0x10;
    RunQueue_802DD8F8.defaultThread.base = 0x10;
    RunQueue_802DD8F8.defaultThread.suspend = 0;
    RunQueue_802DD8F8.defaultThread.val = (void *)-1;
    RunQueue_802DD8F8.defaultThread.mutex = 0;
    OSInitThreadQueue(&RunQueue_802DD8F8.defaultThread.joinQueue);
    RunQueue_802DD8F8.defaultThread.queueMutex.head = 0;
    RunQueue_802DD8F8.defaultThread.queueMutex.tail = 0;
    __OSCurrentContext = &thread->context;
    OSClearContext(&thread->context);
    OSSetCurrentContext(&thread->context);
    thread->stackBase = (u32 *)_stack_addr;
    thread->stackEnd = (u32 *)_stack_end;
    *thread->stackEnd = 0xDEAEBABE;
    SwitchThreadCallback(__OSCurrentThread, thread);
    __OSCurrentThread = thread;
    OSClearStack(0);
    RunQueueBits_80386540 = 0;
    RunQueueHint_80386544 = 0;
    for (i = 0; i < 32; i++) {
        OSInitThreadQueue(&RunQueue_802DD8F8.runQueue[i]);
    }
    OSInitThreadQueue(&__OSActiveThreadQueue);
    if (__OSActiveThreadQueue.head) {
        __OSActiveThreadQueue.head->activePrev = thread;
    } else {
        __OSActiveThreadQueue.tail = thread;
    }
    thread->activeNext = __OSActiveThreadQueue.head;
    thread->activePrev = 0;
    __OSActiveThreadQueue.head = thread;
    OSClearContext(&RunQueue_802DD8F8.idleContext);
    Reschedule_80386548 = 0;
}

void OSInitThreadQueue(OSThreadQueue *queue) {
    queue->tail = 0;
    queue->head = 0;
}

OSThread *fn_80135E0C(void) {
    return __OSCurrentThread;
}

s32 fn_80135E18(OSThread *thread) {
    u16 state = thread->state;
    return (state == 8 || state == 0) ? 1 : 0;
}

s32 OSDisableScheduler(void) {
    s32 old;
    BOOL level = OSDisableInterrupts();

    old = Reschedule_80386548;
    Reschedule_80386548 = old + 1;
    OSRestoreInterrupts(level);
    return old;
}

s32 OSEnableScheduler(void) {
    s32 old;
    BOOL level = OSDisableInterrupts();

    old = Reschedule_80386548;
    Reschedule_80386548 = old - 1;
    OSRestoreInterrupts(level);
    return old;
}

static void InsertThread(OSThread *thread) {
    OSThreadQueue *queue = thread->queue;
    if (queue->tail) {
        queue->tail->next = thread;
    } else {
        queue->head = thread;
    }
    thread->prev = queue->tail;
    thread->next = 0;
    queue->tail = thread;
    RunQueueBits_80386540 |= 1 << (31 - thread->priority);
    RunQueueHint_80386544 = 1;
}

static void RemoveThread(OSThread *thread) {
    OSThread *next = thread->next;
    OSThreadQueue *queue = thread->queue;
    OSThread *prev = thread->prev;

    if (next) {
        next->prev = prev;
    } else {
        queue->tail = prev;
    }
    if (prev) {
        prev->next = next;
    } else {
        queue->head = next;
    }
    if (!queue->head) {
        RunQueueBits_80386540 &= ~(1 << (31 - thread->priority));
    }
    thread->queue = 0;
}

static s32 GetThreadPriority(OSThread *thread) {
    s32 priority = thread->base;
    OSMutex *mutex = thread->queueMutex.head;
    OSThread *owner;

    while (mutex) {
        owner = mutex->queue.head;
        if (owner && owner->priority < priority) {
            priority = owner->priority;
        }
        mutex = mutex->next;
    }
    return priority;
}

void fn_80135ECC(OSThread *thread) {
    RemoveThread(thread);
}

s32 fn_80135F34(OSThread *thread) {
    return GetThreadPriority(thread);
}

OSThread *fn_80135F70(OSThread *thread, s32 priority) {
    OSThreadQueue *queue;
    OSThread *t;

    switch (thread->state) {
    case 1:
        fn_80135ECC(thread);
        thread->priority = priority;
        queue = &RunQueue_802DD8F8.runQueue[priority];
        thread->queue = queue;
        if (queue->tail) {
            queue->tail->next = thread;
        } else {
            queue->head = thread;
        }
        thread->prev = queue->tail;
        thread->next = 0;
        queue->tail = thread;
        RunQueueBits_80386540 |= 1 << (31 - priority);
        RunQueueHint_80386544 = 1;
        break;
    case 2:
    case 4:
        RemoveThread(thread);
        thread->priority = priority;
        t = thread->queue->head;
        while (t) {
            if (t->priority > thread->priority) {
                break;
            }
            t = t->next;
        }
        if (!t) {
            OSThread *tail = thread->queue->tail;
            if (tail) {
                tail->next = thread;
            } else {
                thread->queue->head = thread;
            }
            thread->prev = tail;
            thread->next = 0;
            thread->queue->tail = thread;
        } else {
            thread->next = t;
            thread->prev = t->prev;
            t->prev = thread;
            if (thread->prev) {
                thread->prev->next = thread;
            } else {
                thread->queue->head = thread;
            }
        }
        if (thread->mutex) {
            return thread->mutex->thread;
        }
        break;
    case 3:
        RunQueueHint_80386544 = 1;
        thread->priority = priority;
        break;
    default:
        break;
    }
    return 0;
}

static OSThread *SelectThread(s32 yield) {
    OSThread *thread;
    OSThread *current;
    s32 enabled;

    if (Reschedule_80386548 > 0) {
        return 0;
    }
    if ((thread = fn_8012F7D8()) != __OSCurrentThread) {
        return 0;
    }
    current = __OSCurrentThread;
    if (current) {
        if (current->state == 2) {
            if (!yield || current->priority <= __cntlzw(RunQueueBits_80386540)) {
                return 0;
            }
            current->state = 1;
            current->queue = &RunQueue_802DD8F8.runQueue[current->priority];
            InsertThread(current);
            if (current->mutex) {
                if (!fn_8012F7E4()) {
                    return 0;
                }
            }
        }
    }
    if (!RunQueueBits_80386540) {
        SwitchThreadCallback(__OSCurrentThread, 0);
        __OSCurrentThread = 0;
        OSSetCurrentContext(&RunQueue_802DD8F8.idleContext);
        do {
            OSEnableInterrupts();
            while (!RunQueueBits_80386540) { }
            OSDisableInterrupts();
        } while (!RunQueueBits_80386540);
        OSClearContext(&RunQueue_802DD8F8.idleContext);
    }
    RunQueueHint_80386544 = 0;
    {
        s32 index = __cntlzw(RunQueueBits_80386540);
        OSThreadQueue *queue = &RunQueue_802DD8F8.runQueue[index];
        thread = queue->head;
        {
            OSThread *next = thread->next;
            if (next) {
                next->prev = 0;
            } else {
                queue->tail = 0;
            }
            queue->head = next;
            if (!queue->head) {
                RunQueueBits_80386540 &= ~(1 << (31 - index));
            }
        }
    }
    thread->queue = 0;
    thread->state = 2;
    SwitchThreadCallback(__OSCurrentThread, thread);
    __OSCurrentThread = thread;
    OSSetCurrentContext(&thread->context);
    OSLoadContext(&thread->context);
    return thread;
}

void __OSReschedule(void) {
    if (RunQueueHint_80386544) {
        SelectThread(0);
    }
}

void fn_80136388(void) {
    BOOL level = OSDisableInterrupts();
    SelectThread(1);
    OSRestoreInterrupts(level);
}

BOOL fn_801363C4(OSThread *thread, void *func, void *param, void *stack, u32 stackSize,
                 s32 priority, u16 attr) {
    OSThread *t;

    if (priority < 0 || priority > 31) {
        return 0;
    }
    thread->state = 1;
    thread->attr = attr & 1;
    thread->base = priority;
    thread->priority = priority;
    thread->suspend = 1;
    thread->val = (void *)-1;
    thread->mutex = 0;
    thread->joinQueue.head = 0;
    thread->joinQueue.tail = 0;
    thread->queueMutex.head = 0;
    thread->queueMutex.tail = 0;
    ((u32 *)stack)[-1] = 0;
    ((u32 *)stack)[-2] = 0;
    fn_8012F998(thread, func, (u32 *)(((u32)stack & ~7) - 8));
    thread->context.lr = (u32)fn_801365AC;
    thread->context.gpr[3] = (u32)param;
    thread->stackBase = stack;
    thread->stackEnd = (u32 *)((u8 *)stack - stackSize);
    *thread->stackEnd = 0xDEAEBABE;
    thread->unk30c = 0;
    thread->unk310 = 0;
    thread->unk314 = 0;
    {
        BOOL level = OSDisableInterrupts();
        if (__OSErrorTable[0x40] != 0) {
            thread->context.srr1 |= 0x900;
            thread->context.state |= 1;
            thread->context.fpscr = (lbl_803857A0 & 0xF8) | 4;
            {
                u32 *p = (u32 *)&thread->context.fpr[0];
                u32 *q = (u32 *)&thread->context.psf[0];
                s32 i;
                for (i = 0; i < 4; i++) {
                    s32 k;
                    for (k = 0; k < 8; k += 2) {
                        p[k + 1] = 0xFFFFFFFF;
                        p[k] = 0xFFFFFFFF;
                        q[k + 1] = 0xFFFFFFFF;
                        q[k] = 0xFFFFFFFF;
                    }
                    p += 0x10;
                    q += 0x10;
                }
            }
        }
        {
            if (!__OSActiveThreadQueue.head) {
                __OSActiveThreadQueue.tail = thread;
            } else {
                __OSActiveThreadQueue.head->activePrev = thread;
            }
            thread->activeNext = __OSActiveThreadQueue.head;
            thread->activePrev = 0;
            __OSActiveThreadQueue.head = thread;
        }
        OSRestoreInterrupts(level);
    }
    return 1;
}

void fn_801365AC(OSThread *thread) {
    BOOL level = OSDisableInterrupts();
    OSThread *current = __OSCurrentThread;

    OSClearContext(&current->context);
    if (current->attr & 1) {
        OSThread *next = current->activeNext;
        OSThread *prev = current->activePrev;
        if (next) {
            next->activePrev = prev;
        } else {
            __OSActiveThreadQueue.tail = prev;
        }
        if (prev) {
            prev->activeNext = next;
        } else {
            __OSActiveThreadQueue.head = next;
        }
        current->state = 0;
    } else {
        current->state = 8;
        current->val = thread;
    }
    fn_80134520(current);
    fn_80136D30(&current->joinQueue);
    RunQueueHint_80386544 = 1;
    if (RunQueueHint_80386544) {
        SelectThread(0);
    }
    OSRestoreInterrupts(level);
}

void fn_80136690(OSThread *thread) {
    BOOL level = OSDisableInterrupts();

    switch (thread->state) {
    case 1:
        if (thread->suspend > 0) {
            break;
        }
        fn_80135ECC(thread);
        break;
    case 2:
    case 4:
        RemoveThread(thread);
        thread->queue = 0;
        if (thread->suspend > 0) {
            break;
        }
        if (thread->mutex) {
            OSThread *t = thread->mutex->thread;
            while (t) {
                if (t->suspend > 0) {
                    break;
                }
                if (t->priority == fn_80135F34(t)) {
                    break;
                }
                t = fn_80135F70(t, 0);
            }
        }
        break;
    case 3:
        RunQueueHint_80386544 = 1;
        break;
    default:
        OSRestoreInterrupts(level);
        return;
    }
    OSClearContext(&thread->context);
    if (thread->attr & 1) {
        OSThread *next = thread->activeNext;
        OSThread *prev = thread->activePrev;
        if (next) {
            next->activePrev = prev;
        } else {
            __OSActiveThreadQueue.tail = prev;
        }
        if (prev) {
            prev->activeNext = next;
        } else {
            __OSActiveThreadQueue.head = next;
        }
        thread->state = 0;
    } else {
        thread->state = 8;
    }
    fn_80134520(thread);
    fn_80136D30(&thread->joinQueue);
    if (RunQueueHint_80386544) {
        SelectThread(0);
    }
    OSRestoreInterrupts(level);
}

s32 fn_8013684C(OSThread *thread) {
    s32 old;
    BOOL level = OSDisableInterrupts();

    old = thread->suspend;
    thread->suspend = old - 1;
    if (thread->suspend < 0) {
        thread->suspend = 0;
        goto done;
    }
    if (thread->suspend != 0) {
        goto done;
    }
    switch (thread->state) {
    case 1:
        thread->priority = GetThreadPriority(thread);
        thread->queue = &RunQueue_802DD8F8.runQueue[thread->priority];
        InsertThread(thread);
        break;
    case 4:
        RemoveThread(thread);
        thread->priority = GetThreadPriority(thread);
        InsertThread(thread);
        if (thread->mutex) {
            OSThread *t = thread->mutex->thread;
            while (t) {
                if (t->suspend > 0) {
                    break;
                }
                if (t->priority == fn_80135F34(t)) {
                    break;
                }
                /* add `extern f32 fn_80135F70(s32);` at file scope if retail shows a bare `bl` with no conversion */
                t = fn_80135F70(t, 0);
            }
        }
        break;
    }
    if (RunQueueHint_80386544) {
        SelectThread(0);
    }
done:
    OSRestoreInterrupts(level);
    return old;
}

s32 fn_80136AD4(OSThread *thread) {
    s32 old;
    BOOL level = OSDisableInterrupts();

    old = thread->suspend;
    thread->suspend = old + 1;
    if (old != 0) {
        goto done;
    }
    switch (thread->state) {
    case 1:
        thread->suspend = 1;
        RunQueueHint_80386544 = 1;
        break;
    case 2:
        RemoveThread(thread);
        thread->priority = 0x20;
        thread->queue = &RunQueue_802DD8F8.runQueue[0x20];
        InsertThread(thread);
        if (thread->mutex) {
            OSThread *t = thread->mutex->thread;
            while (t) {
                if (t->suspend > 0) {
                    break;
                }
                if (t->priority == fn_80135F34(t)) {
                    break;
                }
                t = fn_80135F70(t, 0);
            }
        }
        break;
    case 3:
        break;
    }
    if (RunQueueHint_80386544) {
        SelectThread(0);
    }
done:
    OSRestoreInterrupts(level);
    return old;
}

void fn_80136C44(OSThreadQueue *queue) {
    BOOL level = OSDisableInterrupts();
    OSThread *current = __OSCurrentThread;
    OSThread *t;

    current->state = 4;
    current->queue = queue;
    t = queue->head;
    while (t) {
        if (t->priority > current->priority) {
            break;
        }
        t = t->next;
    }
    if (!t) {
        if (queue->tail) {
            queue->tail->next = current;
        } else {
            queue->head = current;
        }
        current->prev = queue->tail;
        current->next = 0;
        queue->tail = current;
    } else {
        current->next = t;
        current->prev = t->prev;
        t->prev = current;
        if (current->prev) {
            current->prev->next = current;
        } else {
            queue->head = current;
        }
    }
    RunQueueHint_80386544 = 1;
    if (RunQueueHint_80386544) {
        SelectThread(0);
    }
    OSRestoreInterrupts(level);
}

void fn_80136D30(OSThreadQueue *queue) {
    OSThread *thread;
    BOOL level = OSDisableInterrupts();

    while ((thread = queue->head) != 0) {
        OSThread *next = thread->next;
        if (next) {
            next->prev = 0;
        } else {
            queue->tail = 0;
        }
        queue->head = next;
        thread->state = 1;
        if (thread->suspend <= 0) {
            thread->queue = &RunQueue_802DD8F8.runQueue[thread->priority];
            InsertThread(thread);
        }
    }
    if (RunQueueHint_80386544) {
        SelectThread(0);
    }
    OSRestoreInterrupts(level);
}

BOOL fn_80136E34(OSThread *thread, s32 priority) {
    BOOL level;
    OSThread *t;

    if (priority < 0 || priority > 31) {
        return 0;
    }
    level = OSDisableInterrupts();
    if (thread->base != priority) {
        thread->base = priority;
        t = thread;
        while (t) {
            if (t->suspend > 0) {
                break;
            }
            if (t->priority == fn_80135F34(t)) {
                break;
            }
            t = fn_80135F70(t, 0);
        }
        if (RunQueueHint_80386544) {
            SelectThread(0);
        }
    }
    OSRestoreInterrupts(level);
    return 1;
}

s32 fn_80136EF4(OSThread *thread) {
    return thread->base;
}

void OSClearStack(u8 val) {
    u32 pattern;
    u32 *sp;
    u32 *end;
    u32 size;
    u32 i;

    pattern = (val << 24) | (val << 16) | (val << 8) | val;
    end = fn_8012F93C();
    sp = __OSCurrentThread->stackEnd + 1;
    size = ((u32)end - (u32)sp) >> 2;
    for (i = 0; i < size; i++) {
        *sp++ = pattern;
    }
}
