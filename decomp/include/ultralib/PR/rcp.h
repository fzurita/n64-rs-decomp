#ifndef _RCP_H_
#define _RCP_H_

/* Clean-room N64 Reality Co-Processor (RCP) MMIO register addresses and bit masks. */

#include <PR/ultratypes.h>
#include <PR/R4300.h>

#define IO_READ(addr)       (*(vu32 *)PHYS_TO_K1(addr))
#define IO_WRITE(addr,data) (*(vu32 *)PHYS_TO_K1(addr) = (u32)(data))

/* RDRAM / RSP memory bases */
#define RDRAM_START         0x00000000
#define SP_DMEM_START       0x04000000
#define SP_IMEM_START       0x04001000
#define PIF_ROM_START       0x1FC00000
#define PIF_RAM_START       0x1FC007C0
#define PIF_RAM_END         0x1FC007FF

/* SP (RSP) registers */
#define SP_BASE_REG         0x04040000
#define SP_MEM_ADDR_REG     (SP_BASE_REG + 0x00)
#define SP_DRAM_ADDR_REG    (SP_BASE_REG + 0x04)
#define SP_RD_LEN_REG       (SP_BASE_REG + 0x08)
#define SP_WR_LEN_REG       (SP_BASE_REG + 0x0C)
#define SP_STATUS_REG       (SP_BASE_REG + 0x10)
#define SP_DMA_FULL_REG     (SP_BASE_REG + 0x14)
#define SP_DMA_BUSY_REG     (SP_BASE_REG + 0x18)
#define SP_SEMAPHORE_REG    (SP_BASE_REG + 0x1C)
#define SP_PC_REG           0x04080000

#define SP_STATUS_HALT          0x0001
#define SP_STATUS_BROKE         0x0002
#define SP_STATUS_DMA_BUSY      0x0004
#define SP_STATUS_DMA_FULL      0x0008
#define SP_STATUS_IO_FULL       0x0010
#define SP_STATUS_SSTEP         0x0020
#define SP_STATUS_INTR_BREAK    0x0040
#define SP_STATUS_YIELD         0x0080
#define SP_STATUS_YIELDED       0x0100
#define SP_STATUS_TASKDONE      0x0200
#define SP_STATUS_SIG0          0x0080
#define SP_STATUS_SIG1          0x0100
#define SP_STATUS_SIG2          0x0200

#define SP_CLR_HALT             0x00001
#define SP_SET_HALT             0x00002
#define SP_CLR_BROKE            0x00004
#define SP_CLR_INTR             0x00008
#define SP_SET_INTR             0x00010
#define SP_CLR_SSTEP            0x00020
#define SP_SET_SSTEP            0x00040
#define SP_CLR_INTR_BREAK       0x00080
#define SP_SET_INTR_BREAK       0x00100
#define SP_CLR_YIELD            0x00200
#define SP_SET_YIELD            0x00400
#define SP_CLR_YIELDED          0x00800
#define SP_SET_YIELDED          0x01000
#define SP_CLR_TASKDONE         0x02000
#define SP_SET_TASKDONE         0x04000
#define SP_CLR_SIG0             0x00200
#define SP_SET_SIG0             0x00400
#define SP_CLR_SIG1             0x00800
#define SP_SET_SIG1             0x01000
#define SP_CLR_SIG2             0x02000
#define SP_SET_SIG2             0x04000

/* DPC (RDP Command) registers */
#define DPC_BASE_REG        0x04100000
#define DPC_START_REG       (DPC_BASE_REG + 0x00)
#define DPC_END_REG         (DPC_BASE_REG + 0x04)
#define DPC_CURRENT_REG     (DPC_BASE_REG + 0x08)
#define DPC_STATUS_REG      (DPC_BASE_REG + 0x0C)
#define DPC_CLOCK_REG       (DPC_BASE_REG + 0x10)
#define DPC_BUFBUSY_REG     (DPC_BASE_REG + 0x14)
#define DPC_PIPEBUSY_REG    (DPC_BASE_REG + 0x18)
#define DPC_TMEM_REG        (DPC_BASE_REG + 0x1C)

