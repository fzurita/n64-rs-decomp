#ifndef _RDB_H_
#define _RDB_H_

/* Clean-room N64 host/target debug packet constants. */

#define RDB_BASE_REG            0xC0000000
#define RDB_WRITE_INTR_REG      (RDB_BASE_REG + 0x8)
#define RDB_READ_INTR_REG       (RDB_BASE_REG + 0xC)
#define RDB_BASE_VIRTUAL_ADDR   0x80000000

#define RDB_TYPE_GtoH_RAMROM    9
#define RDB_TYPE_HtoG_RAMROM    15

#endif /* _RDB_H_ */
