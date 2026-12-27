/* Merged Pure-C TU: main/io/pak_workbuf (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum PakPfsErr {
    PAK_PFS_OK               = 0,
    PAK_PFS_ERR_NOPACK       = 1,
    PAK_PFS_ERR_NEW_PACK     = 2,
    PAK_PFS_ERR_INCONSISTENT = 3,
    PAK_PFS_ERR_CONTRFAIL    = 4,
    PAK_PFS_ERR_INVALID      = 5,
    PAK_PFS_ERR_BAD_DATA     = 6,
    PAK_PFS_DATA_FULL        = 7,
    PAK_PFS_DIR_FULL         = 8,
    PAK_PFS_ERR_EXIST        = 9,
    PAK_PFS_ERR_ID_FATAL     = 10,
    PAK_PFS_ERR_DEVICE       = 11
} PakPfsErr;

typedef enum PakEventAction {
    PAK_ACTION_ABORT  = 0,
    PAK_ACTION_RETRY  = 1,
    PAK_ACTION_REPAIR = 2
} PakEventAction;

typedef enum PakSaveErr {
    PAK_SAVE_ERR_NO_PAK     = 1,
    PAK_SAVE_ERR_FULL       = 2,
    PAK_SAVE_ERR_NOT_FOUND  = 3,
    PAK_SAVE_ERR_READ_FAIL  = 4,
    PAK_SAVE_ERR_WRITE_FAIL = 5,
    PAK_SAVE_ERR_EXISTS     = 6,
    PAK_SAVE_ERR_CHANGED    = 7,
    PAK_SAVE_ERR_DAMAGED    = 8,
    PAK_SAVE_ERR_IO         = 9
} PakSaveErr;

typedef enum PakSaveDev {
    PAK_DEV_EEPROM = 1,
    PAK_DEV_MEMPAK = 2
} PakSaveDev;

typedef struct {
    u16 type;
    u8 status;
    u8 errno;
} OSContStatus;
typedef struct {
    u8 data[0x68];
} OSPfs;
typedef struct {
    u32 gameCode;
    u32 eepromSize;
    u32 dataSize;
    u16 companyCode;
    u16 numSlots;
    u8 gameName[16];
} SaveCfg;
typedef struct {
    u32 dataCrc;
    u32 hdrCrc;
    u8 hdr[0x10];
    u8 data[1];
} SaveBuf;
typedef struct {
    u32 crc0;
    u32 magic0;
    u32 tag0;
    u32 pat0;
    u32 crc1;
    u32 tag1;
    u32 verSlots;
    u32 pat1;
} EepromHdr;

extern F5_PTR_CELL(void) pak_resp_queue_h_w;
extern F5_PTR_CELL(u8) g_pak_pad_bitmask_ptr;
extern F5_PTR_CELL(OSContStatus) g_pak_pad_status_ptr;
extern OSPfs pak_pfs_entries[];
extern u8 g_pak_eeprom_present;
extern u8 g_pak_eeprom_verify_pending;
extern EepromHdr pak_workbuf_eeprom_format_flag;
extern s32 g_pak_dispatch_mode;
extern u32 g_pak_eeprom_entry_stride;
extern u8 g_pak_workbuf_initialized;
extern u8 pad_motor_ramp_tick_all_channels_msgq[];
extern u8 g_pad_connected_bitmask;
extern OSContStatus pad_type_entries[];
extern SaveCfg pak_eeprom_cfg_block;
typedef s32 (*PakEventCb)(s32);
extern F5_FPTR_CELL(PakEventCb) engine_event_cb_pp;
extern F5_PTR_CELL(SaveBuf) g_pak_io_workbuf_ptr;

extern s32 osContStartQuery(void *);
extern void osContGetQuery(OSContStatus *);
extern s32 osPfsInitPak(void *, OSPfs *, s32);
extern s32 osPfsRepairId(OSPfs *);
extern s32 osRecvMesg(void *, void *, s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern u32 adler32(u32, void *, u32);
extern s32 osPfsReadWriteFile(OSPfs *, s32, u8, s32, s32, void *);
extern s32 osPfsAllocateFile(OSPfs *, u16, u32, u8 *, u8 *, s32, s32 *);
extern s32 osPfsDeleteFile(OSPfs *, u16, u32, u8 *, u8 *);
extern void *memcpy(void *, void *, s32);
extern s32 osPfsFindFile(OSPfs *, u16, u32, u8 *, u8 *, s32 *);
extern void *heap_alloc(s32, s32);
extern void event_gate_idle_stop_thread(void);
extern void event_gate_reset_start_thread(void);
extern s32 osEepromProbe(void *);
extern s32 osEepromLongRead(void *, u8, void *, s32);
extern s32 osEepromLongWrite(void *, u8, void *, s32);
extern s32 bcmp(void *, void *, s32);
extern void heap_free(void *);

s32 pak_mempak_probe_init(s32 chan) {
    s32 err;
    s32 res;
retry:
    err = 0;
    if ((*F5_PTR_GET(g_pak_pad_bitmask_ptr, u8) >> chan) & 1) {
        if ((F5_PTR_GET(g_pak_pad_status_ptr, OSContStatus)[chan].type & 5) == 5) {
            switch (osPfsInitPak(F5_PTR_GET(pak_resp_queue_h_w, void), &pak_pfs_entries[chan], chan)) {
                case PAK_PFS_ERR_NOPACK:
                    osContStartQuery(F5_PTR_GET(pak_resp_queue_h_w, void));
                    osRecvMesg(F5_PTR_GET(pak_resp_queue_h_w, void), NULL, 1);
                    osContGetQuery(F5_PTR_GET(g_pak_pad_status_ptr, OSContStatus));
                    if (F5_PTR_GET(g_pak_pad_status_ptr, OSContStatus)[chan].errno == 8) {
                        goto no_cont;
                    }
                    err = 1;
                    break;
                case PAK_PFS_ERR_NEW_PACK:
                    err = 7;
                    break;
                case PAK_PFS_ERR_CONTRFAIL:
                    err = 9;
                    break;
                case PAK_PFS_ERR_ID_FATAL: {
                    res = 0;
                    if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                        res = F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(8);
                    }
                    switch (res) {
                        case PAK_ACTION_RETRY:
                            goto retry;
                        case PAK_ACTION_REPAIR:
                            osPfsRepairId(&pak_pfs_entries[chan]);
                            goto retry;
                        case PAK_ACTION_ABORT:
                            return 0;
                    }
                    break;
                }
                case PAK_PFS_OK:
                    return 0;
                case PAK_PFS_ERR_DEVICE:
                    if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                        F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(13);
                    }
                    return 13;
            }
            {
                res = 0;
                if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                    res = F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(err);
                }
                switch (res) {
                    case PAK_ACTION_ABORT:
                        return err;
                    case PAK_ACTION_RETRY:
                    case PAK_ACTION_REPAIR:
                        goto retry;
                }
            }
        } else {
            if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(12);
            }
            return 12;
        }
    } else {
no_cont:
        if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
            F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(11);
        }
        return 11;
    }
    return err;
}

s32 pak_mempak_write(s32 chan, s32 slot, void *hdr, void *data, s32 size) {
    u8 extName[4];
    s32 fileNo;
    s32 initErr;
    s32 allocSize;
    s32 err;
    s32 res;

retry_init:
    initErr = pak_mempak_probe_init(chan);
    if (initErr != 0) {
        goto ret_init;
    }
    mem_fill_byte_fast(extName, 0, 4);
    if (slot != 0) {
        extName[0] = slot + 0x11;
    } else {
        extName[0] = 0;
    }
    allocSize = (size + 0x117) & ~0xFF;
retry_alloc:
    switch (osPfsAllocateFile(&pak_pfs_entries[chan], pak_eeprom_cfg_block.companyCode, pak_eeprom_cfg_block.gameCode, pak_eeprom_cfg_block.gameName, extName, allocSize, &fileNo)) {
        case PAK_PFS_OK:
            err = 0;
            break;
        case PAK_PFS_ERR_NOPACK:
            osContStartQuery(F5_PTR_GET(pak_resp_queue_h_w, void));
            osRecvMesg(F5_PTR_GET(pak_resp_queue_h_w, void), NULL, 1);
            osContGetQuery(F5_PTR_GET(g_pak_pad_status_ptr, OSContStatus));
            if (F5_PTR_GET(g_pak_pad_status_ptr, OSContStatus)[chan].errno == 8) {
                if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                    F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(11);
                }
                return 11;
            }
            err = 1;
            break;
        case PAK_PFS_ERR_NEW_PACK:
            err = 7;
            break;
        case PAK_PFS_ERR_INCONSISTENT:
        case PAK_PFS_ERR_CONTRFAIL:
        case PAK_PFS_ERR_INVALID:
            err = 9;
            break;
        case PAK_PFS_DATA_FULL:
        case PAK_PFS_DIR_FULL:
            err = 2;
            break;
        case PAK_PFS_ERR_EXIST:
            err = 6;
            break;
    }
    if (err != 0) {
        res = 0;
        if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
            res = F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(err);
        }
        switch (err) {
            case PAK_SAVE_ERR_NO_PAK:
            case PAK_SAVE_ERR_IO:
                if (res != 0) {
                    goto retry_alloc;
                }
                goto ret_err;
            case PAK_SAVE_ERR_EXISTS:
                if (res != 0) {
                    if (osPfsDeleteFile(&pak_pfs_entries[chan], pak_eeprom_cfg_block.companyCode, pak_eeprom_cfg_block.gameCode, pak_eeprom_cfg_block.gameName, extName) != 0) {
                        err = 5;
                        if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                            F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(err);
                        }
                        goto ret_err;
                    }
                    goto retry_alloc;
                }
                goto ret_err;
            case PAK_SAVE_ERR_FULL:
                goto ret_err;
            case PAK_SAVE_ERR_CHANGED:
                goto check_retry_init;
            default:
                goto ret_err;
        }
    } else {
        SaveBuf *buf = F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf);
        mem_fill_byte_fast(buf, 0, allocSize);
        memcpy(buf->data, data, size);
        memcpy(buf->hdr, hdr, 0x10);
        buf->hdrCrc = adler32(adler32(0, NULL, 0), buf->hdr, 0x10);
        buf->dataCrc = adler32(adler32(0, NULL, 0), buf->data, pak_eeprom_cfg_block.dataSize);
        if (osPfsReadWriteFile(&pak_pfs_entries[chan], fileNo, 1, 0, allocSize, F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf)) != 0) {
            err = 5;
            if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                res = F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(err);
            } else {
                res = 0;
            }
        check_retry_init:
            if (res != 0) {
                goto retry_init;
            }
        ret_err:
            return err;
        }
        goto ret_init;
    }
ret_init:
    return initErr;
}

s32 pak_mempak_read(s32 chan, s32 slot, void *dst, s32 size) {
    u8 extName[4];
    s32 fileNo;
    s32 readSize;
    s32 initErr;
    s32 findErr;
    s32 res;

retry:
    initErr = pak_mempak_probe_init(chan);
    if (initErr != 0) {
        goto ret_init;
    }
    mem_fill_byte_fast(extName, 0, 4);
    if (slot != 0) {
        extName[0] = slot + 0x11;
    } else {
        extName[0] = 0;
    }
    readSize = (size + 0x117) & ~0xFF;
    switch (osPfsFindFile(&pak_pfs_entries[chan], pak_eeprom_cfg_block.companyCode, pak_eeprom_cfg_block.gameCode, pak_eeprom_cfg_block.gameName, extName, &fileNo)) {
        case PAK_PFS_OK:
            findErr = 0;
            break;
        case PAK_PFS_ERR_NOPACK:
            findErr = 1;
            osContStartQuery(F5_PTR_GET(pak_resp_queue_h_w, void));
            osRecvMesg(F5_PTR_GET(pak_resp_queue_h_w, void), NULL, 1);
            osContGetQuery(F5_PTR_GET(g_pak_pad_status_ptr, OSContStatus));
            if (F5_PTR_GET(g_pak_pad_status_ptr, OSContStatus)[chan].errno == 8) {
                findErr = 11;
            }
            break;
        case PAK_PFS_ERR_NEW_PACK:
            findErr = 7;
            break;
        case PAK_PFS_ERR_INCONSISTENT:
        case PAK_PFS_ERR_CONTRFAIL:
            findErr = 9;
            break;
        case PAK_PFS_ERR_INVALID:
            findErr = 3;
            break;
    }
    if (findErr != 0) {
        return findErr;
    }
    if (osPfsReadWriteFile(&pak_pfs_entries[chan], fileNo, 0, 0, readSize, F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf)) != 0) {
        findErr = 4;
        if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
            res = F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(4);
        } else {
            res = 0;
        }
        if (res != 0) {
            goto retry;
        }
        return findErr;
    }
    {
        SaveBuf *buf = F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf);
        if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
            if (buf->dataCrc == adler32(adler32(0, NULL, 0), buf->data, pak_eeprom_cfg_block.dataSize)) {
                memcpy(dst, buf->data, size);
                goto ret_init;
            }
        }
        return 4;
    }
ret_init:
    return initErr;
}

void pak_mempak_read_headers(s32 chan, u8 *dst) {
    u8 extName[4];
    s32 fileNo;
    s32 i;
    SaveBuf *buf;

    for (i = 0; i < pak_eeprom_cfg_block.numSlots; i++) {
        if (pak_mempak_probe_init(chan) == 0) {
            mem_fill_byte_fast(extName, 0, 4);
            if (i != 0) {
                extName[0] = i + 0x11;
            } else {
                extName[0] = 0;
            }
            if (osPfsFindFile(&pak_pfs_entries[chan], pak_eeprom_cfg_block.companyCode, pak_eeprom_cfg_block.gameCode, pak_eeprom_cfg_block.gameName, extName, &fileNo) == 0 &&
                osPfsReadWriteFile(&pak_pfs_entries[chan], fileNo, 0, 0, 0x20, F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf)) == 0) {
                buf = F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf);
                if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                    memcpy(dst + i * 0x10, buf->hdr, 0x10);
                } else {
                    mem_fill_byte_fast(dst + i * 0x10, 0, 0x10);
                }
            } else {
                mem_fill_byte_fast(dst + i * 0x10, 0, 0x10);
            }
        }
    }
}

s32 pak_workbuf_eeprom_format_verify(SaveCfg *cfg, s32 (*cb)(s32)) {
    EepromHdr hdr;
    s32 err;
    s32 res;

    F5_FPTR_SET(engine_event_cb_pp, PakEventCb, cb);
    memcpy(&pak_eeprom_cfg_block, cfg, 0x20);
    g_pak_workbuf_initialized = 1;
    F5_PTR_SET(pak_resp_queue_h_w, void, pad_motor_ramp_tick_all_channels_msgq);
    F5_PTR_SET(g_pak_pad_bitmask_ptr, u8, &g_pad_connected_bitmask);
    F5_PTR_SET(g_pak_pad_status_ptr, OSContStatus, pad_type_entries);
    g_pak_eeprom_entry_stride = pak_eeprom_cfg_block.dataSize + 0x18;
    F5_PTR_SET(g_pak_io_workbuf_ptr, SaveBuf, heap_alloc(pak_eeprom_cfg_block.dataSize + 0x118, 0x81));
    g_pak_dispatch_mode = (pak_eeprom_cfg_block.eepromSize != 0) ? 1 : 2;
    event_gate_idle_stop_thread();
    g_pak_eeprom_present = (osEepromProbe(F5_PTR_GET(pak_resp_queue_h_w, void)) != 0);
    event_gate_reset_start_thread();
    if (pak_eeprom_cfg_block.eepromSize != 0) {
        if (g_pak_eeprom_present == 0) {
            if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(8);
            }
            return 0;
        }
        if (g_pak_eeprom_present == 1) {
            hdr.magic0 = 0xF5F5F5F5;
            hdr.tag1 = 0x47414D45;
            hdr.tag0 = 0x47535953;
            hdr.pat0 = 0xAAAAAAAA;
            hdr.pat1 = 0x55555555;
#ifdef PC_PORT
            /* On N64 BE, ((u16 *)&pak_eeprom_cfg_block)[5] reads the low halfword (+0x0A)
             * of u32 dataSize; on LE PC_PORT extract the low 16 bits directly. */
            hdr.verSlots = ((pak_eeprom_cfg_block.dataSize & 0xFFFFU) << 16) | pak_eeprom_cfg_block.numSlots;
