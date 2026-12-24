#ifndef _R4300_H_
#define _R4300_H_

/* Clean-room MIPS VR4300 address space and CP0/FPU register constants. */

#include <PR/ultratypes.h>

#define KUBASE      0x00000000
#define KUSIZE      0x80000000
#define K0BASE      0x80000000
#define K0SIZE      0x20000000
#define K1BASE      0xA0000000
#define K1SIZE      0x20000000
#define K2BASE      0xC0000000
#define K2SIZE      0x20000000

#define KSEG0       K0BASE
#define KSEG1       K1BASE

#define IS_KSEG0(x)     (((u32)(x) >= K0BASE) && ((u32)(x) < K1BASE))
#define IS_KSEG1(x)     (((u32)(x) >= K1BASE) && ((u32)(x) < K2BASE))
#define IS_KUSEG(x)     ((u32)(x) < K0BASE)

#define K0_TO_PHYS(x)   ((u32)(x) & 0x1FFFFFFF)
#define K1_TO_PHYS(x)   ((u32)(x) & 0x1FFFFFFF)
#define KDM_TO_PHYS(x)  ((u32)(x) & 0x1FFFFFFF)
#define PHYS_TO_K0(x)   ((u32)(x) | K0BASE)
#define PHYS_TO_K1(x)   ((u32)(x) | K1BASE)
#define PHYS_TO_KDM(x)  ((u32)(x) | K0BASE)

/* Exception vector addresses */
#define UT_VEC          (K0BASE + 0x000)
#define R_VEC           (K1BASE + 0x1FC00000)
#define XUT_VEC         (K0BASE + 0x080)
#define ECC_VEC         (K0BASE + 0x100)
#define E_VEC           (K0BASE + 0x180)

/* CP0 Status register bits */
#define SR_IE           0x00000001
#define SR_EXL          0x00000002
#define SR_ERL          0x00000004
#define SR_KSU_MASK     0x00000018
#define SR_IMASK        0x0000FF00
#define SR_IMASK8       0x00000000
#define SR_IBIT1        0x00000100
#define SR_IBIT2        0x00000200
#define SR_IBIT3        0x00000400
#define SR_IBIT4        0x00000800
#define SR_IBIT5        0x00001000
#define SR_IBIT6        0x00002000
#define SR_IBIT7        0x00004000
#define SR_IBIT8        0x00008000
#define SR_FR           0x04000000
#define SR_CU0          0x10000000
#define SR_CU1          0x20000000

/* CP0 Cause register bits */
#define CAUSE_SW1       0x00000100
#define CAUSE_SW2       0x00000200
#define CAUSE_IP3       0x00000400
#define CAUSE_IP4       0x00000800
#define CAUSE_IP5       0x00001000
#define CAUSE_IP6       0x00002000
#define CAUSE_IP7       0x00004000
#define CAUSE_IP8       0x00008000
#define CAUSE_EXCMASK   0x0000007C

/* FPU control/status register bits */
#define FPCSR_FS        0x01000000
#define FPCSR_C         0x00800000
#define FPCSR_CE        0x00020000
#define FPCSR_CV        0x00010000
#define FPCSR_CZ        0x00008000
#define FPCSR_CO        0x00004000
#define FPCSR_CU        0x00002000
#define FPCSR_CI        0x00001000
#define FPCSR_EV        0x00000800
#define FPCSR_EZ        0x00000400
#define FPCSR_EO        0x00000200
#define FPCSR_EU        0x00000100
#define FPCSR_EI        0x00000080
#define FPCSR_RM_RN     0x00000000

#define NTLBENTRIES     31

#endif /* _R4300_H_ */