#define DPC_CLR_XBUS_DMEM_DMA   0x0001
#define DPC_SET_XBUS_DMEM_DMA   0x0002
#define DPC_CLR_FREEZE          0x0004
#define DPC_SET_FREEZE          0x0008
#define DPC_CLR_FLUSH           0x0010
#define DPC_SET_FLUSH           0x0020
#define DPC_CLR_TMEM_CTR        0x0040
#define DPC_CLR_PIPE_CTR        0x0080
#define DPC_CLR_CMD_CTR         0x0100
#define DPC_CLR_CLOCK_CTR       0x0200

/* MI (MIPS Interface) registers */
#define MI_BASE_REG         0x04300000
#define MI_INIT_MODE_REG    (MI_BASE_REG + 0x00)
#define MI_VERSION_REG      (MI_BASE_REG + 0x04)
#define MI_INTR_REG         (MI_BASE_REG + 0x08)
#define MI_INTR_MASK_REG    (MI_BASE_REG + 0x0C)

#define MI_CLR_DP_INTR      0x0800
#define MI_INTR_SP          0x01
#define MI_INTR_SI          0x02
#define MI_INTR_AI          0x04
#define MI_INTR_VI          0x08
#define MI_INTR_PI          0x10
#define MI_INTR_DP          0x20

/* VI (Video Interface) registers */
#define VI_BASE_REG         0x04400000
#define VI_STATUS_REG       (VI_BASE_REG + 0x00)
#define VI_CONTROL_REG      VI_STATUS_REG
#define VI_ORIGIN_REG       (VI_BASE_REG + 0x04)
#define VI_DRAM_ADDR_REG    VI_ORIGIN_REG
#define VI_WIDTH_REG        (VI_BASE_REG + 0x08)
#define VI_H_WIDTH_REG      VI_WIDTH_REG
#define VI_INTR_REG         (VI_BASE_REG + 0x0C)
#define VI_V_INTR_REG       VI_INTR_REG
#define VI_CURRENT_REG      (VI_BASE_REG + 0x10)
#define VI_V_CURRENT_LINE_REG VI_CURRENT_REG
#define VI_BURST_REG        (VI_BASE_REG + 0x14)
#define VI_TIMING_REG       VI_BURST_REG
#define VI_V_SYNC_REG       (VI_BASE_REG + 0x18)
#define VI_H_SYNC_REG       (VI_BASE_REG + 0x1C)
#define VI_LEAP_REG         (VI_BASE_REG + 0x20)
#define VI_H_SYNC_LEAP_REG  VI_LEAP_REG
#define VI_H_START_REG      (VI_BASE_REG + 0x24)
#define VI_H_VIDEO_REG      VI_H_START_REG
#define VI_V_START_REG      (VI_BASE_REG + 0x28)
#define VI_V_VIDEO_REG      VI_V_START_REG
#define VI_V_BURST_REG      (VI_BASE_REG + 0x2C)
#define VI_X_SCALE_REG      (VI_BASE_REG + 0x30)
#define VI_Y_SCALE_REG      (VI_BASE_REG + 0x34)

#define VI_CTRL_TYPE_16         0x00002
#define VI_CTRL_TYPE_32         0x00003
#define VI_CTRL_GAMMA_DITHER_ON 0x00004
#define VI_CTRL_GAMMA_ON        0x00008
#define VI_CTRL_DIVOT_ON        0x00010
#define VI_CTRL_SERRATE_ON      0x00040
#define VI_CTRL_ANTIALIAS_MASK  0x00300
#define VI_CTRL_DITHER_FILTER_ON 0x10000
#define VI_NTSC_CLOCK           48681812
#define VI_PAL_CLOCK            49656530
#define VI_MPAL_CLOCK           48628316

/* AI (Audio Interface) registers */
#define AI_BASE_REG         0x04500000
#define AI_DRAM_ADDR_REG    (AI_BASE_REG + 0x00)
#define AI_LEN_REG          (AI_BASE_REG + 0x04)
#define AI_CONTROL_REG      (AI_BASE_REG + 0x08)
#define AI_STATUS_REG       (AI_BASE_REG + 0x0C)
#define AI_DACRATE_REG      (AI_BASE_REG + 0x10)
#define AI_BITRATE_REG      (AI_BASE_REG + 0x14)

