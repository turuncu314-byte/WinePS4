// The kit wraps these file functions (every call goes to its ps4_fileat.cpp versions), and with no
// other library calling the real ones lld leaves them as imports that no PS4 module provides:
// create-fself refuses the eboot ("missing module for symbol (openat)"); lld does not fetch libc.a's
// definitions for a wrap. Nothing calls these.
#include <errno.h>

#define UNUSED_REAL(name) \
    int name() {          \
        errno = ENOSYS;   \
        return -1;        \
    }

UNUSED_REAL(openat)
UNUSED_REAL(fchdir)
UNUSED_REAL(fchmodat)
UNUSED_REAL(fstatat)
UNUSED_REAL(fstatvfs)
UNUSED_REAL(readlink)
UNUSED_REAL(statvfs)
UNUSED_REAL(unlinkat)
UNUSED_REAL(utimensat)

char* getcwd() {
    errno = ENOSYS;
    return 0;
}
char* realpath() {
    errno = ENOSYS;
    return 0;
}


/* WinePS4 build-fix stubs */
#include <stdint.h>
#include <stddef.h>
#include <errno.h>

__attribute__((weak)) int ac_ps4_quiesce(unsigned int timeout_ms) {
    (void)timeout_ms;
    return 0;
}

__attribute__((weak)) void* eglGetProcAddress(const char* procname) {
    (void)procname;
    return NULL;
}

__attribute__((weak)) const char* eglQueryString(void* dpy, int name) {
    (void)dpy;
    (void)name;
    return NULL;
}

__attribute__((weak)) int32_t sceKernelJitCreateSharedMemory(const char* name, size_t len, int32_t max_prot, int32_t* fd) {
    (void)name; (void)len; (void)max_prot; (void)fd;
    return -ENOSYS;
}

__attribute__((weak)) int32_t sceKernelJitCreateAliasOfSharedMemory(int32_t fd, int32_t max_prot, int32_t* alias_fd) {
    (void)fd; (void)max_prot; (void)alias_fd;
    return -ENOSYS;
}


__attribute__((weak)) void ps4kit_set_fsr_enabled(int on) { (void)on; }
__attribute__((weak)) void ps4kit_set_fsr_sharpness(float s) { (void)s; }


void ZSTD_trace_decompress_begin(void* dctx) { (void)dctx; }
void ZSTD_trace_decompress_end(void* dctx) { (void)dctx; }


#include <stdio.h>
#include <arpa/inet.h>
__attribute__((weak)) int __inet_aton(const char *cp, struct in_addr *inp) {
    unsigned int a, b, c, d;
    if (!cp || sscanf(cp, "%u.%u.%u.%u", &a, &b, &c, &d) != 4) return 0;
    if (a > 255 || b > 255 || c > 255 || d > 255) return 0;
    if (inp) inp->s_addr = htonl((a << 24) | (b << 16) | (c << 8) | d);
    return 1;
}
