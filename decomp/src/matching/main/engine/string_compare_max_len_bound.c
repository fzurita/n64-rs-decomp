
typedef unsigned char u8;

typedef int s32;

extern s32 get_string_length(u8 *);

typedef signed char s8;

typedef unsigned short u16;

typedef short s16;

typedef unsigned int u32;

typedef unsigned long long u64;

typedef long long s64;

typedef float f32;

typedef double f64;

extern __inline__ s32 cmp_max(u8 *a, u8 *b, s32 n);

s32 string_compare_strlen_bound(u8 *str1, u8 *str2);

u8 *name_table_entry_walk(u8 *arg_passthru_1, u8 *arg_walk_2);

u8 *record_name_field_copy(u8 *dst, const u8 *src, s32 n);

u8 *dir_name_entry_walk(u8 *dstNamePtr, u8 *srcNamePtr);

u8 *append_string_to_end_of_dst(u8 *dstStrPtr, u8 *srcStrPtr, s32 copyLimitWord);



/* --- member 5: string_compare_max_len_bound --- */
s32 string_compare_max_len_bound(u8 *a, u8 *b, s32 n) {
    while (n > 0) {
        if (*a == 0 && *b == 0) {
            return 0;
        }
        if (*a > *b) {
            return 1;
        }
        if (*a < *b) {
            return -1;
        }
        a++;
        b++;
        n--;
    }
    return 0;
}