#define AI_CONTROL_DMA_ON   0x01
#define AI_CONTROL_DMA_OFF  0x00
#define AI_STATUS_FIFO_FULL 0x80000000
#define AI_STATUS_DMA_BUSY  0x40000000
#define AI_MAX_DAC_RATE     16384
#define AI_MIN_DAC_RATE     132
#define AI_MAX_BIT_RATE     16
#define AI_MIN_BIT_RATE     2
#define AI_NTSC_MAX_FREQ    368000
#define AI_NTSC_MIN_FREQ    3000
#define AI_PAL_MAX_FREQ     376000
#define AI_PAL_MIN_FREQ     3050
#define AI_MPAL_MAX_FREQ    368000
#define AI_MPAL_MIN_FREQ    3000

/* PI (Peripheral Interface) registers */
#define PI_BASE_REG         0x04600000
#define PI_DRAM_ADDR_REG    (PI_BASE_REG + 0x00)
#define PI_CART_ADDR_REG    (PI_BASE_REG + 0x04)
#define PI_RD_LEN_REG       (PI_BASE_REG + 0x08)
#define PI_WR_LEN_REG       (PI_BASE_REG + 0x0C)
#define PI_STATUS_REG       (PI_BASE_REG + 0x10)
#define PI_BSD_DOM1_LAT_REG (PI_BASE_REG + 0x14)
#define PI_BSD_DOM1_PWD_REG (PI_BASE_REG + 0x18)
#define PI_BSD_DOM1_PGS_REG (PI_BASE_REG + 0x1C)
#define PI_BSD_DOM1_RLS_REG (PI_BASE_REG + 0x20)
#define PI_BSD_DOM2_LAT_REG (PI_BASE_REG + 0x24)
#define PI_BSD_DOM2_PWD_REG (PI_BASE_REG + 0x28)
#define PI_BSD_DOM2_PGS_REG (PI_BASE_REG + 0x2C)
#define PI_BSD_DOM2_RLS_REG (PI_BASE_REG + 0x30)

#define PI_STATUS_DMA_BUSY  0x01
#define PI_STATUS_IO_BUSY   0x02
#define PI_STATUS_ERROR     0x04
#define PI_STATUS_RESET     0x01
#define PI_CLR_INTR         0x02
#define PI_SET_RESET        0x01

#define PI_DOM1_ADDR1       0x06000000
#define PI_DOM1_ADDR2       0x10000000
#define PI_DOM2_ADDR1       0x05000000
#define PI_DOM2_ADDR2       0x08000000

/* SI (Serial Interface) registers */
#define SI_BASE_REG         0x04800000
#define SI_DRAM_ADDR_REG    (SI_BASE_REG + 0x00)
#define SI_PIF_ADDR_RD64B_REG (SI_BASE_REG + 0x04)
#define SI_PIF_ADDR_WR64B_REG (SI_BASE_REG + 0x10)
#define SI_STATUS_REG       (SI_BASE_REG + 0x18)

#define SI_STATUS_DMA_BUSY  0x0001
#define SI_STATUS_RD_BUSY   0x0002
#define SI_STATUS_DMA_ERROR 0x0008
#define SI_STATUS_INTERRUPT 0x1000

