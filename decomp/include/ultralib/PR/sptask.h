#ifndef _SPTASK_H_
#define _SPTASK_H_

/* Clean-room N64 RSP task descriptor ABI (64 bytes). */

#include <PR/ultratypes.h>

#define M_GFXTASK          1
#define M_AUDTASK          2
#define M_VIDTASK          3
#define M_NJPEGTASK        4

#define OS_TASK_YIELDED    0x0001
#define OS_TASK_DP_WAIT    0x0002
#define OS_TASK_LOADABLE   0x0004
#define OS_TASK_SP_ONLY    0x0008
#define OS_TASK_USR0       0x0010
#define OS_TASK_USR1       0x0020
#define OS_TASK_USR2       0x0040
#define OS_TASK_USR3       0x0080

#define OS_YIELD_DATA_SIZE  0xC00
#define OS_YIELD_AUDIO_SIZE 0x400

typedef struct {
    u32  type;
    u32  flags;
    u64 *ucode_boot;
    u32  ucode_boot_size;
    u64 *ucode;
    u32  ucode_size;
    u64 *ucode_data;
    u32  ucode_data_size;
    u64 *dram_stack;
    u32  dram_stack_size;
    u64 *output_buff;
    u64 *output_buff_size;
    u64 *data_ptr;
    u32  data_size;
    u64 *yield_data_ptr;
    u32  yield_data_size;
} OSTask_t;

typedef union {
    OSTask_t t;
    long long int force_structure_alignment;
} OSTask;

typedef u32 OSYieldResult;

extern void osSpTaskLoad(OSTask *tp);
extern void osSpTaskStartGo(OSTask *tp);
extern void osSpTaskYield(void);
extern OSYieldResult osSpTaskYielded(OSTask *tp);
extern void osSpTaskStart(OSTask *tp);

#endif /* _SPTASK_H_ */