#else
            hdr.verSlots = (((u16 *)&pak_eeprom_cfg_block)[5] << 16) | pak_eeprom_cfg_block.numSlots;
#endif
            hdr.crc0 = adler32(adler32(0, NULL, 0), &hdr.magic0, 0xC);
            hdr.crc1 = adler32(adler32(0, NULL, 0), &hdr.tag1, 0xC);
        retry_read:
            event_gate_idle_stop_thread();
            err = osEepromLongRead(F5_PTR_GET(pak_resp_queue_h_w, void), 0, &pak_workbuf_eeprom_format_flag, 0x20);
            event_gate_reset_start_thread();
            if (err != 0) {
                res = 0;
                if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                    res = F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(9);
                }
                if (res == 1) {
                    goto retry_read;
                }
                g_pak_eeprom_present = 0;
                g_pak_dispatch_mode = 2;
                return 0;
            }
            if (bcmp(&hdr, &pak_workbuf_eeprom_format_flag, 0x20) != 0) {
                res = 0;
                if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                    res = F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(8);
                }
                if (res == 1) {
                    goto retry_read;
                }
                if (res == 2) {
                    u8 *buf;
                    s32 i;
                    s32 (*fn)(s32);
                    if (pak_eeprom_cfg_block.eepromSize < pak_eeprom_cfg_block.numSlots * g_pak_eeprom_entry_stride + 0x20) {
                        { u32 ee = pak_eeprom_cfg_block.eepromSize; if ((ee << 1) & 1U) { if (ee & 2U) err = 1; else err = 2; } }
                        if (F5_FPTR_GET(engine_event_cb_pp, PakEventCb) != NULL) {
                            F5_FPTR_GET(engine_event_cb_pp, PakEventCb)(2);
                        }
                        return 0;
                    }
                    do { buf = heap_alloc(pak_eeprom_cfg_block.eepromSize, 8); } while (0);
                    mem_fill_byte_fast(buf, 0, pak_eeprom_cfg_block.eepromSize);
                    for (i = 0; i < pak_eeprom_cfg_block.numSlots; i++) {
                        SaveBuf *sb = (SaveBuf *)(buf + (i * (pak_eeprom_cfg_block.dataSize + 0x18) + 0x20));
                        sb->hdrCrc = adler32(adler32(0, NULL, 0), sb->hdr, 0x10);
                        sb->dataCrc = adler32(adler32(0, NULL, 0), sb->data, pak_eeprom_cfg_block.dataSize);
                    }
                retry_write:
                    event_gate_idle_stop_thread();
                    if (osEepromLongWrite(F5_PTR_GET(pak_resp_queue_h_w, void), 0, buf, pak_eeprom_cfg_block.eepromSize) != 0) {
                        event_gate_reset_start_thread();
                        fn = F5_FPTR_GET(engine_event_cb_pp, PakEventCb);
                        if (fn != NULL) {
                            goto call_cb9;
                        }
                        res = 0;
                        goto check_cb9;
                    }
                    {
                        s32 err2 = osEepromLongWrite(F5_PTR_GET(pak_resp_queue_h_w, void), 0, &hdr, 0x20);
                        event_gate_reset_start_thread();
                        if (err2 != 0) {
                            res = 0;
                            fn = F5_FPTR_GET(engine_event_cb_pp, PakEventCb);
                            if (fn != NULL) {
                            call_cb9:
                                res = fn(9);
                            }
                        check_cb9:
                            if (res == 1) {
                                goto retry_write;
                            }
                            g_pak_eeprom_present = 0;
                            g_pak_dispatch_mode = 2;
                            heap_free(buf);
                            return 0;
                        }
                    }
                    heap_free(buf);
                    goto retry_read;
                }
                return 0;
            }
        }
    }
    g_pak_eeprom_verify_pending = 0;
    return 1;
}