/* 64DD (Leo) MMIO register addresses (referenced by piint.h / initialize.c) */
#define LEO_BASE_REG        0x05000000
#define LEO_STATUS          (LEO_BASE_REG + 0x508)
#define LEO_STATUS_REG      LEO_STATUS
#define LEO_CUR_TK          (LEO_BASE_REG + 0x50C)
#define LEO_BM_STATUS       (LEO_BASE_REG + 0x510)
#define LEO_BM_CTL          (LEO_BASE_REG + 0x510)
#define LEO_BM_CTL_REG      LEO_BM_CTL
#define LEO_ERR_SECTOR      (LEO_BASE_REG + 0x514)
#define LEO_SEQ_STATUS      (LEO_BASE_REG + 0x518)
#define LEO_SEQ_CTL         (LEO_BASE_REG + 0x518)
#define LEO_CUR_SECTOR      (LEO_BASE_REG + 0x51C)
#define LEO_HARD_RESET      (LEO_BASE_REG + 0x528)
#define LEO_C1_S0           (LEO_BASE_REG + 0x530)
#define LEO_HOST_SECBYTE    (LEO_BASE_REG + 0x534)
#define LEO_C1_S2           (LEO_BASE_REG + 0x538)
#define LEO_SEC_BYTE        (LEO_BASE_REG + 0x53C)
#define LEO_C1_S4           (LEO_BASE_REG + 0x540)
#define LEO_C1_S6           (LEO_BASE_REG + 0x548)
#define LEO_CUR_ADDR        (LEO_BASE_REG + 0x54C)
#define LEO_ID_REG          (LEO_BASE_REG + 0x550)
#define LEO_TEST_REG        (LEO_BASE_REG + 0x554)
#define LEO_TEST_PIN_SEL    (LEO_BASE_REG + 0x558)
#define LEO_RAM_ADDR        (LEO_BASE_REG + 0x580)
#define LEO_DATA            (LEO_BASE_REG + 0x500)
#define LEO_MISC_REG        (LEO_BASE_REG + 0x504)
#define LEO_CMD             (LEO_BASE_REG + 0x508)
#define LEO_C2_BUFF         (LEO_BASE_REG + 0x000)
#define LEO_SECTOR_BUFF     (LEO_BASE_REG + 0x400)

#define LEO_STATUS_PRESENCE_MASK    0xFFFF
#define LEO_STATUS_DATA_REQUEST     0x40000000
#define LEO_STATUS_C2_TRANSFER      0x10000000
#define LEO_STATUS_BUFFER_MANAGER_ERROR     0x08000000
#define LEO_STATUS_BUFFER_MANAGER_INTERRUPT 0x04000000
#define LEO_STATUS_MECHANIC_INTERRUPT       0x02000000
#define LEO_STATUS_DISK_PRESENT     0x01000000
#define LEO_STATUS_BUSY_STATE       0x00800000
#define LEO_STATUS_RESET_STATE      0x00400000
#define LEO_STATUS_MOTOR_NOT_SPINNING 0x00100000
#define LEO_STATUS_HEAD_RETRACTED   0x00080000
#define LEO_STATUS_WRITE_PROTECT_ERROR 0x00040000
#define LEO_STATUS_MECHANIC_ERROR   0x00020000
#define LEO_STATUS_DISK_CHANGE      0x00010000
#define LEO_STATUS_MODE_MASK        0x00000007
#define LEO_STATUS_MODE_SLEEP       0x00000000
#define LEO_STATUS_MODE_STANDBY     0x00000001
#define LEO_STATUS_MODE_ACTIVE      0x00000002

#define LEO_CUR_TK_INDEX_LOCK       0x60000000
#define LEO_BM_STATUS_RUNNING       0x80000000
#define LEO_BM_STATUS_ERROR         0x04000000
#define LEO_BM_STATUS_MICRO         0x02000000
#define LEO_BM_STATUS_BLOCK         0x01000000
#define LEO_BM_STATUS_C1CORRECTION  0x00800000
#define LEO_BM_STATUS_C1DOUBLE      0x00400000
#define LEO_BM_STATUS_C1SINGLE      0x00200000
#define LEO_BM_STATUS_C1ERROR       0x00010000
#define LEO_BM_CTL_START            0x80000000
#define LEO_BM_CTL_MODE             0x40000000
#define LEO_BM_CTL_IMASK            0x20000000
#define LEO_BM_CTL_RESET            0x10000000
#define LEO_BM_CTL_DISABLE_OR       0x08000000
#define LEO_BM_CTL_DISABLE_C1       0x04000000
#define LEO_BM_CTL_BLOCK            0x02000000
#define LEO_BM_CTL_CLR_MECHANIC_INTR 0x01000000
#define LEO_BM_CTL_CONTROL_MASK     0xFF000000
#define LEO_BM_CTL_SECTOR_MASK      0x00FF0000
#define LEO_BM_CTL_SECTOR_SHIFT     16

#define LEO_CMD_TYPE_0  0
#define LEO_CMD_TYPE_1  1
#define LEO_CMD_TYPE_2  2
#define LEO_ERROR_GOOD  0
#define LEO_ERROR_4     4
#define LEO_ERROR_22    22
#define LEO_ERROR_23    23
#define LEO_ERROR_24    24
#define LEO_ERROR_29    29

#endif /* _RCP_H_ */
