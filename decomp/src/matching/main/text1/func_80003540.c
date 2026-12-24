typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern f32 func_80002ef0();
extern s32 osContStartQuery();
extern void osContGetQuery();
extern s32 osContStartReadData();
extern s32 osContGetReadData();
extern s32 func_80024d00();
extern s32 osCreateMesgQueue();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern void osSetEventMesg();
extern void osYieldThread();
extern s32 D_80101b20;
extern s32 D_80101b38;
extern s32 D_80101b40;
extern s32 D_80101b58;
extern volatile u8 event_service_thread_running_flag;
extern s32 pad_press_record_author_msgq;
extern s32 pad_motor_ramp_tick_all_channels_msgq;
extern s32 pad_type_entries;
extern s32 D_80102388;
void func_80003540(void) {
    osCreateMesgQueue(&pad_motor_ramp_tick_all_channels_msgq, &D_80101b38, 1);
    osSetEventMesg(5, &pad_motor_ramp_tick_all_channels_msgq, 0);
    func_80024d00(&pad_motor_ramp_tick_all_channels_msgq, &D_80102388, &pad_type_entries);
    osCreateMesgQueue(&D_80101b40, &D_80101b58, 1);
    while (1) {
        osRecvMesg(&D_80101b40, 0, 1);
        osYieldThread();
        osRecvMesg(&pad_press_record_author_msgq, 0, 1);
        event_service_thread_running_flag = 1;
        osContStartQuery(&pad_motor_ramp_tick_all_channels_msgq);
        osRecvMesg(&pad_motor_ramp_tick_all_channels_msgq, 0, 1);
        osYieldThread();
        osContGetQuery(&pad_type_entries);
        osContStartReadData(&pad_motor_ramp_tick_all_channels_msgq);
        osRecvMesg(&pad_motor_ramp_tick_all_channels_msgq, 0, 1);
        osYieldThread();
        osContGetReadData(&D_80101b20);
        func_80002ef0();
        event_service_thread_running_flag = 0;
        osSendMesg(&pad_press_record_author_msgq, 0, 0);
    }
}
