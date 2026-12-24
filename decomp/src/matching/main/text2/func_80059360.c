/* @rodata_f32 0x41400000=D_80032b00 */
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

typedef struct {
    u16 baseType;
    u8 f02;
    u8 unk_03;
    u8 pad04[0x6C];
    s32 modelH;
    u8 pad74[0x18];
    u32 wingmanKind;
} LevelActor;

typedef struct {
    u32 numActors;
    LevelActor **actors;
} LevelActorTable;

typedef struct {
    u8 pad00[0x23];
    u8 hiRes;
} GameInfo_59360;

extern void *func_80007ff0(void *, s32, u32);
extern s32 sprintf(char *, const char *, ...);
extern u16 func_8004bfc0(const char *, const char *);
extern void func_8004c30c(u16, f32, u16);
extern void *func_8004dcec(const char *, const void *, u32, u32);
extern u8 func_8004e608(const char *);
extern s32 func_8005fc00(s32);
extern void func_80060190(s32);
extern void func_80070dbc(void);
extern void *func_800eba00(const char *);

extern s32 D_80092e40;
extern GameInfo_59360 D_80121710;
extern s32 D_80121740;
extern LevelActorTable *D_801281a8;
extern u8 D_8012a530[0x53];
extern u16 D_8012a588[8];
extern u8 D_8012a598[6];