s32 pak_workbuf_free(void) {
    heap_free(F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf));
    return 1;
}

void set_engine_event_callback(s32 (*cb)(s32)) {
    F5_FPTR_SET(engine_event_cb_pp, PakEventCb, cb);
}

s32 pak_workbuf_write_gated_dispatch(s32 dev, u32 chan, s32 slot, void *hdr, void *data, s32 size) {
    s32 ret;
    if (dev == 0) {
        dev = g_pak_dispatch_mode;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case PAK_DEV_EEPROM: {
            SaveBuf *buf = F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf);
            mem_fill_byte_fast(buf, 0, g_pak_eeprom_entry_stride);
            memcpy(buf->data, data, size);
            memcpy(buf->hdr, hdr, 0x10);
            buf->hdrCrc = adler32(adler32(0, NULL, 0), buf->hdr, 0x10);
            buf->dataCrc = adler32(adler32(0, NULL, 0), buf->data, pak_eeprom_cfg_block.dataSize);
            osEepromLongWrite(F5_PTR_GET(pak_resp_queue_h_w, void), (u8)((slot * g_pak_eeprom_entry_stride + 0x20) >> 3), F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf), g_pak_eeprom_entry_stride);
            ret = 0;
            break;
        }
        case PAK_DEV_MEMPAK:
            if (chan >= 4) {
                return 10;
            }
            ret = pak_mempak_write(chan, slot, hdr, data, size);
            break;
    }
    event_gate_reset_start_thread();
    return ret;
}

