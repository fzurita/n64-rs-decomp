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

extern void os_thread_suspend_park();
extern s32 os_thread_pop();
extern s32 __osDisableInt();
extern void __osRestoreInt();
extern s32 osStartThread();
extern s32 os_running_thread;
s32 osSendMesg(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;

    temp_s1 = __osDisableInt();
    if ((*(s32 *)((s8 *)(arg0) + (8))) >= (*(s32 *)((s8 *)(arg0) + (0x10)))) {
        do {
            if (arg2 != 1) {
                __osRestoreInt(temp_s1);
                return -1;
            }
            (*(s16 *)((s8 *)(os_running_thread) + (0x10))) = 8;
            os_thread_suspend_park((unsigned char *)(arg0) + 4);
        } while ((*(s32 *)((s8 *)(arg0) + (8))) >= (*(s32 *)((s8 *)(arg0) + (0x10))));
    }
    (*(s32 *)(((((s32) ((*(s32 *)((s8 *)(arg0) + (0xC))) + (*(s32 *)((s8 *)(arg0) + (8)))) % (s32) (*(s32 *)((s8 *)(arg0) + (0x10)))) * 4) + (*(s32 *)((s8 *)(arg0) + (0x14)))))) = arg1;
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) ((*(s32 *)((s8 *)(arg0) + (8))) + 1);
    if (*(*(s32 **)(arg0)) != 0) {
        osStartThread(os_thread_pop(arg0));
    }
    __osRestoreInt(temp_s1);
    return 0;
}
