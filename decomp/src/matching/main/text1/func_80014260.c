#include "types.h"

typedef struct FrameRecTbl {
    u32 addrs[3];
    u16 counters[3];
    u8 states[3];
    u8 count;
    u8 limit;
    u8 def_val;
    u32 swap_time;
    u32 frame_dt;
    u32 unk20;
    u32 unk24;
    u32 unk28[3];
    u32 unk34[3];
} FrameRecTbl;

typedef struct ColdTblState {
    u8 pad00[0x64];
    volatile u8 rsp_task_active;
    volatile u8 f65;
    volatile u8 f66;
    volatile u8 rsp_task_state;
    volatile u8 rsp_task2_pending;
    u8 pad69[3];
    void (*cbs[4])(void);
} ColdTblState;

typedef struct EngineMsg8 {
    u8 kind;
    u8 pad[3];
    s32 payload;
} EngineMsg8;

extern void osCreateMesgQueue(void *, void *, s32);
extern void osViSetEvent(void *, void *, u32);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern u32 osViGetCurrentField(void);
extern u64 osGetTime(void);
extern void osViSwapBuffer(void *);
extern void osYieldThread(void);
extern void osSetEventMesg(s32, void *, void *);
extern void osSpTaskYield(void);
extern u32 osSpTaskYielded(void *);
extern u32 prof_get_time(void);
extern void func_800160c0(void);
extern void func_800165e0(void);
extern void func_8002b6e0(s32);
extern void func_8002b898(s32);

extern s32 D_80105f78;
extern s32 D_8010c0c0;
extern s32 D_8011a8f0;
extern s32 D_8011a908;
extern s32 D_8011a910;
extern u8 D_8010c0bc;
extern volatile u8 D_8011a92c;
extern u32 D_8011aad8;
extern u32 D_8011aadc;
extern u32 D_8011aae0;
extern volatile u8 D_8002e798;
extern FrameRecTbl D_8011aa98;
extern ColdTblState D_8010c430;

extern s32 ai_done_response_ring;
extern s32 D_8010c4c8;
extern u8 D_8011a870;
extern s32 D_8010c410;
extern s32 D_80105f74;
extern s32 D_8010c3f8;
extern s32 D_8011a860;
extern s32 D_8011a938;
extern s32 D_8011a93c;
extern s32 D_8011a940;
extern u8 D_8011a944;
extern u32 D_8011a878;
extern s32 D_8011a934;
extern u32 D_8011aae8;
extern u32 D_8011a930;
extern s32 D_8002e758;

void func_80014260(void) {
    s32 i;
    s32 j;
    s32 best;
    u64 t;

    osCreateMesgQueue(&D_80105f78, &D_8010c0c0, 1);
    osViSetEvent(&D_80105f78, 0, 1);
    osCreateMesgQueue(&D_8011a8f0, &D_8011a908, 1);

    for (;;) {
        osRecvMesg(&D_80105f78, 0, 1);
        if (D_8010c0bc != 0) {
            continue;
        }

        D_8011a92c = osViGetCurrentField();
        t = osGetTime();
        func_800160c0();
        osRecvMesg(&D_8011a910, 0, 1);
        D_8011aad8 = (u32)t;

        D_8011aa98.limit++;
        for (i = 0; i < D_8011aa98.count; i++) {
            if (D_8011aa98.states[i] == 4) {
                for (j = 0; j < D_8011aa98.count; j++) {
                    if (D_8011aa98.states[j] == 5) {
                        D_8011aa98.states[j] = 0;
                        D_8011aa98.frame_dt = (u32)osGetTime() - D_8011aa98.swap_time;
                        D_8011aa98.unk24 = D_8011aa98.unk28[i];
                        D_8011aa98.unk20 = D_8011aa98.unk34[i];
                        break;
                    }
                }
                D_8011aa98.states[i] = 5;
                D_8011aa98.limit = 0;
                D_8011aa98.swap_time = (u32)osGetTime();
            }
        }

        best = -1;
        for (i = 0; i < D_8011aa98.count; i++) {
            if (D_8011aa98.states[i] == 3) {
                D_8011aa98.counters[i]++;
                if (best == -1) {
                    best = i;
                } else if (D_8011aa98.counters[best] < D_8011aa98.counters[i]) {
                    best = i;
                }
            }
        }

        if (best != -1) {
            for (j = 0; j < D_8011aa98.count; j++) {
                if (D_8011aa98.states[j] == 5) {
                    if (D_8011aa98.limit < D_8011aa98.def_val - 1) {
                        goto skip_swap;
                    }
                    break;
                }
            }
            D_8011aa98.states[best] = 4;
            osViSwapBuffer((void *)D_8011aa98.addrs[best]);
        }
    skip_swap:
        func_800165e0();
        osSendMesg(&D_8011a910, 0, 0);
        if (D_8002e798 != 0) {
            osSendMesg(&D_8011a8f0, 0, 1);
        }
        osYieldThread();
        D_8011aae0 = (u32)osGetTime();
        for (i = 0; i < 4; i++) {
            if (D_8010c430.cbs[i] != 0) {
                D_8010c430.cbs[i]();
            }
        }
        D_8011aadc = (u32)osGetTime() - D_8011aae0;
    }
}

