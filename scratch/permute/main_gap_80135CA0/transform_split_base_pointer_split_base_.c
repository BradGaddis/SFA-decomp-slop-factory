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
        OSThreadQueue * queue_b____________ = thread->queue;
        queue_b____________->head = thread;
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
        OSThreadQueue * queue_b___________ = thread->queue;
        queue_b___________->tail = prev;
    }
    if (prev) {
        prev->next = next;
    } else {
        OSThreadQueue * queue_b__________ = thread->queue;
        queue_b__________->head = next;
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
        OSThreadQueue * queue_b_________ = thread->queue;
        owner = mutex->queue_b_________.head;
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
        OSThreadQueue * queue_b________ = thread->queue;
    case 1:
        fn_80135ECC(thread);
        thread->priority = priority;
        queue_b________ = &RunQueue_802DD8F8.runQueue[priority];
        thread->queue_b________ = queue_b________;
        if (queue_b________->tail) {
            queue_b________->tail->next = thread;
        } else {
            queue_b________->head = thread;
        }
        thread->prev = queue_b________->tail;
        thread->next = 0;
        queue_b________->tail = thread;
        RunQueueBits_80386540 |= 1 << (31 - priority);
        RunQueueHint_80386544 = 1;
        break;
    case 2:
    case 4:
        RemoveThread(thread);
        thread->priority = priority;
        t = thread->queue_b________->head;
        while (t) {
            if (t->priority > thread->priority) {
                break;
            }
            t = t->next;
        }
        if (!t) {
            OSThread *tail = thread->queue_b________->tail;
            if (tail) {
                tail->next = thread;
            } else {
                thread->queue_b________->head = thread;
            }
            thread->prev = tail;
            thread->next = 0;
            thread->queue_b________->tail = thread;
        } else {
            thread->next = t;
            thread->prev = t->prev;
            t->prev = thread;
            if (thread->prev) {
                thread->prev->next = thread;
            } else {
                thread->queue_b________->head = thread;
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
        OSThreadQueue * queue_b_______ = thread->queue;
        if (current->state == 2) {
            if (!yield || current->priority <= __cntlzw(RunQueueBits_80386540)) {
                return 0;
            }
            current->state = 1;
            current->queue_b_______ = &RunQueue_802DD8F8.runQueue[current->priority];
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
        OSThreadQueue * queue_b______ = thread->queue;
        s32 index = __cntlzw(RunQueueBits_80386540);
        OSThreadQueue *queue_b______ = &RunQueue_802DD8F8.runQueue[index];
        thread = queue_b______->head;
        {
            OSThread *next = thread->next;
            if (next) {
                next->prev = 0;
            } else {
                queue_b______->tail = 0;
            }
            queue_b______->head = next;
            if (!queue_b______->head) {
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
        OSThreadQueue * queue_b_____ = thread->queue;
    case 1:
        if (thread->suspend > 0) {
            break;
        }
        fn_80135ECC(thread);
        break;
    case 2:
    case 4:
        RemoveThread(thread);
        thread->queue_b_____ = 0;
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
        OSThreadQueue * queue_b____ = thread->queue;
    case 1:
        thread->priority = GetThreadPriority(thread);
        thread->queue_b____ = &RunQueue_802DD8F8.runQueue[thread->priority];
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
        OSThreadQueue * queue_b___ = thread->queue;
    case 1:
        thread->suspend = 1;
        RunQueueHint_80386544 = 1;
        break;
    case 2:
        RemoveThread(thread);
        thread->priority = 0x20;
        thread->queue_b___ = &RunQueue_802DD8F8.runQueue[0x20];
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
        OSThreadQueue * queue_b__ = thread->queue;
        if (queue_b__->tail) {
            queue_b__->tail->next = current;
        } else {
            queue_b__->head = current;
        }
        current->prev = queue_b__->tail;
        current->next = 0;
        queue_b__->tail = current;
    } else {
        OSThreadQueue * queue_b_ = thread->queue;
        current->next = t;
        current->prev = t->prev;
        t->prev = current;
        if (current->prev) {
            current->prev->next = current;
        } else {
            queue_b_->head = current;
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
        OSThreadQueue * queue_b = thread->queue;
        OSThread *next = thread->next;
        if (next) {
            next->prev = 0;
        } else {
            queue_b->tail = 0;
        }
        queue_b->head = next;
        thread->state = 1;
        if (thread->suspend <= 0) {
            thread->queue_b = &RunQueue_802DD8F8.runQueue[thread->priority];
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
