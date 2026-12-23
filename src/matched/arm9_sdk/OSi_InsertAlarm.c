/*
 * function: OSi_InsertAlarm
 * address:  0x02087264
 * packet:   pkt_02087264
 * region:   arm9
 * compiler: 1.1p1
 * flags:    -O4,p
 * lang:     c99
 * isa:      arm
 * status:   EXACT
 *
 * Puts an alarm into the alarm queue, which is kept sorted by fire time.
 * A periodic alarm gets its fire time from its start tick: the first
 * multiple of the period after the current tick. The alarm goes before
 * the first queued alarm that fires later, or at the tail. When it lands
 * at the head the hardware timer is set for it. The queue sits in .bss
 * after a u16 flag, reached from one pool word (OsAlarmBss).
 * The listing stores the tail twice when the queue was empty, so the C
 * keeps both stores. Written from the ROM listing. It matched as first
 * written.
 *
 * symbols:
 *   g_02151340    0x02151340  data
 *   OS_GetTick    0x020870D0  arm
 *   _ll_udiv      0x0209C00C  arm
 *   OSi_SetTimer  0x02087180  arm
 */

typedef unsigned long u32;
typedef unsigned short u16;
typedef long long s64;
typedef unsigned long long u64;
typedef u64 OSTick;
typedef u32 OSIntrMode;
typedef void (*OSAlarmHandler)(void *);

typedef struct OSiAlarm {
    OSAlarmHandler handler;
    void *arg;
    u32 tag;
    OSTick fire;
    struct OSiAlarm *prev;
    struct OSiAlarm *next;
    OSTick period;
    OSTick start;
} OSAlarm;

typedef struct OSAlarmQueue {
    OSAlarm *head;
    OSAlarm *tail;
} OSAlarmQueue;

typedef struct OsAlarmBss {
    u16 OSi_UseAlarm;
    OSAlarmQueue OSi_AlarmQueue;
} OsAlarmBss;

extern OsAlarmBss g_02151340;

extern OSTick OS_GetTick(void);
extern void OSi_SetTimer(OSAlarm *alarm);

void OSi_InsertAlarm(OSAlarm *alarm, OSTick fire)
{
    OSAlarm *p;
    OSAlarm *last;

    if (alarm->period) {
        OSTick now = OS_GetTick();

        fire = alarm->start;
        if (fire < now) {
            fire += ((now - fire) / alarm->period + 1) * alarm->period;
        }
    }

    alarm->fire = fire;

    for (p = g_02151340.OSi_AlarmQueue.head; p; p = p->next) {
        if ((s64)(fire - p->fire) < 0) {
            alarm->prev = p->prev;
            p->prev = alarm;
            alarm->next = p;
            if (alarm->prev) {
                alarm->prev->next = alarm;
            } else {
                g_02151340.OSi_AlarmQueue.head = alarm;
                OSi_SetTimer(alarm);
            }
            return;
        }
    }

    alarm->next = 0;
    last = g_02151340.OSi_AlarmQueue.tail;
    g_02151340.OSi_AlarmQueue.tail = alarm;
    alarm->prev = last;
    if (last) {
        last->next = alarm;
    } else {
        g_02151340.OSi_AlarmQueue.tail = alarm;
        g_02151340.OSi_AlarmQueue.head = alarm;
        OSi_SetTimer(alarm);
    }
}