s32 func_80059360(void) {
    char path[0x28];
    const void *tint = NULL;
    const char *name = NULL;
    const char *prefix;
    u32 n;

    func_80007ff0(D_8012a598, 1, 6);
    func_80007ff0(D_8012a530, 0, 0x53);
    func_80007ff0(D_8012a588, 0xFF, 0x10);

    for (n = 0; n < D_801281a8->numActors; n++) {
        LevelActor *rec = D_801281a8->actors[n];
        u8 whole;
        u32 type;

        if (rec->unk_03 != 0 && !D_80121710.hiRes) {
            continue;
        }
        tint = NULL;
        prefix = "";
        type = rec->baseType;
        whole = 1;
        if (D_8012a530[type] != 0) {
            continue;
        }
        D_8012a530[type] = 1;
        switch (type) {
        case 0x0C:
            prefix = "imp_stuff/";
            name = "tiefighter";
            break;
        case 0x12:
            prefix = "imp_stuff/";
            name = "tieinter";
            break;
        case 0x13:
            func_80060190(0xD);
            prefix = "imp_stuff/";
            name = "tiebomber";
            break;
        case 0x29:
            prefix = "imp_stuff/";
            name = D_80121710.hiRes ? "tie_d" : "tie_dl";
            break;
        case 0x0D:
            prefix = "imp_stuff/";
            name = func_8005fc00(4) ? "gun_turretl" : "gun_turret";
            break;
        case 0x0E:
            prefix = "imp_stuff/";
            name = "prbdroid";
            break;
        case 0x1E:
            prefix = "imp_stuff/";
            name = func_8005fc00(4) ? "mis_turret" : "mis_turretl";
            break;
        case 0x14:
            prefix = "gnrc_stuff/";
            name = "destbuild";
            break;
        case 0x2A:
            prefix = "gnrc_stuff/";
            name = "radardish";
            break;
        case 0x24:
            prefix = "imp_stuff/";
            name = "shuttle";
            break;
        case 0x25:
            prefix = "imp_stuff/";
            name = "tankdroid";
            break;
        case 0x2B:
            prefix = "reb_stuff/";
            name = "r_transp";
            break;
        case 0x2D:
            prefix = "imp_stuff/";
            name = "cargo01";
            break;
        case 0x3E:
            prefix = "imp_stuff/";
            name = "assboat";
            break;
        case 0x40:
            prefix = "imp_stuff/";
            name = "wskimmer";
            break;
        case 0x2E:
            prefix = "reb_stuff/";
            name = "r_combat";
            break;
        case 0x32:
            prefix = "gnrc_stuff/";
            name = D_801281a8->actors[n]->modelH ? "shield_h" : "shield";
            whole = 0;
            break;
        case 0x37:
            func_8004dcec("imp_stuff/wrld_dvfx", tint, 0, 0);
            prefix = "imp_stuff/";
            name = "wrld_dvstr";
            break;
        case 0x3B:
            prefix = "imp_stuff/";
            name = "trooper";
            break;
        case 0x50:
            prefix = "imp_stuff/";
            name = "bsoldier";
            break;
        case 0x3C:
            prefix = "reb_stuff/";
            name = "r_pilot";
            break;
        case 0x3D:
            prefix = "gnrc_stuff/";
            name = "civilian";
            break;
        case 0x41:
            prefix = "reb_stuff/";
            name = "r_turret";
            break;
        case 0x42:
            prefix = "imp_stuff/";
            name = "tal_turret";
            break;
        case 0x43:
            prefix = "gnrc_stuff/";
            name = "cloudcar";
            break;
        case 0x44:
            func_8004dcec(func_8005fc00(3) ? "imp_stuff/lplatformlo" : "imp_stuff/lplatform", tint, 1, 0x10000);
            continue;
        case 0x4A:
            prefix = "imp_stuff/";
            name = "pwrgen";
            break;
        case 0x4C:
            prefix = "gnrc_stuff/";
            name = "powerup";
            whole = 0;
            break;
        case 0x4D:
            prefix = "imp_stuff/";
            name = "raptor";
            break;
        case 0x2C:
            prefix = "imp_stuff/";
            name = "hvyshut";
            break;
        case 0x48:
            prefix = "imp_stuff/";
            name = "bosshut";
            break;
        case 0x0F:
            prefix = "imp_stuff/";
            name = D_80121710.hiRes ? "atat" : "atat_lo";
            if (D_80121740 == 6) {
                tint = &D_80092e40;
            }
            func_800eba00("imp_stuff/atat_walk");
            func_800eba00("imp_stuff/atat_die");
            break;
        case 0x1F:
            prefix = "imp_stuff/";
            name = func_8005fc00(1) ? "atst_hi" : "atst";
            if (D_80121740 == 6) {
                tint = &D_80092e40;
            }
            func_800eba00("imp_stuff/atst_walk");
            func_800eba00("imp_stuff/atst_start");
            func_800eba00("imp_stuff/atst_stop");
            break;
        case 0x47:
            prefix = "reb_stuff/";
            name = D_80121710.hiRes ? "atpt_i_hi" : "atpt_i";
            func_800eba00("reb_stuff/atpt_walk");
            func_800eba00("reb_stuff/atpt_start");
            func_800eba00("reb_stuff/atpt_stop");
            break;
        case 0x28:
            prefix = "imp_stuff/";
            switch (D_80121740) {
            case 4:
                name = "g5turret";
                break;
            case 0x11:
                name = "dsturret";
                break;
            default:
                name = "megaturret";
                break;
            }
            break;
        case 0x2F:
        case 0x30:
        case 0x31:
            D_8012a530[0x2F] = D_8012a530[0x30] = D_8012a530[0x31] = 1;
            prefix = "imp_stuff/";
            name = "train";
            break;
        case 0x33:
            prefix = "imp_stuff/";
            name = "train_pil";
            break;
        case 0x34:
        case 0x35:
            D_8012a530[0x34] = D_8012a530[0x35] = 1;
            prefix = "reb_stuff/";
            name = "r_train";
            break;
        case 0x36:
            prefix = "reb_stuff/";
            name = "r_tr_pil";
            break;
        case 0x45:
            break;
        case 0x27: {
            s32 craft;
            D_8012a530[type] = 0;
            switch (D_801281a8->actors[n]->wingmanKind) {
            case 0:
            default:
                name = "wmxwng";
                craft = 2;
                break;
            case 1:
                name = "wmywng";
                craft = 3;
                break;
            case 2:
                name = "wmawng";
                craft = 0;
                break;
            case 3:
                name = "wmvwng";
                craft = 1;
                break;
            case 4:
                name = "wmspdr";
                craft = 4;
                break;
            case 5:
                name = "wmfalc";
                craft = 5;
                break;
            case 6:
                name = "tie";
                craft = 7;
                break;
            case 7:
                name = "t16";
                craft = 6;
                break;
            }
            if (!func_8004e608(name)) {
                sprintf(path, "pl_crafts/%s", name);
                func_8004dcec(path, tint, 1, 0);
            }
            func_80060190(craft);
            continue;
        }
        default:
            name = NULL;
            break;
        }
        if (name != NULL) {
            sprintf(path, "%s%s", prefix, name);
            if (whole) {
                func_8004dcec(path, tint, 1, 0);
            } else {
                func_8004dcec(path, tint, 0, 0);
            }
        }
    }

    switch (D_80121740) {
    case 5:
    case 6:
    case 9:
    case 11:
    case 13:
    case 14:
        func_8004dcec("gnrc_stuff/lamps", tint, 1, 0x10000);
        break;
    default:
        break;
    }

    if (D_8012a530[0x32] != 0 || D_80121740 == 0xF) {
        func_80070dbc();
    }
    if (D_8012a530[0x3B] != 0) {
        prefix = "imp_stuff/";
        if (D_80121710.hiRes) {
            sprintf(path, "%strp_anm_run", prefix);
            D_8012a588[0] = func_8004bfc0("st_run", path);
            sprintf(path, "%strp_anm_sht", prefix);
            D_8012a588[1] = func_8004bfc0("st_sht", path);
            func_8004c30c(D_8012a588[0], 12.0f, 0);
            func_8004c30c(D_8012a588[1], 12.0f, 0);
        } else {
            sprintf(path, "%strp_anm_run_lo", prefix);
            D_8012a588[0] = func_8004bfc0("st_run", path);
            func_8004c30c(D_8012a588[0], 2.4f, 0);
            D_8012a588[1] = 0xFFFFU;
        }
    }
    if (D_8012a530[0x3C] != 0) {
        prefix = "reb_stuff/";
        if (D_80121710.hiRes) {
            sprintf(path, "%sr_pilot_anm", prefix);
            D_8012a588[2] = func_8004bfc0("rp_run", path);
            func_8004c30c(D_8012a588[2], 12.0f, 0);
        } else {
            sprintf(path, "%sr_pilot_anm_lo", prefix);
            D_8012a588[2] = func_8004bfc0("rp_run", path);
            func_8004c30c(D_8012a588[2], 2.4f, 0);
        }
    }
    if (D_8012a530[0x3D] != 0) {
        prefix = "gnrc_stuff/";
        if (D_80121710.hiRes) {
            sprintf(path, "%sciv_anm_run", prefix);
            D_8012a588[4] = func_8004bfc0("civ_run", path);
            func_8004c30c(D_8012a588[4], 12.0f, 0);
        } else {
            sprintf(path, "%sciv_anm_run_lo", prefix);
            D_8012a588[4] = func_8004bfc0("civ_run", path);
            func_8004c30c(D_8012a588[4], 2.4f, 0);
        }
    }
    if (D_8012a530[0x50] != 0) {
        prefix = "imp_stuff/";
        if (D_80121710.hiRes) {
            sprintf(path, "%sblk_anm_run", prefix);
            D_8012a588[6] = func_8004bfc0("ibu_run", path);
            func_8004c30c(D_8012a588[6], 12.0f, 0);
        } else {
            sprintf(path, "%sblk_anm_run_lo", prefix);
            D_8012a588[6] = func_8004bfc0("ibu_run", path);
            func_8004c30c(D_8012a588[6], 2.4f, 0);
        }
    }
    { u32 da = (u32)name ^ (u32)D_80121740; u32 db = da ^ (u32)D_801281a8; da ^= db; }
    return 1;
}