void func_80014568(void) {
    EngineMsg8 *msg;

    D_8011a870 = 0x81;
    osCreateMesgQueue(&ai_done_response_ring, &D_8010c4c8, 8);
    osSetEventMesg(4, &ai_done_response_ring, &D_8011a870);
    osCreateMesgQueue(&D_8010c410, &D_80105f74, 1);
    osCreateMesgQueue(&D_8010c3f8, &D_8011a860, 1);
    D_8011a93c = 0;
    D_8011a944 = 0;
    D_8011a940 = 0;
    D_8010c430.rsp_task2_pending = 0;
    D_8011a934 = -1;

    while (1) {
        osRecvMesg(&ai_done_response_ring, &msg, 1);
        switch (msg->kind) {
        case 1:
            if (D_8010c430.rsp_task_active == 0 && D_8010c430.rsp_task2_pending == 0) {
                D_8011a938 = msg->payload;
                D_8011a944 = 1;
                D_8010c430.rsp_task_active = 1;
                func_8002b6e0(D_8011a938);
                func_8002b898(D_8011a938);
                D_8011a930 = (u32)osGetTime();
            } else {
                D_8011a93c = msg->payload;
            }
            break;
        case 2:
            if (D_8010c430.rsp_task2_pending == 0) {
                D_8010c430.rsp_task2_pending = 1;
                if (D_8010c430.rsp_task_active != 0) {
                    osSpTaskYield();
                    D_8011a940 = msg->payload;
                } else {
                    D_8010c430.rsp_task_state = 2;
                    D_8010c430.rsp_task_active = 1;
                    D_8011a878 = prof_get_time();
                    func_8002b6e0(msg->payload);
                    func_8002b898(msg->payload);
                }
            }
            break;
        case 0x81:
            if (D_8011a940 != 0) {
                u32 res;
                do {
                    res = osSpTaskYielded(&D_8002e758);
                } while (res >= 2U);
                D_8011a878 = prof_get_time();
                func_8002b6e0(D_8011a940);
                func_8002b898(D_8011a940);
                D_8011a940 = 0;
                if (res == 0) {
                    D_8010c430.rsp_task_state = 0;
                } else {
                    D_8010c430.rsp_task_state = 1;
                }
            } else {
                if (D_8010c430.rsp_task_state == 1) {
                    D_8010c430.rsp_task2_pending = 0;
                    osSendMesg(&D_8010c3f8, 0, 1);
                    D_8011aae8 = prof_get_time() - D_8011a878;
                    func_8002b6e0(D_8011a938);
                    func_8002b898(D_8011a938);
                    D_8010c430.rsp_task_state = 0;
                    continue;
                }
                if (D_8010c430.rsp_task_state == 0) {
                    if (D_8011a944 != 0) {
                        D_8011a944 = 0;
                        osSendMesg(&D_8010c410, 0, 0);
                    }
                    if (D_8010c430.rsp_task2_pending != 0) {
                        D_8010c430.rsp_task2_pending = 0;
                        osSendMesg(&D_8010c3f8, 0, 0);
                        D_8011aae8 = prof_get_time() - D_8011a878;
                    }
                } else {
                    D_8011aae8 = prof_get_time() - D_8011a878;
                    D_8010c430.rsp_task2_pending = 0;
                    osSendMesg(&D_8010c3f8, 0, 0);
                    D_8010c430.rsp_task_state = 0;
                }
                if (D_8011a93c != 0) {
                    D_8011a938 = D_8011a93c;
                    D_8011a93c = 0;
                    func_8002b6e0(D_8011a938);
                    func_8002b898(D_8011a938);
                    D_8011a944 = 1;
                    D_8011a930 = (u32)osGetTime();
                } else {
                    D_8010c430.rsp_task_active = 0;
                }
            }
            break;
        }
    }
}
