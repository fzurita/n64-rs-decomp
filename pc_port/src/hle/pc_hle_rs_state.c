/* RS64 save-state hooks for subsystems not part of the world-snapshot layer. */
#include <stddef.h>
#include <stdio.h>

int pc_worldsnap_request_save(const char *path, int slot, char *err_buf, size_t err_sz)
{
    if (err_buf && err_sz)
        snprintf(err_buf, err_sz, "RS64 world snapshots are not enabled (slot %d)", slot);
    (void)path;
    return -1;
}

int pc_worldsnap_request_load(const char *path, int slot, char *err_buf, size_t err_sz)
{
    if (err_buf && err_sz)
        snprintf(err_buf, err_sz, "RS64 world snapshots are not enabled (slot %d)", slot);
    (void)path;
    return -1;
}
