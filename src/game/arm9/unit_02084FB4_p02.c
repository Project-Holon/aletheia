/*
 * file:     unit_02084FB4_p02.c
 * unit:     yes
 * function: func_02085078, func_020850CC, func_020850FC, func_02085158
 * address:  0x02085078
 * region:   arm9
 * compiler: dsi/1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Merged by tools/restructure.py from the src/matched files of these functions.
 *
 * symbols:
 *   g_02150FD0  0x02150FD0  data
 */
typedef unsigned long long u64;

typedef unsigned long u32;

typedef long s32;

typedef unsigned short u16;

typedef unsigned char u8;

typedef int BOOL;

typedef u32 OSIntrMode;

typedef enum OSThreadState {
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_TERMINATED = 2
} OSThreadState;

typedef struct CPContext {
    u8 opaque[0x1C];
} CPContext;

typedef struct OSContext {
    u32 cpsr;
    u32 r[13];
    u32 sp;
    u32 lr;
    u32 pc_plus4;
    u32 sp_svc;
    CPContext cp_context;
} OSContext;

typedef struct _OSThread OSThread;

typedef struct OSMutex OSMutex;

typedef struct OSiAlarm OSAlarm;

typedef struct _OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

typedef struct _OSThreadLink {
    OSThread *prev;
    OSThread *next;
} OSThreadLink;

typedef struct _OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;

typedef struct _OSMutexLink {
    OSMutex *next;
    OSMutex *prev;
} OSMutexLink;

typedef void (*OSAlarmHandler)(void *arg);

struct OSiAlarm {
    OSAlarmHandler handler;
    void *arg;
    u32 tag;
    u64 fire;
    OSAlarm *prev;
    OSAlarm *next;
    u64 period;
    u64 start;
};

struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutexLink link;
};

struct _OSThread {
    OSContext context;
    OSThreadState state;
    OSThread *next;
    u32 id;
    u32 priority;
    void *profiler;
    OSThreadQueue *queue;
    OSThreadLink link;
    OSMutex *mutex;
    OSMutexQueue mutexQueue;
    u32 stackTop;
    u32 stackBottom;
    u32 stackWarningOffset;
    OSThreadQueue joinQueue;
    void *specific[3];
    OSAlarm *alarmForSleep;
    void (*destructor)(void *);
    void *userParameter;
    int systemErrno;
};

typedef struct OSThreadInfo {
    u16 isNeedRescheduling;
    u16 irqDepth;
    OSThread *current;
    OSThread *list;
    void *switchCallback;
} OSThreadInfo;

typedef void (*OSSwitchThreadCallback)(OSThread *from, OSThread *to);

/* os_thread.o .bss from 0x02150FD0, addressed section-relative from one pool
   word.  +0x14 is the destructor stack (OSi_ExitThread_ArgSpecified passes it
   to OS_InitContext as the new sp); +0x10 is the one 4-byte local left. */
typedef struct OsThreadBss {
    void *OSi_SystemCallbackInSwitchThread;
    u32 OSi_RescheduleCount;
    OSThread **OSi_CurrentThreadPtr;
    BOOL OSi_IsThreadInitialized;
    u32 OSi_SystemStackBuffer;
    u32 OSi_StackForDestructor;
    u32 OSi_ThreadIdCount;
    OSThreadInfo OSi_ThreadInfo;
    OSThread OSi_IdleThread;
    OSThread OSi_LauncherThread;
    u32 OSi_IdleThreadStack[50];
} OsThreadBss;

extern OSIntrMode OS_DisableInterrupts(void);
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode state);
OSThread *func_02085078(OSThreadQueue *queue, OSThread *thread);
OSMutex *func_020850CC(OSMutexQueue *queue);
void func_020850FC(OSThread *thread);
void func_02085158(OSThread *thread);
extern OsThreadBss g_02150FD0;


/*
 * sdk:      OSi_RemoveSpecifiedLinkFromQueue (os_thread.o)
 */
OSThread *func_02085078(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *t;
    OSThread *next;
    OSThread *head;
    OSThread *prev;

    head = queue->head;
    t = head;
    while (t) {
        next = t->link.next;
        if (t == thread) {
            prev = t->link.prev;
            if (head == t) {
                queue->head = next;
            } else {
                prev->link.next = next;
            }
            if (queue->tail == t) {
                queue->tail = prev;
            } else {
                next->link.prev = prev;
            }
            break;
        }
        t = next;
    }
    return t;
}


/*
 * sdk:      OSi_RemoveMutexLinkFromQueue (os_thread.o)
 */
OSMutex *func_020850CC(OSMutexQueue *queue)
{
    OSMutex *t = queue->head;

    if (t) {
        OSMutex *next = t->link.next;

        queue->head = next;
        if (next) {
            next->link.prev = 0;
        } else {
            queue->tail = 0;
        }
    }
    return t;
}


/*
 * sdk:      OSi_InsertThreadToList (os_thread.o)
 */
void func_020850FC(OSThread *thread)
{
    OSThread *t = g_02150FD0.OSi_ThreadInfo.list;
    OSThread *pre = 0;

    while (t && t->priority < thread->priority) {
        pre = t;
        t = t->next;
    }

    if (!pre) {
        thread->next = g_02150FD0.OSi_ThreadInfo.list;
        g_02150FD0.OSi_ThreadInfo.list = thread;
    } else {
        thread->next = pre->next;
        pre->next = thread;
    }
}


/*
 * sdk:      OSi_RemoveThreadFromList (os_thread.o)
 */
void func_02085158(OSThread *thread)
{
    OSThread *t = g_02150FD0.OSi_ThreadInfo.list;
    OSThread *pre = 0;

    while (t && t != thread) {
        pre = t;
        t = t->next;
    }

    if (!pre) {
        g_02150FD0.OSi_ThreadInfo.list = thread->next;
    } else {
        pre->next = thread->next;
    }
}
