typedef unsigned char u8;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5;
} PadStatus;

typedef struct {
    u8 pad0[0x68];
    u8 f68;
    u8 f69;
    u8 pad6a;
    u8 f6b;
    u8 pad6c[0x1C];
} PadRec;

extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osStartThread(void *);
extern void func_80012aac(void *);
extern void func_80003540(void *);
extern void func_80003980(void);

extern PadStatus D_80101b20[4];
extern PadRec pad_record_entries[4];
extern s32 event_gate_thread;
extern u8 event_service_thread_running_flag;

void pad_records_zero_and_event_service_spawn(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        D_80101b20[i].f4 = 8;
        pad_record_entries[i].f69 = 0;
        pad_record_entries[i].f68 = 0;
        pad_record_entries[i].f6b = 0;
    }
    event_service_thread_running_flag = 0;
    osCreateThread(&event_gate_thread, 0, func_80003540, NULL, pad_record_entries, 0x76);
    osStartThread(&event_gate_thread);
    func_80012aac(func_80003980);
}