s32 pak_workbuf_read_gated_dispatch(s32 dev, u32 chan, s32 slot, void *dst, s32 size) {
    s32 ret;
    if (dev == 0) {
        dev = g_pak_dispatch_mode;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case PAK_DEV_EEPROM: {
            SaveBuf *buf;
            osEepromLongRead(F5_PTR_GET(pak_resp_queue_h_w, void), (u8)((slot * g_pak_eeprom_entry_stride + 0x20) >> 3), F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf), g_pak_eeprom_entry_stride);
            buf = F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf);
            if (buf->hdrCrc == adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                if (buf->dataCrc != adler32(adler32(0, NULL, 0), buf->data, pak_eeprom_cfg_block.dataSize)) {
                    ret = 4;
                } else {
                    memcpy(dst, buf->data, size);
                    ret = 0;
                }
            } else {
                ret = 4;
            }
            break;
        }
        case PAK_DEV_MEMPAK:
            if (chan >= 4) {
                return 10;
            }
            ret = pak_mempak_read(chan, slot, dst, size);
            break;
    }
    event_gate_reset_start_thread();
    return ret;
}

void pak_workbuf_read_headers_gated_dispatch(s32 dev, s32 chan, u8 *dst) {
    if (dev == 0) {
        dev = g_pak_dispatch_mode;
    }
    event_gate_idle_stop_thread();
    switch (dev) {
        case PAK_DEV_EEPROM: {
            s32 i;
            for (i = 0; i < pak_eeprom_cfg_block.numSlots; i++) {
                SaveBuf *buf;
                u8 addr = (i * g_pak_eeprom_entry_stride + 0x20) >> 3;
                osEepromLongRead(F5_PTR_GET(pak_resp_queue_h_w, void), addr, F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf), 0x18);
                buf = F5_PTR_GET(g_pak_io_workbuf_ptr, SaveBuf);
                if (buf->hdrCrc != adler32(adler32(0, NULL, 0), buf->hdr, 0x10)) {
                    mem_fill_byte_fast(dst, 0, 0x10);
                    dst += 0x10;
                } else {
                    memcpy(dst, buf->hdr, 0x10);
                    dst += 0x10;
                }
            }
            break;
        }
        case PAK_DEV_MEMPAK:
            pak_mempak_read_headers(chan, dst);
            break;
    }
    event_gate_reset_start_thread();
}
