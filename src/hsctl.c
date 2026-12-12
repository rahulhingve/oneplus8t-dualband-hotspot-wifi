/*
 * hsctl.c - Static ARM64 freestanding controller, zero-CPU inotify daemon,
 * LAN router web portal, router.lan mini-DNS responder, and RTSP scanner
 * for OnePlus 8T (kebab) Dual-Band Hotspot.
 *
 * Build:
 *   clang --target=aarch64-linux-gnu -ffreestanding -nostdlib -static \
 *         -fuse-ld=lld -O2 -Wall -Wextra -Werror -s -o hsctl hsctl.c
 */

typedef __SIZE_TYPE__ size_t;
typedef __INT64_TYPE__ ssize_t;
typedef __UINT8_TYPE__ uint8_t;
typedef __INT16_TYPE__ int16_t;
typedef __UINT16_TYPE__ uint16_t;
typedef __INT32_TYPE__ int32_t;
typedef __UINT32_TYPE__ uint32_t;
typedef __INT64_TYPE__ int64_t;
typedef __UINT64_TYPE__ uint64_t;

#define NULL ((void *)0)
#define AT_FDCWD (-100)
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_CREAT 0100
#define O_TRUNC 01000
#define O_NONBLOCK 04000
#define O_DIRECTORY 040000
#define O_CLOEXEC 02000000

#define AF_UNIX 1
#define AF_INET 2
#define AF_INET6 10
#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define SOCK_RAW 3
#define SOCK_NONBLOCK 04000
#define SOCK_CLOEXEC 02000000

#define IPPROTO_UDP 17
#define SOL_SOCKET 1
#define SOL_IPV6 41
#define SO_REUSEADDR 2
#define SO_ERROR 4
#define SO_MARK 36
#define IPV6_CHECKSUM 7
#define IPV6_V6ONLY 26
#define IPV6_RECVPKTINFO 49
#define IPV6_PKTINFO 50
#define IPV6_ORIGDSTADDR 74
#define IPV6_RECVORIGDSTADDR 74
#define IPV6_TRANSPARENT 75
#define MSG_NOSIGNAL 0x4000

#define F_GETFL 3
#define F_SETFL 4

#define POLLIN 0x0001
#define POLLOUT 0x0004
#define POLLERR 0x0008
#define POLLHUP 0x0010

#define EAGAIN 11
#define EINTR 4
#define EINPROGRESS 115

#define SIGCHLD 17
#define LOCK_EX 2
#define LOCK_NB 4
#define LOCK_UN 8
#define WNOHANG 1

#define PROT_READ 1
#define PROT_WRITE 2
#define MAP_PRIVATE 0x02
#define MAP_ANONYMOUS 0x20
#define MAP_FAILED ((void *)-1)

#define CLOCK_MONOTONIC 1

#define SIOCGIFADDR 0x8915
#define SIOCGIFNETMASK 0x891b
#define SIOCGIFINDEX 0x8933

#define IN_MOVED_TO 0x00000080U
#define IN_CREATE 0x00000100U
#define IN_DELETE 0x00000200U
#define IN_DELETE_SELF 0x00000400U
#define IN_MOVE_SELF 0x00000800U
#define IN_CLOSE_WRITE 0x00000008U
#define IN_IGNORED 0x00008000U
#define IN_CLOEXEC O_CLOEXEC
#define IN_NONBLOCK O_NONBLOCK

#define SYS_dup3 24
#define SYS_fcntl 25
#define SYS_inotify_init1 26
#define SYS_inotify_add_watch 27
#define SYS_ioctl 29
#define SYS_flock 32
#define SYS_unlinkat 35
#define SYS_ftruncate 46
#define SYS_fchmodat 53
#define SYS_openat 56
#define SYS_close 57
#define SYS_pipe2 59
#define SYS_getdents64 61
#define SYS_lseek 62
#define SYS_read 63
#define SYS_write 64
#define SYS_ppoll 73
#define SYS_fsync 82
#define SYS_exit_group 94
#define SYS_nanosleep 101
#define SYS_clock_gettime 113
#define SYS_kill 129
#define SYS_setgid 144
#define SYS_setuid 146
#define SYS_setsid 157
#define SYS_getpid 172
#define SYS_socket 198
#define SYS_bind 200
#define SYS_listen 201
#define SYS_connect 203
#define SYS_getsockname 204
#define SYS_getpeername 205
#define SYS_sendto 206
#define SYS_recvfrom 207
#define SYS_setsockopt 208
#define SYS_getsockopt 209
#define SYS_sendmsg 211
#define SYS_recvmsg 212
#define SYS_munmap 215
#define SYS_clone 220
#define SYS_execve 221
#define SYS_mmap 222
#define SYS_accept4 242
#define SYS_wait4 260
#define SYS_getrandom 278

#define CTRL_DIR "/data/vendor/wifi/hostapd/ctrl"
#define HOSTAPD_DIR "/data/vendor/wifi/hostapd"
#define SOCK_DIR "/data/vendor/wifi/hostapd/sockets"
#define ADB_DIR "/data/adb"
#define CFG_PATH "/data/adb/dualband_hotspot.conf"
#define PID_PATH "/data/adb/dualband_hotspot.pid"
#define DEVINFO_PATH "/dev/block/bootdevice/by-name/devinfo"
#define DEVINFO_PATH_ALT "/dev/block/by-name/devinfo"
#define WEB_HTML_PATH "/data/adb/modules/lunaris_dualband_hotspot/webroot/index.html"
#define PORTAL_PORT 8080
#define DNS_PORT 8053
#define DNS6_PORT 8054

struct sockaddr_un {
    uint16_t sun_family;
    char sun_path[108];
};

struct in_addr {
    uint32_t s_addr;
};

struct sockaddr_in {
    uint16_t sin_family;
    uint16_t sin_port;
    struct in_addr sin_addr;
    uint8_t sin_zero[8];
};

struct in6_addr {
    uint8_t s6_addr[16];
};

struct sockaddr_in6 {
    uint16_t sin6_family;
    uint16_t sin6_port;
    uint32_t sin6_flowinfo;
    struct in6_addr sin6_addr;
    uint32_t sin6_scope_id;
};

struct in6_pktinfo {
    struct in6_addr ipi6_addr;
    int32_t ipi6_ifindex;
};

struct iovec {
    void *iov_base;
    size_t iov_len;
};

struct msghdr {
    void *msg_name;
    int32_t msg_namelen;
    int32_t _pad0;
    struct iovec *msg_iov;
    size_t msg_iovlen;
    void *msg_control;
    size_t msg_controllen;
    uint32_t msg_flags;
    uint32_t _pad1;
};

struct cmsghdr {
    size_t cmsg_len;
    int32_t cmsg_level;
    int32_t cmsg_type;
};

struct ifreq {
    char ifr_name[16];
    union {
        struct sockaddr_in ifr_addr;
        int32_t ifr_ifindex;
        uint8_t raw[24];
    };
};

struct pollfd {
    int32_t fd;
    int16_t events;
    int16_t revents;
};

struct timespec {
    int64_t tv_sec;
    int64_t tv_nsec;
};

struct linux_dirent64 {
    uint64_t d_ino;
    int64_t d_off;
    uint16_t d_reclen;
    uint8_t d_type;
    char d_name[];
};

struct inotify_event {
    int32_t wd;
    uint32_t mask;
    uint32_t cookie;
    uint32_t len;
    char name[];
};

/* --- Raw syscall & minimal runtime primitives --- */

static inline long sc6(long n, long a0, long a1, long a2, long a3, long a4, long a5) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    register long x1 __asm__("x1") = a1;
    register long x2 __asm__("x2") = a2;
    register long x3 __asm__("x3") = a3;
    register long x4 __asm__("x4") = a4;
    register long x5 __asm__("x5") = a5;
    __asm__ volatile("svc #0"
                     : "+r"(x0)
                     : "r"(x8), "r"(x1), "r"(x2), "r"(x3), "r"(x4), "r"(x5)
                     : "memory", "cc");
    return x0;
}

static size_t s_len(const char *s) {
    size_t n = 0;
    while (s[n]) n++;
    return n;
}

static void s_zero(void *p, size_t n) {
    uint8_t *b = (uint8_t *)p;
    for (size_t i = 0; i < n; i++) b[i] = 0;
}

void *memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
    return dst;
}

void *memset(void *dst, int c, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    for (size_t i = 0; i < n; i++) d[i] = (uint8_t)c;
    return dst;
}

static void s_cpy(char *d, const char *s, size_t max) {
    size_t i = 0;
    if (max == 0) return;
    while (i + 1 < max && s[i]) {
        d[i] = s[i];
        i++;
    }
    d[i] = '\0';
}

static char to_lower_c(char c) {
    return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
}

static int s_eq(const char *a, const char *b) {
    size_t i = 0;
    while (a[i] && b[i]) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

static int s_eqi(const char *a, const char *b) {
    size_t i = 0;
    while (a[i] && b[i]) {
        if (to_lower_c(a[i]) != to_lower_c(b[i])) return 0;
        i++;
    }
    return a[i] == b[i];
}

static int s_starts(const char *s, const char *pfx) {
    size_t i = 0;
    while (pfx[i]) {
        if (s[i] != pfx[i]) return 0;
        i++;
    }
    return 1;
}

static int s_startsi(const char *s, const char *pfx) {
    size_t i = 0;
    while (pfx[i]) {
        if (to_lower_c(s[i]) != to_lower_c(pfx[i])) return 0;
        i++;
    }
    return 1;
}

static const char *s_find(const char *hay, const char *needle) {
    size_t nlen = s_len(needle);
    if (nlen == 0) return hay;
    for (size_t i = 0; hay[i]; i++) {
        size_t j = 0;
        while (j < nlen && hay[i + j] == needle[j]) j++;
        if (j == nlen) return hay + i;
    }
    return NULL;
}

static const char *s_findi(const char *hay, const char *needle) {
    size_t nlen = s_len(needle);
    if (nlen == 0) return hay;
    for (size_t i = 0; hay[i]; i++) {
        size_t j = 0;
        while (j < nlen && to_lower_c(hay[i + j]) == to_lower_c(needle[j])) j++;
        if (j == nlen) return hay + i;
    }
    return NULL;
}

static uint16_t bswap16(uint16_t v) { return (uint16_t)((v >> 8) | (v << 8)); }
static uint32_t bswap32(uint32_t v) {
    return ((v & 0x000000FFU) << 24) | ((v & 0x0000FF00U) << 8) |
           ((v & 0x00FF0000U) >> 8) | ((v & 0xFF000000U) >> 24);
}
#define HTONS(v) bswap16((uint16_t)(v))
#define HTONL(v) bswap32((uint32_t)(v))
#define NTOHS(v) bswap16((uint16_t)(v))
#define NTOHL(v) bswap32((uint32_t)(v))

static void w_fd(int fd, const char *s, size_t n) {
    size_t off = 0;
    while (off < n) {
        long r = sc6(SYS_write, fd, (long)(s + off), (long)(n - off), 0, 0, 0);
        if (r <= 0) break;
        off += (size_t)r;
    }
}

static void w_out(const char *s) { w_fd(1, s, s_len(s)); }
static void w_err(const char *s) { w_fd(2, s, s_len(s)); }

static void sleep_ms(long ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    sc6(SYS_nanosleep, (long)&ts, 0, 0, 0, 0, 0);
}

static int64_t mono_ms(void) {
    struct timespec ts;
    if (sc6(SYS_clock_gettime, CLOCK_MONOTONIC, (long)&ts, 0, 0, 0, 0) < 0) return 0;
    return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

static int parse_int(const char *s) {
    int neg = 0, val = 0;
    size_t i = 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    if (s[i] == '-') { neg = 1; i++; }
    while (s[i] >= '0' && s[i] <= '9') {
        val = val * 10 + (s[i] - '0');
        i++;
    }
    return neg ? -val : val;
}

static int64_t parse_i64(const char *s) {
    int neg = 0;
    int64_t val = 0;
    size_t i = 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    if (s[i] == '-') { neg = 1; i++; }
    while (s[i] >= '0' && s[i] <= '9') {
        val = val * 10 + (s[i] - '0');
        i++;
    }
    return neg ? -val : val;
}

static void fmt_int(long v, char *buf, size_t max) {
    char tmp[32];
    int n = 0, neg = 0;
    size_t i = 0;
    if (max == 0) return;
    if (v < 0) { neg = 1; v = -v; }
    if (v == 0) tmp[n++] = '0';
    while (v > 0 && n < 30) {
        tmp[n++] = (char)('0' + (v % 10));
        v /= 10;
    }
    if (neg && i + 1 < max) buf[i++] = '-';
    while (n > 0 && i + 1 < max) buf[i++] = tmp[--n];
    buf[i] = '\0';
}

static int hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static size_t decode_hex(const char *hex, char *out, size_t max) {
    size_t hi = 0, oi = 0;
    while (hex[hi] && hex[hi + 1] && oi + 1 < max) {
        int a = hex_val(hex[hi]);
        int b = hex_val(hex[hi + 1]);
        if (a < 0 || b < 0) break;
        out[oi++] = (char)((a << 4) | b);
        hi += 2;
    }
    out[oi] = '\0';
    return oi;
}

static void sanitize_ssid(char *s) {
    size_t r = 0, w = 0;
    while (s[r] && w < 32) {
        uint8_t c = (uint8_t)s[r++];
        if (c < 0x20 || c == 0x7f) continue;
        s[w++] = (char)c;
    }
    while (w > 0 && (((uint8_t)s[w - 1] & 0xC0) == 0x80 || ((uint8_t)s[w - 1] & 0x80) != 0)) {
        size_t pos = 0, last_good = 0;
        while (pos < w) {
            uint8_t b = (uint8_t)s[pos];
            size_t clen = 1;
            if ((b & 0x80) == 0) clen = 1;
            else if ((b & 0xE0) == 0xC0) clen = 2;
            else if ((b & 0xF0) == 0xE0) clen = 3;
            else if ((b & 0xF8) == 0xF0) clen = 4;
            else { w = last_good; break; }
            if (pos + clen > w) { w = last_good; break; }
            pos += clen;
            last_good = pos;
        }
        if (pos == w) break;
    }
    s[w] = '\0';
}

static void sanitize_pin(char *s) {
    size_t r = 0, w = 0;
    while (s[r] && w < 31) {
        uint8_t c = (uint8_t)s[r++];
        if (c >= 0x21 && c <= 0x7e) s[w++] = (char)c;
    }
    s[w] = '\0';
}

/* --- Dynamic mmap-backed / fixed string builder --- */

struct sbuf {
    char *data;
    size_t len;
    size_t cap;
    int is_mmap;
};

static int sb_init_mmap(struct sbuf *sb, size_t cap) {
    void *p = (void *)sc6(SYS_mmap, 0, (long)cap, PROT_READ | PROT_WRITE,
                          MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if ((long)p < 0 && (long)p >= -4095) {
        sb->data = NULL;
        sb->len = sb->cap = 0;
        sb->is_mmap = 0;
        return -1;
    }
    sb->data = (char *)p;
    sb->len = 0;
    sb->cap = cap;
    sb->is_mmap = 1;
    sb->data[0] = '\0';
    return 0;
}

static void sb_init_buf(struct sbuf *sb, char *buf, size_t cap) {
    sb->data = buf;
    sb->len = 0;
    sb->cap = cap;
    sb->is_mmap = 0;
    if (cap > 0) sb->data[0] = '\0';
}

static void sb_free(struct sbuf *sb) {
    if (sb->is_mmap && sb->data && sb->cap > 0) {
        sc6(SYS_munmap, (long)sb->data, (long)sb->cap, 0, 0, 0, 0);
    }
    sb->data = NULL;
    sb->len = sb->cap = 0;
    sb->is_mmap = 0;
}

static void sb_putn(struct sbuf *sb, const char *s, size_t n) {
    if (!sb->data || sb->len + 1 >= sb->cap) return;
    size_t avail = sb->cap - 1 - sb->len;
    if (n > avail) n = avail;
    memcpy(sb->data + sb->len, s, n);
    sb->len += n;
    sb->data[sb->len] = '\0';
}

static void sb_puts(struct sbuf *sb, const char *s) { sb_putn(sb, s, s_len(s)); }
static void sb_putc(struct sbuf *sb, char c) { sb_putn(sb, &c, 1); }

static void sb_int(struct sbuf *sb, int64_t v) {
    char tmp[32];
    int n = 0, neg = 0;
    if (v < 0) { neg = 1; v = -v; }
    if (v == 0) tmp[n++] = '0';
    while (v > 0 && n < 30) {
        tmp[n++] = (char)('0' + (v % 10));
        v /= 10;
    }
    if (neg) sb_putc(sb, '-');
    while (n > 0) sb_putc(sb, tmp[--n]);
}

static void sb_jstr(struct sbuf *sb, const char *s) {
    const char *hx = "0123456789abcdef";
    sb_putc(sb, '"');
    for (size_t i = 0; s[i]; i++) {
        uint8_t c = (uint8_t)s[i];
        if (c == '"' || c == '\\') {
            sb_putc(sb, '\\');
            sb_putc(sb, (char)c);
        } else if (c < 0x20) {
            char esc[6] = {'\\', 'u', '0', '0', hx[(c >> 4) & 0xf], hx[c & 0xf]};
            sb_putn(sb, esc, 6);
        } else {
            sb_putc(sb, (char)c);
        }
    }
    sb_putc(sb, '"');
}

/* --- File helpers --- */

static int file_exists(const char *path) {
    int fd = (int)sc6(SYS_openat, AT_FDCWD, (long)path, O_RDONLY, 0, 0, 0);
    if (fd >= 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}

static int read_file_all(const char *path, char *buf, size_t max) {
    int fd = (int)sc6(SYS_openat, AT_FDCWD, (long)path, O_RDONLY, 0, 0, 0);
    if (fd < 0) return -1;
    size_t total = 0;
    while (total + 1 < max) {
        long r = sc6(SYS_read, fd, (long)(buf + total), (long)(max - 1 - total), 0, 0, 0);
        if (r <= 0) break;
        total += (size_t)r;
    }
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    buf[total] = '\0';
    return (int)total;
}

static int write_file_all(const char *path, const char *buf, size_t len, int mode) {
    int fd = (int)sc6(SYS_openat, AT_FDCWD, (long)path, O_WRONLY | O_CREAT | O_TRUNC, mode, 0, 0);
    if (fd < 0) return -1;
    w_fd(fd, buf, len);
    sc6(SYS_fchmodat, AT_FDCWD, (long)path, mode, 0, 0, 0);
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    return 0;
}

/* --- IPv4 & Netdev helpers --- */

static void fmt_ipv4(uint32_t ip_net, char *out, size_t max) {
    uint32_t h = NTOHL(ip_net);
    struct sbuf sb;
    sb_init_buf(&sb, out, max);
    sb_int(&sb, (h >> 24) & 0xff); sb_putc(&sb, '.');
    sb_int(&sb, (h >> 16) & 0xff); sb_putc(&sb, '.');
    sb_int(&sb, (h >> 8) & 0xff);  sb_putc(&sb, '.');
    sb_int(&sb, h & 0xff);
}

static int parse_ipv4(const char *s, uint32_t *out_net) {
    uint32_t parts[4] = {0, 0, 0, 0};
    int idx = 0, digits = 0;
    size_t i = 0;
    while (s[i]) {
        char c = s[i];
        if (c >= '0' && c <= '9') {
            parts[idx] = parts[idx] * 10 + (uint32_t)(c - '0');
            if (parts[idx] > 255) return 0;
            digits++;
        } else if (c == '.' && digits > 0 && idx < 3) {
            idx++;
            digits = 0;
        } else {
            break;
        }
        i++;
    }
    if (idx != 3 || digits == 0) return 0;
    uint32_t h = (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8) | parts[3];
    *out_net = HTONL(h);
    return 1;
}

static int get_iface_ipv4(const char *iface, uint32_t *ip_net, uint32_t *mask_net) {
    int fd = (int)sc6(SYS_socket, AF_INET, SOCK_DGRAM, 0, 0, 0, 0);
    if (fd < 0) return -1;
    struct ifreq ifr;
    s_zero(&ifr, sizeof(ifr));
    s_cpy(ifr.ifr_name, iface, sizeof(ifr.ifr_name));
    if (sc6(SYS_ioctl, fd, SIOCGIFADDR, (long)&ifr, 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -1;
    }
    if (ip_net) *ip_net = ifr.ifr_addr.sin_addr.s_addr;
    if (mask_net) {
        s_zero(&ifr, sizeof(ifr));
        s_cpy(ifr.ifr_name, iface, sizeof(ifr.ifr_name));
        if (sc6(SYS_ioctl, fd, SIOCGIFNETMASK, (long)&ifr, 0, 0, 0) == 0) {
            *mask_net = ifr.ifr_addr.sin_addr.s_addr;
        } else {
            *mask_net = HTONL(0xFFFFFF00U);
        }
    }
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    return 0;
}

static int get_iface_ifindex(const char *iface) {
    int fd = (int)sc6(SYS_socket, AF_INET, SOCK_DGRAM, 0, 0, 0, 0);
    if (fd < 0) return -1;
    struct ifreq ifr;
    s_zero(&ifr, sizeof(ifr));
    s_cpy(ifr.ifr_name, iface, sizeof(ifr.ifr_name));
    int rc = (sc6(SYS_ioctl, fd, SIOCGIFINDEX, (long)&ifr, 0, 0, 0) < 0) ? -1 : ifr.ifr_ifindex;
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    return rc;
}

/* Check /proc/net/route so 192.168.1.1 / 192.168.43.1 portal alias never conflicts with upstream. */
static int has_upstream_subnet_hex(const char *hex_le_net) {
    char buf[4096];
    int n = read_file_all("/proc/net/route", buf, sizeof(buf));
    if (n <= 0) return 0;
    size_t i = 0;
    while (buf[i] && buf[i] != '\n') i++; /* skip header */
    if (buf[i] == '\n') i++;
    while (buf[i]) {
        size_t ls = i;
        while (buf[i] && buf[i] != '\n') i++;
        size_t le = i;
        if (buf[i] == '\n') i++;
        buf[le] = '\0';

        const char *line = buf + ls;
        /* Col 0: iface, Col 1: Destination */
        size_t p = 0;
        while (line[p] && line[p] != '\t' && line[p] != ' ') p++;
        if (p > 0 && line[p]) {
            char ifn[24];
            s_cpy(ifn, line, p + 1 < sizeof(ifn) ? p + 1 : sizeof(ifn));
            while (line[p] == '\t' || line[p] == ' ') p++;
            if (!s_eq(ifn, "ap_br_wlan2") && !s_eq(ifn, "wlan2") && !s_eq(ifn, "wlan3")) {
                if (s_startsi(line + p, hex_le_net)) return 1;
            }
        }
    }
    return 0;
}

/* --- hostapd ctrl socket client --- */

static uint32_t g_seq = 0;

static void fmt_sock_path(char *buf, long pid, uint32_t seq) {
    const char *pfx = SOCK_DIR "/.hs_";
    char pbuf[16], sbuf[16];
    fmt_int(pid, pbuf, sizeof(pbuf));
    fmt_int((long)seq, sbuf, sizeof(sbuf));
    size_t pos = 0;
    for (size_t i = 0; pfx[i] && pos < 100; i++) buf[pos++] = pfx[i];
    for (size_t i = 0; pbuf[i] && pos < 100; i++) buf[pos++] = pbuf[i];
    if (pos < 100) buf[pos++] = '_';
    for (size_t i = 0; sbuf[i] && pos < 100; i++) buf[pos++] = sbuf[i];
    buf[pos] = '\0';
}

static int hostapd_cmd(const char *sock_path, const char *cmd, char *reply, size_t reply_max) {
    int fd = (int)sc6(SYS_socket, AF_UNIX, SOCK_DGRAM, 0, 0, 0, 0);
    if (fd < 0) return -1;

    struct sockaddr_un local;
    s_zero(&local, sizeof(local));
    local.sun_family = AF_UNIX;
    fmt_sock_path(local.sun_path, sc6(SYS_getpid, 0, 0, 0, 0, 0, 0), ++g_seq);
    sc6(SYS_unlinkat, AT_FDCWD, (long)local.sun_path, 0, 0, 0, 0);

    if (sc6(SYS_bind, fd, (long)&local, (long)(2 + s_len(local.sun_path) + 1), 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -1;
    }
    sc6(SYS_fchmodat, AT_FDCWD, (long)local.sun_path, 0666, 0, 0, 0);

    struct sockaddr_un remote;
    s_zero(&remote, sizeof(remote));
    remote.sun_family = AF_UNIX;
    s_cpy(remote.sun_path, sock_path, sizeof(remote.sun_path));

    long r = sc6(SYS_sendto, fd, (long)cmd, (long)s_len(cmd), 0, (long)&remote,
                 (long)(2 + s_len(remote.sun_path) + 1));
    if (r < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        sc6(SYS_unlinkat, AT_FDCWD, (long)local.sun_path, 0, 0, 0, 0);
        return -1;
    }

    struct pollfd pfd = { fd, POLLIN, 0 };
    struct timespec ts = { 2, 0 };
    long pr = sc6(SYS_ppoll, (long)&pfd, 1, (long)&ts, 0, 0, 0);
    long n = -1;
    if (pr > 0) {
        n = sc6(SYS_recvfrom, fd, (long)reply, (long)(reply_max - 1), 0, 0, 0);
    }
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    sc6(SYS_unlinkat, AT_FDCWD, (long)local.sun_path, 0, 0, 0, 0);
    if (n < 0) return -1;
    reply[n] = '\0';
    while (n > 0 && (reply[n - 1] == '\n' || reply[n - 1] == '\r')) {
        reply[--n] = '\0';
    }
    return (int)n;
}

/* --- Config & Radio Status --- */

struct hs_config {
    char mode[16];       /* "split", "dual", "5g", "2g" */
    char ssid_2g[40];    /* custom 2.4 GHz SSID */
    char ssid_5g[40];    /* custom 5 GHz SSID */
    int keep_5g;         /* 1 = anti-drop, 0 = stock 300s */
    int portal_en;       /* 1 = LAN HTTP/DNS portal active */
    int notify_en;       /* 1 = Android notification on hotspot UP */
    int auto_hotspot;    /* 1 = auto-start hotspot after boot */
    char portal_pin[32]; /* optional router portal PIN */
};

static void load_config(struct hs_config *cfg) {
    s_zero(cfg, sizeof(*cfg));
    s_cpy(cfg->mode, "split", sizeof(cfg->mode));
    cfg->keep_5g = 1;
    cfg->portal_en = 1;
    cfg->notify_en = 1;
    cfg->auto_hotspot = 1;

    char buf[1536];
    int n = read_file_all(CFG_PATH, buf, sizeof(buf));
    if (n <= 0) return;

    size_t i = 0;
    while (buf[i]) {
        size_t start = i;
        while (buf[i] && buf[i] != '\n') i++;
        size_t end = i;
        if (buf[i] == '\n') i++;
        while (end > start && buf[end - 1] == '\r') end--;
        buf[end] = '\0';

        const char *line = buf + start;
        if (s_starts(line, "mode=")) {
            const char *m = line + 5;
            if (s_eq(m, "split") || s_eq(m, "dual") || s_eq(m, "5g") || s_eq(m, "2g")) {
                s_cpy(cfg->mode, m, sizeof(cfg->mode));
            }
        } else if (s_starts(line, "ssid_2g=")) {
            s_cpy(cfg->ssid_2g, line + 8, sizeof(cfg->ssid_2g));
            sanitize_ssid(cfg->ssid_2g);
        } else if (s_starts(line, "ssid_5g=")) {
            s_cpy(cfg->ssid_5g, line + 8, sizeof(cfg->ssid_5g));
            sanitize_ssid(cfg->ssid_5g);
        } else if (s_starts(line, "keep_5g=")) {
            cfg->keep_5g = (parse_int(line + 8) != 0) ? 1 : 0;
        } else if (s_starts(line, "portal_en=")) {
            cfg->portal_en = (parse_int(line + 10) != 0) ? 1 : 0;
        } else if (s_starts(line, "notify_en=")) {
            cfg->notify_en = (parse_int(line + 10) != 0) ? 1 : 0;
        } else if (s_starts(line, "auto_hotspot=")) {
            cfg->auto_hotspot = (parse_int(line + 13) != 0) ? 1 : 0;
        } else if (s_starts(line, "portal_pin=")) {
            s_cpy(cfg->portal_pin, line + 11, sizeof(cfg->portal_pin));
            sanitize_pin(cfg->portal_pin);
        }
    }
}

static int save_config(const struct hs_config *cfg) {
    char out[768];
    struct sbuf sb;
    sb_init_buf(&sb, out, sizeof(out));
    sb_puts(&sb, "mode="); sb_puts(&sb, cfg->mode); sb_putc(&sb, '\n');
    sb_puts(&sb, "ssid_2g="); sb_puts(&sb, cfg->ssid_2g); sb_putc(&sb, '\n');
    sb_puts(&sb, "ssid_5g="); sb_puts(&sb, cfg->ssid_5g); sb_putc(&sb, '\n');
    sb_puts(&sb, "keep_5g="); sb_puts(&sb, cfg->keep_5g ? "1\n" : "0\n");
    sb_puts(&sb, "portal_en="); sb_puts(&sb, cfg->portal_en ? "1\n" : "0\n");
    sb_puts(&sb, "notify_en="); sb_puts(&sb, cfg->notify_en ? "1\n" : "0\n");
    sb_puts(&sb, "auto_hotspot="); sb_puts(&sb, cfg->auto_hotspot ? "1\n" : "0\n");
    sb_puts(&sb, "portal_pin="); sb_puts(&sb, cfg->portal_pin); sb_putc(&sb, '\n');
    return write_file_all(CFG_PATH, sb.data, sb.len, 0600);
}

struct bss_info {
    char iface[16];
    int sock_present;
    int net_up;
    int enabled;
    int freq;
    int channel;
    int chwidth_mhz;
    int num_sta;
    char bssid[24];
    char live_ssid[40];
    char base_ssid[40];
};

static int kv_get(const char *text, const char *key, char *val, size_t max) {
    size_t klen = s_len(key);
    size_t i = 0;
    while (text[i]) {
        size_t ls = i;
        while (text[i] && text[i] != '\n') i++;
        size_t le = i;
        if (text[i] == '\n') i++;
        while (le > ls && text[le - 1] == '\r') le--;
        if (le - ls > klen && text[ls + klen] == '=') {
            int match = 1;
            for (size_t k = 0; k < klen; k++) {
                if (text[ls + k] != key[k]) { match = 0; break; }
            }
            if (match) {
                size_t vlen = le - (ls + klen + 1);
                if (vlen >= max) vlen = max - 1;
                for (size_t k = 0; k < vlen; k++) val[k] = text[ls + klen + 1 + k];
                val[vlen] = '\0';
                return 1;
            }
        }
    }
    return 0;
}

static void read_base_conf(const char *iface, char *base_ssid, char *pw, char *sae) {
    char cpath[96], cbuf[4096], tmp[128];
    struct sbuf sb;
    base_ssid[0] = pw[0] = sae[0] = '\0';
    sb_init_buf(&sb, cpath, sizeof(cpath));
    sb_puts(&sb, HOSTAPD_DIR "/hostapd_");
    sb_puts(&sb, iface);
    sb_puts(&sb, ".conf");

    if (read_file_all(cpath, cbuf, sizeof(cbuf)) <= 0) return;

    if (kv_get(cbuf, "ssid2", tmp, sizeof(tmp))) {
        decode_hex(tmp, base_ssid, 40);
    } else if (kv_get(cbuf, "ssid", tmp, sizeof(tmp))) {
        s_cpy(base_ssid, tmp, 40);
    }
    sanitize_ssid(base_ssid);
    if (kv_get(cbuf, "wpa_passphrase", tmp, sizeof(tmp))) s_cpy(pw, tmp, 128);
    if (kv_get(cbuf, "sae_password", tmp, sizeof(tmp))) s_cpy(sae, tmp, 128);
}

static void query_bss(const char *iface, struct bss_info *info) {
    s_zero(info, sizeof(*info));
    s_cpy(info->iface, iface, sizeof(info->iface));

    char spath[96], npath[96], rep[8192], tmp[64], pw[128], sae[128];
    struct sbuf sb;
    sb_init_buf(&sb, spath, sizeof(spath));
    sb_puts(&sb, CTRL_DIR "/");
    sb_puts(&sb, iface);

    sb_init_buf(&sb, npath, sizeof(npath));
    sb_puts(&sb, "/sys/class/net/");
    sb_puts(&sb, iface);
    sb_puts(&sb, "/flags");

    info->net_up = file_exists(npath);
    read_base_conf(iface, info->base_ssid, pw, sae);
    s_zero(pw, sizeof(pw));
    s_zero(sae, sizeof(sae));

    if (hostapd_cmd(spath, "STATUS", rep, sizeof(rep)) <= 0) return;
    info->sock_present = 1;

    if (kv_get(rep, "state", tmp, sizeof(tmp))) info->enabled = s_eq(tmp, "ENABLED");
    if (kv_get(rep, "freq", tmp, sizeof(tmp))) info->freq = parse_int(tmp);
    if (kv_get(rep, "channel", tmp, sizeof(tmp))) info->channel = parse_int(tmp);
    if (kv_get(rep, "num_sta[0]", tmp, sizeof(tmp))) info->num_sta = parse_int(tmp);
    if (kv_get(rep, "bssid[0]", tmp, sizeof(tmp))) s_cpy(info->bssid, tmp, sizeof(info->bssid));
    if (kv_get(rep, "ssid[0]", tmp, sizeof(tmp))) s_cpy(info->live_ssid, tmp, sizeof(info->live_ssid));

    int he_w = 0, vht_w = 0, sec = 0;
    if (kv_get(rep, "he_oper_chwidth", tmp, sizeof(tmp))) he_w = parse_int(tmp);
    if (kv_get(rep, "vht_oper_chwidth", tmp, sizeof(tmp))) vht_w = parse_int(tmp);
    if (kv_get(rep, "secondary_channel", tmp, sizeof(tmp))) sec = parse_int(tmp);
    int cw = he_w > vht_w ? he_w : vht_w;
    if (cw == 1) info->chwidth_mhz = 80;
    else if (cw == 2) info->chwidth_mhz = 160;
    else info->chwidth_mhz = (sec != 0) ? 40 : 20;
}

static void make_default_5g_ssid(const char *base, char *out) {
    const char *suf = "-5G";
    size_t slen = 3, max_base = 32 - slen;
    size_t blen = s_len(base);
    size_t pos = 0;
    if (blen == 0) {
        s_cpy(out, "Hotspot-5G", 40);
        return;
    }
    if (blen <= max_base) {
        s_cpy(out, base, 40);
        pos = blen;
    } else {
        while (pos < max_base && base[pos]) {
            uint8_t b = (uint8_t)base[pos];
            size_t clen = 1;
            if ((b & 0x80) == 0) clen = 1;
            else if ((b & 0xE0) == 0xC0) clen = 2;
            else if ((b & 0xF0) == 0xE0) clen = 3;
            else if ((b & 0xF8) == 0xF0) clen = 4;
            if (pos + clen > max_base) break;
            for (size_t k = 0; k < clen; k++) out[pos + k] = base[pos + k];
            pos += clen;
        }
        out[pos] = '\0';
    }
    for (size_t k = 0; k < slen; k++) out[pos++] = suf[k];
    out[pos] = '\0';
}

static int apply_iface_ssid(const char *iface, const struct hs_config *cfg) {
    struct bss_info info;
    for (int tries = 0; tries < 40; tries++) {
        query_bss(iface, &info);
        if (!info.sock_present) return 0;
        if (info.enabled && info.freq > 0 && info.net_up) break;
        sleep_ms(200);
    }
    if (!info.enabled || info.freq <= 0 || !info.net_up) return 0;

    char base[40], pw[128], sae[128], desired[40];
    read_base_conf(iface, base, pw, sae);
    if (base[0] == '\0' && info.live_ssid[0] == '\0') {
        s_zero(pw, sizeof(pw)); s_zero(sae, sizeof(sae));
        return 0;
    }
    if (base[0] == '\0') s_cpy(base, info.live_ssid, sizeof(base));
    s_cpy(desired, base, sizeof(desired));

    if (info.freq >= 4900) {
        if (s_eq(cfg->mode, "split")) {
            if (cfg->ssid_5g[0]) s_cpy(desired, cfg->ssid_5g, sizeof(desired));
            else make_default_5g_ssid(base, desired);
        } else if (s_eq(cfg->mode, "5g") && cfg->ssid_5g[0]) {
            s_cpy(desired, cfg->ssid_5g, sizeof(desired));
        }
    } else if (info.freq >= 2400 && info.freq <= 2500) {
        if ((s_eq(cfg->mode, "split") || s_eq(cfg->mode, "2g")) && cfg->ssid_2g[0]) {
            s_cpy(desired, cfg->ssid_2g, sizeof(desired));
        }
    }

    if (s_eq(info.live_ssid, desired)) {
        s_zero(pw, sizeof(pw)); s_zero(sae, sizeof(sae));
        return 0;
    }

    char spath[96], cmd[256], rep[512];
    struct sbuf sb;
    sb_init_buf(&sb, spath, sizeof(spath));
    sb_puts(&sb, CTRL_DIR "/");
    sb_puts(&sb, iface);

    sb_init_buf(&sb, cmd, sizeof(cmd));
    sb_puts(&sb, "SET ssid ");
    sb_puts(&sb, desired);
    if (hostapd_cmd(spath, cmd, rep, sizeof(rep)) <= 0 || !s_starts(rep, "OK")) {
        s_zero(pw, sizeof(pw)); s_zero(sae, sizeof(sae));
        return -1;
    }

    int has_wpa = 0;
    if (pw[0]) {
        has_wpa = 1;
        sb_init_buf(&sb, cmd, sizeof(cmd));
        sb_puts(&sb, "SET wpa_passphrase ");
        sb_puts(&sb, pw);
        hostapd_cmd(spath, cmd, rep, sizeof(rep));
    }
    if (sae[0]) {
        has_wpa = 1;
        sb_init_buf(&sb, cmd, sizeof(cmd));
        sb_puts(&sb, "SET sae_password ");
        sb_puts(&sb, sae);
        hostapd_cmd(spath, cmd, rep, sizeof(rep));
    }
    s_zero(pw, sizeof(pw));
    s_zero(sae, sizeof(sae));
    s_zero(cmd, sizeof(cmd));

    if (has_wpa) hostapd_cmd(spath, "RELOAD_WPA_PSK", rep, sizeof(rep));
    hostapd_cmd(spath, "RELOAD_BSS", rep, sizeof(rep));
    return 1;
}

static int sync_all(const struct hs_config *cfg) {
    int dfd = (int)sc6(SYS_openat, AT_FDCWD, (long)CTRL_DIR, O_RDONLY | O_DIRECTORY, 0, 0, 0);
    if (dfd < 0) return 0;

    char dbuf[2048];
    int changed = 0;
    for (;;) {
        long n = sc6(SYS_getdents64, dfd, (long)dbuf, sizeof(dbuf), 0, 0, 0);
        if (n <= 0) break;
        long off = 0;
        while (off < n) {
            struct linux_dirent64 *d = (struct linux_dirent64 *)(dbuf + off);
            if (s_starts(d->d_name, "wlan") && !s_eq(d->d_name, "wlan0")) {
                if (apply_iface_ssid(d->d_name, cfg) > 0) changed++;
            }
            off += d->d_reclen;
        }
    }
    sc6(SYS_close, dfd, 0, 0, 0, 0, 0);
    return changed;
}

/* --- Subprocess helpers (safe /dev/null stdio + async double-fork) --- */

static char *const g_default_env[] = {
    "PATH=/product/bin:/apex/com.android.runtime/bin:/apex/com.android.art/bin:/system_ext/bin:/system/bin:/system/xbin:/odm/bin:/vendor/bin",
    NULL
};
static char **g_envp = NULL;
static char *const *cur_envp(void) { return g_envp ? g_envp : g_default_env; }

static int run_exec(int uid, char *const argv[]) {
    long pid = sc6(SYS_clone, SIGCHLD, 0, 0, 0, 0, 0);
    if (pid < 0) return -1;
    if (pid == 0) {
        int nfd = (int)sc6(SYS_openat, AT_FDCWD, (long)"/dev/null", O_RDWR, 0, 0, 0);
        if (nfd >= 0) {
            sc6(SYS_dup3, nfd, 0, 0, 0, 0, 0);
            sc6(SYS_dup3, nfd, 1, 0, 0, 0, 0);
            sc6(SYS_dup3, nfd, 2, 0, 0, 0, 0);
            if (nfd > 2) sc6(SYS_close, nfd, 0, 0, 0, 0, 0);
        }
        if (uid != 0) {
            sc6(SYS_setgid, uid, 0, 0, 0, 0, 0);
            sc6(SYS_setuid, uid, 0, 0, 0, 0, 0);
        }
        sc6(SYS_execve, (long)argv[0], (long)argv, (long)cur_envp(), 0, 0, 0);
        sc6(SYS_exit_group, 127, 0, 0, 0, 0, 0);
    }
    int st = 0;
    sc6(SYS_wait4, pid, (long)&st, 0, 0, 0, 0);
    return (st >> 8) & 0xff;
}

static void run_exec_bg(int uid, char *const argv[]) {
    long pid = sc6(SYS_clone, SIGCHLD, 0, 0, 0, 0, 0);
    if (pid < 0) return;
    if (pid == 0) {
        long gp = sc6(SYS_clone, SIGCHLD, 0, 0, 0, 0, 0);
        if (gp == 0) {
            sc6(SYS_setsid, 0, 0, 0, 0, 0, 0);
            int nfd = (int)sc6(SYS_openat, AT_FDCWD, (long)"/dev/null", O_RDWR, 0, 0, 0);
            if (nfd >= 0) {
                sc6(SYS_dup3, nfd, 0, 0, 0, 0, 0);
                sc6(SYS_dup3, nfd, 1, 0, 0, 0, 0);
                sc6(SYS_dup3, nfd, 2, 0, 0, 0, 0);
                if (nfd > 2) sc6(SYS_close, nfd, 0, 0, 0, 0, 0);
            }
            if (uid != 0) {
                sc6(SYS_setgid, uid, 0, 0, 0, 0, 0);
                sc6(SYS_setuid, uid, 0, 0, 0, 0, 0);
            }
            sc6(SYS_execve, (long)argv[0], (long)argv, (long)cur_envp(), 0, 0, 0);
            sc6(SYS_exit_group, 127, 0, 0, 0, 0, 0);
        }
        sc6(SYS_exit_group, 0, 0, 0, 0, 0, 0);
    }
    int st = 0;
    sc6(SYS_wait4, pid, (long)&st, 0, 0, 0, 0);
}

static int run_capture(char *const argv[], char *out, size_t max) {
    int fds[2];
    if (sc6(SYS_pipe2, (long)fds, O_CLOEXEC, 0, 0, 0, 0) < 0) return -1;
    long pid = sc6(SYS_clone, SIGCHLD, 0, 0, 0, 0, 0);
    if (pid < 0) {
        sc6(SYS_close, fds[0], 0, 0, 0, 0, 0);
        sc6(SYS_close, fds[1], 0, 0, 0, 0, 0);
        return -1;
    }
    if (pid == 0) {
        sc6(SYS_close, fds[0], 0, 0, 0, 0, 0);
        int nfd = (int)sc6(SYS_openat, AT_FDCWD, (long)"/dev/null", O_RDWR, 0, 0, 0);
        if (nfd >= 0) {
            sc6(SYS_dup3, nfd, 0, 0, 0, 0, 0);
            sc6(SYS_dup3, nfd, 2, 0, 0, 0, 0);
            if (nfd > 2) sc6(SYS_close, nfd, 0, 0, 0, 0, 0);
        }
        sc6(SYS_dup3, fds[1], 1, 0, 0, 0, 0);
        if (fds[1] > 2) sc6(SYS_close, fds[1], 0, 0, 0, 0, 0);
        sc6(SYS_execve, (long)argv[0], (long)argv, (long)cur_envp(), 0, 0, 0);
        sc6(SYS_exit_group, 127, 0, 0, 0, 0, 0);
    }
    sc6(SYS_close, fds[1], 0, 0, 0, 0, 0);
    size_t pos = 0;
    while (pos + 1 < max) {
        struct pollfd pfd = { fds[0], POLLIN, 0 };
        struct timespec ts = { 2, 0 };
        long pr = sc6(SYS_ppoll, (long)&pfd, 1, (long)&ts, 0, 0, 0);
        if (pr <= 0) break;
        long r = sc6(SYS_read, fds[0], (long)(out + pos), (long)(max - 1 - pos), 0, 0, 0);
        if (r <= 0) break;
        pos += (size_t)r;
    }
    sc6(SYS_close, fds[0], 0, 0, 0, 0, 0);
    int st = 0;
    sc6(SYS_wait4, pid, (long)&st, 0, 0, 0, 0);
    out[pos] = '\0';
    return (int)pos;
}

static void apply_overlays(const struct hs_config *cfg) {
    const char *timeout_val = cfg->keep_5g ? "2147483647" : "300000";
    const char *chg_val = cfg->keep_5g ? "true" : "false";
    const char *upgrade_val = (s_eq(cfg->mode, "5g") || s_eq(cfg->mode, "2g")) ? "false" : "true";

    char *a1[] = {"/system/bin/cmd", "wifi", "force-overlay-config-value", "integer",
                  "config_wifiFrameworkSoftApShutDownIdleInstanceInBridgedModeTimeoutMillisecond",
                  "enabled", (char *)timeout_val, NULL};
    char *a2[] = {"/system/bin/cmd", "wifi", "force-overlay-config-value", "bool",
                  "config_wifiFrameworkSoftApDisableBridgedModeShutdownIdleInstanceWhenCharging",
                  "enabled", (char *)chg_val, NULL};
    char *a3[] = {"/system/bin/cmd", "wifi", "force-overlay-config-value", "bool",
                  "config_wifiSoftapAutoAppendLowerBandsToBandConfigurationEnabled",
                  "enabled", "false", NULL};
    char *a4[] = {"/system/bin/cmd", "wifi", "force-overlay-config-value", "bool",
                  "config_wifiSoftapUpgradeTetheredTo2g5gBridgedIfBandsAreSubset",
                  "enabled", (char *)upgrade_val, NULL};

    run_exec(0, a1);
    run_exec(0, a2);
    run_exec(0, a3);
    run_exec(0, a4);

    if (s_eq(cfg->mode, "5g")) {
        char *ab[] = {"/system/bin/cmd", "wifi", "force-softap-band", "enabled", "5", NULL};
        run_exec(0, ab);
    } else if (s_eq(cfg->mode, "2g")) {
        char *ab[] = {"/system/bin/cmd", "wifi", "force-softap-band", "enabled", "2", NULL};
        run_exec(0, ab);
    } else {
        char *ab[] = {"/system/bin/cmd", "wifi", "force-softap-band", "disabled", NULL};
        run_exec(0, ab);
    }
}

static int hotspot_active(void) {
    if (file_exists("/sys/class/net/ap_br_wlan2/flags")) return 1;
    if (file_exists("/sys/class/net/wlan2/flags")) return 1;
    if (file_exists("/sys/class/net/wlan3/flags")) return 1;
    return 0;
}

static int start_hotspot(int expect_dual) {
    char *start_cmd[] = {
        "/system/bin/service", "call", "tethering", "4",
        "i32", "1", "i32", "48", "i32", "0", "i32", "0",
        "i32", "0", "i32", "0", "i32", "0", "i32", "0",
        "i32", "1", "i32", "0", "i32", "-1", "i32", "-1", "i32", "-1",
        "s16", "com.android.shell", "s16", "", "null", NULL
    };
    int rc = run_exec(2000, start_cmd);
    for (int i = 0; i < 35; i++) {
        int h2 = file_exists(CTRL_DIR "/wlan2");
        int h3 = file_exists(CTRL_DIR "/wlan3");
        if (expect_dual ? (h2 && h3) : (h2 || h3)) break;
        sleep_ms(200);
    }
    return rc;
}

static int restart_hotspot(int expect_dual) {
    if (hotspot_active()) {
        char *stop_cmd[] = {"/system/bin/cmd", "wifi", "stop-softap", NULL};
        run_exec(0, stop_cmd);
        for (int i = 0; i < 25; i++) {
            if (!hotspot_active() && !file_exists(CTRL_DIR "/wlan2")) break;
            sleep_ms(200);
        }
        sleep_ms(400);
    }
    return start_hotspot(expect_dual);
}

/* --- Qualcomm ABL devinfo off-mode-charge flag (identical to fastboot oem off-mode-charge 0/1) --- */

static int devinfo_open(int flags) {
    int fd = (int)sc6(SYS_openat, AT_FDCWD, (long)DEVINFO_PATH, flags, 0, 0, 0);
    if (fd < 0) fd = (int)sc6(SYS_openat, AT_FDCWD, (long)DEVINFO_PATH_ALT, flags, 0, 0, 0);
    return fd;
}

static int devinfo_magic_ok(const uint8_t *blk) {
    const char *magic = "ANDROID-BOOT!";
    for (int i = 0; i < 13; i++) {
        if (blk[i] != (uint8_t)magic[i]) return 0;
    }
    return 1;
}

static int devinfo_read_blk(int fd, uint8_t *blk, size_t sz) {
    size_t got = 0;
    while (got < sz) {
        long r = sc6(SYS_read, fd, (long)(blk + got), (long)(sz - got), 0, 0, 0);
        if (r <= 0) break;
        got += (size_t)r;
    }
    return (got == sz && devinfo_magic_ok(blk)) ? 0 : -1;
}

static void devinfo_get_autoboot(int *supported, int *autoboot_en) {
    uint8_t blk[4096];
    *supported = 0;
    *autoboot_en = 0;
    int fd = devinfo_open(O_RDONLY);
    if (fd < 0) return;
    if (devinfo_read_blk(fd, blk, sizeof(blk)) == 0) {
        *supported = 1;
        *autoboot_en = (blk[15] == 0) ? 1 : 0;
    }
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
}

static int devinfo_set_autoboot(int autoboot_en) {
    uint8_t blk[4096];
    uint8_t desired = autoboot_en ? 0 : 1;
    int fd = devinfo_open(O_RDWR);
    if (fd < 0) return -1;
    if (devinfo_read_blk(fd, blk, sizeof(blk)) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -2;
    }
    if (blk[15] == desired) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return 0;
    }
    blk[15] = desired;
    if (sc6(SYS_lseek, fd, 0, 0 /* SEEK_SET */, 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -3;
    }
    size_t sent = 0;
    while (sent < sizeof(blk)) {
        long w = sc6(SYS_write, fd, (long)(blk + sent), (long)(sizeof(blk) - sent), 0, 0, 0);
        if (w <= 0) break;
        sent += (size_t)w;
    }
    sc6(SYS_fsync, fd, 0, 0, 0, 0, 0);
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    if (sent != sizeof(blk)) return -4;

    int sup = 0, cur = 0;
    devinfo_get_autoboot(&sup, &cur);
    return (sup && cur == (autoboot_en ? 1 : 0)) ? 0 : -5;
}

/* --- Connected Client Scanner + Concurrent Non-Blocking RTSP (:554) Probe --- */

#define MAX_CLIENTS 32

struct client_info {
    char mac[20];
    char ip[20];
    uint32_t ip_net;
    char iface[16];
    char band[8];     /* "2.4G" or "5G" */
    char vendor[24];
    char tx_rate[16];
    int signal;
    int64_t rx_bytes;
    int64_t tx_bytes;
    int64_t connected_sec;
    int rtsp_open;
    int is_camera;
};

static const char *lookup_vendor(const char *mac) {
    static const char *const tplink[] = {
        "e4:fa:c4", "5c:a6:e6", "98:25:4a", "3c:52:a1", "1c:61:b4",
        "60:a4:b7", "a8:42:a1", "b0:be:76", "c0:06:c3", "e8:48:b8",
        "50:c7:bf", "b0:95:75", "78:8c:b5", "d8:47:32", "34:60:f9",
        "14:eb:b6", "c4:71:54", "18:d6:c7", "ac:84:c6", "9c:a2:f4",
        "00:5f:67", "30:de:4b", "6c:5a:b0", "d4:9e:05", NULL
    };
    for (int i = 0; tplink[i]; i++) {
        if (s_startsi(mac, tplink[i])) return "TP-Link / Tapo";
    }
    /* Locally administered bit (bit 1 of first octet) -> Randomized MAC */
    int a = hex_val(mac[0]);
    int b = hex_val(mac[1]);
    if (a >= 0 && b >= 0 && ((b & 0x2) != 0)) return "Private MAC";
    return "Wi-Fi Device";
}

static void parse_arp_for_clients(struct client_info *cl, int count) {
    char buf[8192];
    int n = read_file_all("/proc/net/arp", buf, sizeof(buf));
    if (n <= 0) return;

    size_t i = 0;
    while (buf[i] && buf[i] != '\n') i++;
    if (buf[i] == '\n') i++;

    while (buf[i]) {
        size_t ls = i;
        while (buf[i] && buf[i] != '\n') i++;
        size_t le = i;
        if (buf[i] == '\n') i++;
        buf[le] = '\0';

        /* Columns: IP HWtype Flags HWaddr Mask Device */
        const char *line = buf + ls;
        char cols[6][32];
        int c = 0;
        size_t p = 0;
        while (line[p] && c < 6) {
            while (line[p] == ' ' || line[p] == '\t') p++;
            if (!line[p]) break;
            size_t k = 0;
            while (line[p] && line[p] != ' ' && line[p] != '\t' && k + 1 < sizeof(cols[0])) {
                cols[c][k++] = line[p++];
            }
            cols[c][k] = '\0';
            while (line[p] && line[p] != ' ' && line[p] != '\t') p++;
            c++;
        }
        if (c >= 6 && s_eq(cols[5], "ap_br_wlan2")) {
            uint32_t ipn = 0;
            if (!parse_ipv4(cols[0], &ipn)) continue;
            int complete = !s_eq(cols[2], "0x0");
            for (int m = 0; m < count; m++) {
                if (s_eqi(cl[m].mac, cols[3])) {
                    if (cl[m].ip[0] == '\0' || complete) {
                        s_cpy(cl[m].ip, cols[0], sizeof(cl[m].ip));
                        cl[m].ip_net = ipn;
                    }
                }
            }
        }
    }
}

static void fallback_tethering_ips(struct client_info *cl, int count) {
    int missing = 0;
    for (int i = 0; i < count; i++) {
        if (cl[i].ip[0] == '\0') { missing = 1; break; }
    }
    if (!missing) return;

    struct sbuf dump;
    if (sb_init_mmap(&dump, 131072) < 0) return;
    char *argv[] = {"/system/bin/dumpsys", "tethering", NULL};
    run_capture(argv, dump.data, dump.cap);

    /* Look for "client: /192.0.2.10 (aa:bb:cc:dd:ee:ff)" */
    const char *p = dump.data;
    while ((p = s_find(p, "client: /")) != NULL) {
        p += 9;
        char ipbuf[20], macbuf[20];
        size_t k = 0;
        while (*p && *p != ' ' && *p != ',' && k + 1 < sizeof(ipbuf)) ipbuf[k++] = *p++;
        ipbuf[k] = '\0';
        while (*p == ' ') p++;
        if (*p == '(') {
            p++;
            k = 0;
            while (*p && *p != ')' && k + 1 < sizeof(macbuf)) macbuf[k++] = *p++;
            macbuf[k] = '\0';
            uint32_t ipn = 0;
            if (parse_ipv4(ipbuf, &ipn)) {
                for (int m = 0; m < count; m++) {
                    if (s_eqi(cl[m].mac, macbuf) && cl[m].ip[0] == '\0') {
                        s_cpy(cl[m].ip, ipbuf, sizeof(cl[m].ip));
                        cl[m].ip_net = ipn;
                    }
                }
            }
        }
    }
    sb_free(&dump);
}

static void collect_iface_stas(const char *iface, const char *band,
                               struct client_info *cl, int *count) {
    char spath[96], cmd[64], rep[4096], tmp[64];
    struct sbuf sb;
    sb_init_buf(&sb, spath, sizeof(spath));
    sb_puts(&sb, CTRL_DIR "/");
    sb_puts(&sb, iface);

    s_cpy(cmd, "STA-FIRST", sizeof(cmd));
    for (int iter = 0; iter < MAX_CLIENTS && *count < MAX_CLIENTS; iter++) {
        if (hostapd_cmd(spath, cmd, rep, sizeof(rep)) <= 0) break;
        if (s_starts(rep, "FAIL") || s_starts(rep, "UNKNOWN")) break;

        size_t ml = 0;
        char mac[20];
        while (rep[ml] && rep[ml] != '\n' && rep[ml] != '\r' && ml + 1 < sizeof(mac)) {
            mac[ml] = to_lower_c(rep[ml]);
            ml++;
        }
        mac[ml] = '\0';
        if (ml != 17 || mac[2] != ':') break;

        int dup = 0;
        for (int j = 0; j < *count; j++) {
            if (s_eqi(cl[j].mac, mac)) { dup = 1; break; }
        }
        if (dup) break;

        struct client_info *c = &cl[*count];
        s_zero(c, sizeof(*c));
        s_cpy(c->mac, mac, sizeof(c->mac));
        s_cpy(c->iface, iface, sizeof(c->iface));
        s_cpy(c->band, band, sizeof(c->band));
        s_cpy(c->vendor, lookup_vendor(mac), sizeof(c->vendor));
        if (kv_get(rep, "rx_bytes", tmp, sizeof(tmp))) c->rx_bytes = parse_i64(tmp);
        if (kv_get(rep, "tx_bytes", tmp, sizeof(tmp))) c->tx_bytes = parse_i64(tmp);
        if (kv_get(rep, "connected_time", tmp, sizeof(tmp))) c->connected_sec = parse_i64(tmp);
        if (kv_get(rep, "signal", tmp, sizeof(tmp))) c->signal = parse_int(tmp);
        if (kv_get(rep, "tx_rate_info", tmp, sizeof(tmp))) {
            int mbps = parse_int(tmp);
            if (mbps > 0) {
                struct sbuf rb;
                sb_init_buf(&rb, c->tx_rate, sizeof(c->tx_rate));
                sb_int(&rb, mbps);
                sb_puts(&rb, " Mbps");
            }
        }
        (*count)++;

        sb_init_buf(&sb, cmd, sizeof(cmd));
        sb_puts(&sb, "STA-NEXT ");
        sb_puts(&sb, mac);
    }
}

static void probe_rtsp_ports(struct client_info *cl, int count) {
    struct pollfd pfds[MAX_CLIENTS];
    int map[MAX_CLIENTS];
    int nfds = 0;

    for (int i = 0; i < count; i++) {
        cl[i].rtsp_open = 0;
        cl[i].is_camera = 0;
        if (cl[i].ip_net == 0) continue;
        int fd = (int)sc6(SYS_socket, AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC,
                          0, 0, 0, 0);
        if (fd < 0) continue;
        struct sockaddr_in sa;
        s_zero(&sa, sizeof(sa));
        sa.sin_family = AF_INET;
        sa.sin_port = HTONS(554);
        sa.sin_addr.s_addr = cl[i].ip_net;
        long rc = sc6(SYS_connect, fd, (long)&sa, sizeof(sa), 0, 0, 0);
        if (rc == 0) {
            cl[i].rtsp_open = 1;
            sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        } else if (rc == -EINPROGRESS || rc == -EAGAIN) {
            pfds[nfds].fd = fd;
            pfds[nfds].events = POLLOUT;
            pfds[nfds].revents = 0;
            map[nfds] = i;
            nfds++;
        } else {
            sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        }
    }

    int64_t deadline = mono_ms() + 400;
    while (nfds > 0) {
        int64_t rem = deadline - mono_ms();
        if (rem <= 0) break;
        struct timespec ts = { rem / 1000, (rem % 1000) * 1000000L };
        long r = sc6(SYS_ppoll, (long)pfds, nfds, (long)&ts, 0, 0, 0);
        if (r <= 0) break;
        for (int k = 0; k < nfds; ) {
            if (pfds[k].revents != 0) {
                int err = 0;
                uint32_t elen = sizeof(err);
                if ((pfds[k].revents & POLLOUT) &&
                    sc6(SYS_getsockopt, pfds[k].fd, SOL_SOCKET, SO_ERROR,
                        (long)&err, (long)&elen, 0) == 0 && err == 0) {
                    cl[map[k]].rtsp_open = 1;
                }
                sc6(SYS_close, pfds[k].fd, 0, 0, 0, 0, 0);
                pfds[k] = pfds[nfds - 1];
                map[k] = map[nfds - 1];
                nfds--;
            } else {
                k++;
            }
        }
    }
    for (int k = 0; k < nfds; k++) sc6(SYS_close, pfds[k].fd, 0, 0, 0, 0, 0);

    for (int i = 0; i < count; i++) {
        cl[i].is_camera = cl[i].rtsp_open;
    }
}

/* Cached client list so frequent UI polls don't probe port 554 repeatedly */
static struct client_info g_cached_cl[MAX_CLIENTS];
static int g_cached_count = 0;
static int64_t g_last_probe_ms = 0;

static void refresh_clients(struct client_info *out, int *out_count, int force_probe) {
    struct bss_info b2, b3;
    query_bss("wlan2", &b2);
    query_bss("wlan3", &b3);

    int n = 0;
    if (b2.enabled) {
        collect_iface_stas("wlan2", (b2.freq >= 4900) ? "5G" : "2.4G", out, &n);
    }
    if (b3.enabled) {
        collect_iface_stas("wlan3", (b3.freq >= 4900 || b3.freq == 0) ? "5G" : "2.4G", out, &n);
    }
    if (n > 0) {
        parse_arp_for_clients(out, n);
        fallback_tethering_ips(out, n);
    }

    int64_t now = mono_ms();
    int membership_changed = (n != g_cached_count);
    if (!membership_changed) {
        for (int i = 0; i < n; i++) {
            int matched = 0;
            for (int j = 0; j < g_cached_count; j++) {
                if (s_eqi(out[i].mac, g_cached_cl[j].mac) && out[i].ip_net == g_cached_cl[j].ip_net) {
                    out[i].rtsp_open = g_cached_cl[j].rtsp_open;
                    out[i].is_camera = g_cached_cl[j].is_camera;
                    matched = 1;
                    break;
                }
            }
            if (!matched) { membership_changed = 1; break; }
        }
    }

    if (force_probe || membership_changed || (n > 0 && (now - g_last_probe_ms) > 15000)) {
        probe_rtsp_ports(out, n);
        g_last_probe_ms = now;
        for (int i = 0; i < n; i++) g_cached_cl[i] = out[i];
        g_cached_count = n;
    }
    *out_count = n;
}

/* --- Portal NAT (192.168.43.1, 192.168.1.1, gateway_ip, router.lan) & Notification --- */

static int g_alias_1_1_active = 0;
static int g_alias_43_1_active = 0;
static uint32_t g_nat_br_ip = 0;
static int64_t g_last_nat_chk_ms = 0;
static char g_last_notified_ip[20] = "";
static char g_last_notified_cam[20] = "";
static char g_last_notified_mode[16] = "";
static char g_last_notified_s2[40] = "";
static char g_last_notified_s5[40] = "";
static int g_last_notified_up = 0;

static void ipt_run(char *const argv[]) { run_exec(0, argv); }

static int ipt_check(char *const argv[]) { return run_exec(0, argv) == 0; }

static const char *const g_portal_dns_hex[3] = {
    "|06|router|03|lan|00|",
    "|07|hotspot|03|lan|00|",
    "|02|hs|03|lan|00|"
};

static void teardown_portal_nat(void) {
    char *del_pre[] = {"/system/bin/iptables", "-t", "nat", "-D", "PREROUTING",
                       "-i", "ap_br_wlan2", "-j", "KDB_PORTAL", NULL};
    for (int i = 0; i < 4; i++) {
        if (run_exec(0, del_pre) != 0) break;
    }
    char *flush_k[] = {"/system/bin/iptables", "-t", "nat", "-F", "KDB_PORTAL", NULL};
    char *del_k[] = {"/system/bin/iptables", "-t", "nat", "-X", "KDB_PORTAL", NULL};
    ipt_run(flush_k);
    ipt_run(del_k);

    char *del_lo[] = {"/system/bin/iptables", "-t", "nat", "-D", "OUTPUT", "-j", "KDB_PORTAL_LO", NULL};
    for (int i = 0; i < 4; i++) {
        if (run_exec(0, del_lo) != 0) break;
    }
    char *fl_lo[] = {"/system/bin/iptables", "-t", "nat", "-F", "KDB_PORTAL_LO", NULL};
    char *dl_lo[] = {"/system/bin/iptables", "-t", "nat", "-X", "KDB_PORTAL_LO", NULL};
    ipt_run(fl_lo);
    ipt_run(dl_lo);

    char *del_in_lo[] = {"/system/bin/iptables", "-D", "INPUT", "-i", "lo",
                         "-p", "udp", "--dport", "8053", "-j", "ACCEPT", NULL};
    char *del_in_wan[] = {"/system/bin/iptables", "-D", "INPUT", "!", "-i", "ap_br_wlan2",
                          "-p", "udp", "--dport", "8053", "-j", "DROP", NULL};
    ipt_run(del_in_lo);
    ipt_run(del_in_wan);

    /* IPv6 TPROXY + filter cleanup */
    char *del_pre6[] = {"/system/bin/ip6tables", "-t", "mangle", "-D", "PREROUTING",
                        "-i", "ap_br_wlan2", "-j", "KDB_PORTAL6", NULL};
    for (int i = 0; i < 4; i++) {
        if (run_exec(0, del_pre6) != 0) break;
    }
    char *fl_k6[] = {"/system/bin/ip6tables", "-t", "mangle", "-F", "KDB_PORTAL6", NULL};
    char *dl_k6[] = {"/system/bin/ip6tables", "-t", "mangle", "-X", "KDB_PORTAL6", NULL};
    ipt_run(fl_k6);
    ipt_run(dl_k6);

    char *del_in6[] = {"/system/bin/ip6tables", "-D", "INPUT", "-j", "KDB_PORTAL6_F", NULL};
    for (int i = 0; i < 4; i++) {
        if (run_exec(0, del_in6) != 0) break;
    }
    char *fl_in6[] = {"/system/bin/ip6tables", "-F", "KDB_PORTAL6_F", NULL};
    char *dl_in6[] = {"/system/bin/ip6tables", "-X", "KDB_PORTAL6_F", NULL};
    ipt_run(fl_in6);
    ipt_run(dl_in6);

    char *del_out6[] = {"/system/bin/ip6tables", "-D", "OUTPUT", "-j", "KDB_PORTAL6_OUT", NULL};
    for (int i = 0; i < 4; i++) {
        if (run_exec(0, del_out6) != 0) break;
    }
    char *fl_out6[] = {"/system/bin/ip6tables", "-F", "KDB_PORTAL6_OUT", NULL};
    char *dl_out6[] = {"/system/bin/ip6tables", "-X", "KDB_PORTAL6_OUT", NULL};
    ipt_run(fl_out6);
    ipt_run(dl_out6);

    char *r_del[] = {"/system/bin/ip", "-6", "rule", "del", "pref", "100",
                     "fwmark", "0x200000/0x200000", "lookup", "100", NULL};
    char *rt_del[] = {"/system/bin/ip", "-6", "route", "del", "local", "::/0",
                      "dev", "lo", "table", "100", NULL};
    ipt_run(r_del);
    ipt_run(rt_del);

    g_alias_1_1_active = 0;
    g_alias_43_1_active = 0;
    g_nat_br_ip = 0;
}

static void setup_portal_nat(const struct hs_config *cfg) {
    if (!cfg->portal_en) {
        teardown_portal_nat();
        return;
    }
    uint32_t br_ip = 0, br_mask = 0;
    if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) < 0 || br_ip == 0) return;

    char gw_str[20];
    fmt_ipv4(br_ip, gw_str, sizeof(gw_str));

    char *new_k[] = {"/system/bin/iptables", "-t", "nat", "-N", "KDB_PORTAL", NULL};
    char *flush_k[] = {"/system/bin/iptables", "-t", "nat", "-F", "KDB_PORTAL", NULL};
    ipt_run(new_k);
    ipt_run(flush_k);

    /* Redirect gateway port 80 -> 8080 */
    char *r_gw[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL", "-i", "ap_br_wlan2",
                    "-d", gw_str, "-p", "tcp", "--dport", "80", "-j", "REDIRECT", "--to-ports", "8080", NULL};
    ipt_run(r_gw);

    /* Redirect 192.168.43.1 (ports 80 & 8080 -> 8080) unless upstream routes 192.168.43.0 */
    if (!has_upstream_subnet_hex("002BA8C0")) {
        char *r43_80[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL", "-i", "ap_br_wlan2",
                          "-d", "192.168.43.1", "-p", "tcp", "--dport", "80", "-j", "REDIRECT", "--to-ports", "8080", NULL};
        char *r43_8k[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL", "-i", "ap_br_wlan2",
                          "-d", "192.168.43.1", "-p", "tcp", "--dport", "8080", "-j", "REDIRECT", "--to-ports", "8080", NULL};
        ipt_run(r43_80);
        ipt_run(r43_8k);
        g_alias_43_1_active = 1;
    } else {
        g_alias_43_1_active = 0;
    }

    /* Redirect 192.168.1.1 ONLY if no upstream interface owns 192.168.1.0/24 */
    if (!has_upstream_subnet_hex("0001A8C0")) {
        char *r1_80[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL", "-i", "ap_br_wlan2",
                         "-d", "192.168.1.1", "-p", "tcp", "--dport", "80", "-j", "REDIRECT", "--to-ports", "8080", NULL};
        char *r1_8k[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL", "-i", "ap_br_wlan2",
                         "-d", "192.168.1.1", "-p", "tcp", "--dport", "8080", "-j", "REDIRECT", "--to-ports", "8080", NULL};
        ipt_run(r1_80);
        ipt_run(r1_8k);
        g_alias_1_1_active = 1;
    } else {
        g_alias_1_1_active = 0;
    }

    /* Local phone OUTPUT NAT so router.lan & gateway port 80 also work from browser on device itself */
    char *new_lo[] = {"/system/bin/iptables", "-t", "nat", "-N", "KDB_PORTAL_LO", NULL};
    char *fl_lo[] = {"/system/bin/iptables", "-t", "nat", "-F", "KDB_PORTAL_LO", NULL};
    ipt_run(new_lo);
    ipt_run(fl_lo);
    char *r_lo_http[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL_LO", "-d", gw_str,
                         "-p", "tcp", "--dport", "80", "-j", "REDIRECT", "--to-ports", "8080", NULL};
    ipt_run(r_lo_http);

    /* Selective DNS redirect ONLY for router.lan / hotspot.lan / hs.lan (IPv4 + IPv6 TPROXY) */
    char *rt_add[] = {"/system/bin/ip", "-6", "route", "replace", "local", "::/0",
                      "dev", "lo", "table", "100", NULL};
    char *ru_del[] = {"/system/bin/ip", "-6", "rule", "del", "pref", "100",
                      "fwmark", "0x200000/0x200000", "lookup", "100", NULL};
    char *ru_add[] = {"/system/bin/ip", "-6", "rule", "add", "pref", "100",
                      "fwmark", "0x200000/0x200000", "lookup", "100", NULL};
    ipt_run(rt_add);
    ipt_run(ru_del);
    ipt_run(ru_add);

    char *new_k6[] = {"/system/bin/ip6tables", "-t", "mangle", "-N", "KDB_PORTAL6", NULL};
    char *fl_k6[] = {"/system/bin/ip6tables", "-t", "mangle", "-F", "KDB_PORTAL6", NULL};
    ipt_run(new_k6);
    ipt_run(fl_k6);

    char *new_f6[] = {"/system/bin/ip6tables", "-N", "KDB_PORTAL6_F", NULL};
    char *fl_f6[] = {"/system/bin/ip6tables", "-F", "KDB_PORTAL6_F", NULL};
    ipt_run(new_f6);
    ipt_run(fl_f6);

    char *new_o6[] = {"/system/bin/ip6tables", "-N", "KDB_PORTAL6_OUT", NULL};
    char *fl_o6[] = {"/system/bin/ip6tables", "-F", "KDB_PORTAL6_OUT", NULL};
    ipt_run(new_o6);
    ipt_run(fl_o6);

    for (int i = 0; i < 3; i++) {
        char *pat = (char *)g_portal_dns_hex[i];
        char *dns4[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL", "-i", "ap_br_wlan2",
                        "-p", "udp", "--dport", "53", "-m", "string", "--algo", "bm", "--icase",
                        "--from", "12", "--to", "96", "--hex-string", pat,
                        "-j", "REDIRECT", "--to-ports", "8053", NULL};
        char *dns4_lo[] = {"/system/bin/iptables", "-t", "nat", "-A", "KDB_PORTAL_LO",
                           "-p", "udp", "--dport", "53", "-m", "string", "--algo", "bm", "--icase",
                           "--from", "12", "--to", "96", "--hex-string", pat,
                           "-j", "REDIRECT", "--to-ports", "8053", NULL};
        char *dns6[] = {"/system/bin/ip6tables", "-t", "mangle", "-A", "KDB_PORTAL6", "-i", "ap_br_wlan2",
                        "-p", "udp", "--dport", "53", "-m", "string", "--algo", "bm", "--icase",
                        "--from", "48", "--to", "120", "--hex-string", pat,
                        "-j", "TPROXY", "--on-port", "8054", "--tproxy-mark", "0x200000/0x200000", NULL};
        char *tcp6[] = {"/system/bin/ip6tables", "-A", "KDB_PORTAL6_F", "-i", "ap_br_wlan2",
                        "-p", "tcp", "--dport", "53", "-m", "string", "--algo", "bm", "--icase",
                        "--from", "52", "--to", "132", "--hex-string", pat,
                        "-j", "REJECT", "--reject-with", "tcp-reset", NULL};
        char *out6[] = {"/system/bin/ip6tables", "-A", "KDB_PORTAL6_OUT",
                        "-p", "udp", "--dport", "53", "-m", "string", "--algo", "bm", "--icase",
                        "--from", "48", "--to", "120", "--hex-string", pat,
                        "-j", "REJECT", "--reject-with", "icmp6-port-unreachable", NULL};
        ipt_run(dns4);
        ipt_run(dns4_lo);
        ipt_run(dns6);
        ipt_run(tcp6);
        ipt_run(out6);
    }

    char *acc_tproxy6[] = {"/system/bin/ip6tables", "-I", "KDB_PORTAL6_F", "1", "-i", "ap_br_wlan2",
                           "-m", "mark", "--mark", "0x200000/0x200000", "-j", "ACCEPT", NULL};
    char *drop_wan8054[] = {"/system/bin/ip6tables", "-A", "KDB_PORTAL6_F", "!", "-i", "ap_br_wlan2",
                            "-p", "udp", "--dport", "8054", "-j", "DROP", NULL};
    ipt_run(acc_tproxy6);
    ipt_run(drop_wan8054);

    char *chk_pre[] = {"/system/bin/iptables", "-t", "nat", "-C", "PREROUTING",
                       "-i", "ap_br_wlan2", "-j", "KDB_PORTAL", NULL};
    if (!ipt_check(chk_pre)) {
        char *ins_pre[] = {"/system/bin/iptables", "-t", "nat", "-I", "PREROUTING", "1",
                           "-i", "ap_br_wlan2", "-j", "KDB_PORTAL", NULL};
        ipt_run(ins_pre);
    }

    char *chk_lo[] = {"/system/bin/iptables", "-t", "nat", "-C", "OUTPUT", "-j", "KDB_PORTAL_LO", NULL};
    if (!ipt_check(chk_lo)) {
        char *ins_lo[] = {"/system/bin/iptables", "-t", "nat", "-I", "OUTPUT", "1", "-j", "KDB_PORTAL_LO", NULL};
        ipt_run(ins_lo);
    }

    char *chk_pre6[] = {"/system/bin/ip6tables", "-t", "mangle", "-C", "PREROUTING",
                        "-i", "ap_br_wlan2", "-j", "KDB_PORTAL6", NULL};
    if (!ipt_check(chk_pre6)) {
        char *ins_pre6[] = {"/system/bin/ip6tables", "-t", "mangle", "-I", "PREROUTING", "1",
                            "-i", "ap_br_wlan2", "-j", "KDB_PORTAL6", NULL};
        ipt_run(ins_pre6);
    }

    char *chk_f6[] = {"/system/bin/ip6tables", "-C", "INPUT", "-j", "KDB_PORTAL6_F", NULL};
    if (!ipt_check(chk_f6)) {
        char *ins_f6[] = {"/system/bin/ip6tables", "-I", "INPUT", "1", "-j", "KDB_PORTAL6_F", NULL};
        ipt_run(ins_f6);
    }

    char *chk_o6[] = {"/system/bin/ip6tables", "-C", "OUTPUT", "-j", "KDB_PORTAL6_OUT", NULL};
    if (!ipt_check(chk_o6)) {
        char *ins_o6[] = {"/system/bin/ip6tables", "-I", "OUTPUT", "1", "-j", "KDB_PORTAL6_OUT", NULL};
        ipt_run(ins_o6);
    }

    char *chk_in_t[] = {"/system/bin/iptables", "-C", "INPUT", "-i", "ap_br_wlan2",
                        "-p", "tcp", "--dport", "8080", "-j", "ACCEPT", NULL};
    if (!ipt_check(chk_in_t)) {
        char *ins_in_t[] = {"/system/bin/iptables", "-I", "INPUT", "1", "-i", "ap_br_wlan2",
                            "-p", "tcp", "--dport", "8080", "-j", "ACCEPT", NULL};
        ipt_run(ins_in_t);
    }
    char *chk_in_d[] = {"/system/bin/iptables", "-C", "INPUT", "-i", "ap_br_wlan2",
                        "-p", "udp", "--dport", "8053", "-j", "ACCEPT", NULL};
    if (!ipt_check(chk_in_d)) {
        char *ins_in_d[] = {"/system/bin/iptables", "-I", "INPUT", "1", "-i", "ap_br_wlan2",
                            "-p", "udp", "--dport", "8053", "-j", "ACCEPT", NULL};
        ipt_run(ins_in_d);
    }
    char *chk_in_wan[] = {"/system/bin/iptables", "-C", "INPUT", "!", "-i", "ap_br_wlan2",
                          "-p", "udp", "--dport", "8053", "-j", "DROP", NULL};
    if (!ipt_check(chk_in_wan)) {
        char *chk_in_lo[] = {"/system/bin/iptables", "-C", "INPUT", "-i", "lo",
                             "-p", "udp", "--dport", "8053", "-j", "ACCEPT", NULL};
        char *ins_in_wan[] = {"/system/bin/iptables", "-I", "INPUT", "1", "!", "-i", "ap_br_wlan2",
                              "-p", "udp", "--dport", "8053", "-j", "DROP", NULL};
        char *ins_in_lo[] = {"/system/bin/iptables", "-I", "INPUT", "1", "-i", "lo",
                             "-p", "udp", "--dport", "8053", "-j", "ACCEPT", NULL};
        ipt_run(ins_in_wan);
        if (!ipt_check(chk_in_lo)) ipt_run(ins_in_lo);
    }
    g_nat_br_ip = br_ip;
    g_last_nat_chk_ms = mono_ms();
}

static int portal_nat_intact(uint32_t expected_ip) {
    uint32_t br_ip = 0, br_mask = 0;
    if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) < 0 || br_ip == 0) return 0;
    if (br_ip != expected_ip) return 0;
    char *chk4[] = {"/system/bin/iptables", "-t", "nat", "-C", "PREROUTING",
                    "-i", "ap_br_wlan2", "-j", "KDB_PORTAL", NULL};
    char *chk6[] = {"/system/bin/ip6tables", "-t", "mangle", "-C", "PREROUTING",
                    "-i", "ap_br_wlan2", "-j", "KDB_PORTAL6", NULL};
    return ipt_check(chk4) && ipt_check(chk6);
}

static void pick_best_camera_ip(const struct client_info *cl, int n, char *cam_ip, size_t max) {
    cam_ip[0] = '\0';
    for (int i = 0; i < n; i++) {
        if (cl[i].is_camera && s_eq(cl[i].band, "2.4G") && cl[i].ip[0]) {
            s_cpy(cam_ip, cl[i].ip, max);
            return;
        }
    }
    for (int i = 0; i < n; i++) {
        if (cl[i].is_camera && cl[i].ip[0]) {
            s_cpy(cam_ip, cl[i].ip, max);
            return;
        }
    }
}

static void maybe_post_notification(const struct hs_config *cfg, int force) {
    if (!cfg->notify_en || !cfg->portal_en) return;
    uint32_t br_ip = 0, br_mask = 0;
    if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) < 0 || br_ip == 0) return;

    struct bss_info b2, b3;
    query_bss("wlan2", &b2);
    query_bss("wlan3", &b3);
    if (!b2.enabled && !b3.enabled) return;

    struct client_info cl[MAX_CLIENTS];
    int ncl = 0;
    refresh_clients(cl, &ncl, 1);

    char gw[20], cam_ip[20];
    fmt_ipv4(br_ip, gw, sizeof(gw));
    pick_best_camera_ip(cl, ncl, cam_ip, sizeof(cam_ip));

    if (!force && g_last_notified_up &&
        s_eq(g_last_notified_ip, gw) &&
        s_eq(g_last_notified_cam, cam_ip) &&
        s_eq(g_last_notified_mode, cfg->mode) &&
        s_eq(g_last_notified_s2, b2.live_ssid) &&
        s_eq(g_last_notified_s5, b3.live_ssid)) {
        return;
    }

    s_cpy(g_last_notified_ip, gw, sizeof(g_last_notified_ip));
    s_cpy(g_last_notified_cam, cam_ip, sizeof(g_last_notified_cam));
    s_cpy(g_last_notified_mode, cfg->mode, sizeof(g_last_notified_mode));
    s_cpy(g_last_notified_s2, b2.live_ssid, sizeof(g_last_notified_s2));
    s_cpy(g_last_notified_s5, b3.live_ssid, sizeof(g_last_notified_s5));
    g_last_notified_up = 1;

    char l1[96], l2[96], l3[112], l4[96], summary[96];
    struct sbuf sb;

    sb_init_buf(&sb, l1, sizeof(l1));
    if (g_alias_1_1_active) {
        sb_puts(&sb, "Router: http://192.168.1.1  |  http://192.168.43.1");
    } else {
        sb_puts(&sb, "Router: http://192.168.43.1  |  http://");
        sb_puts(&sb, gw);
    }

    sb_init_buf(&sb, l2, sizeof(l2));
    sb_puts(&sb, "Alias: http://router.lan  |  LAN: http://");
    sb_puts(&sb, gw);

    sb_init_buf(&sb, l3, sizeof(l3));
    if (b2.enabled && b3.enabled) {
        sb_puts(&sb, "2.4G: "); sb_puts(&sb, b2.live_ssid);
        sb_puts(&sb, "  |  5G: "); sb_puts(&sb, b3.live_ssid);
    } else if (b3.enabled) {
        sb_puts(&sb, "5G Only: "); sb_puts(&sb, b3.live_ssid);
    } else {
        sb_puts(&sb, "2.4G Only: "); sb_puts(&sb, b2.live_ssid);
    }

    sb_init_buf(&sb, l4, sizeof(l4));
    if (cam_ip[0]) {
        sb_puts(&sb, "Tapo C210: "); sb_puts(&sb, cam_ip); sb_puts(&sb, ":554 (RTSP)");
    } else {
        sb_puts(&sb, "Clients: "); sb_int(&sb, ncl); sb_puts(&sb, " connected");
    }

    sb_init_buf(&sb, summary, sizeof(summary));
    if (g_alias_1_1_active) sb_puts(&sb, "http://192.168.1.1 or http://router.lan");
    else { sb_puts(&sb, "http://192.168.43.1 or http://"); sb_puts(&sb, gw); }

    char *argv[] = {
        "/system/bin/cmd", "notification", "post",
        "-i", "@android:drawable/ic_menu_manage",
        "-S", "inbox",
        "--line", l1,
        "--line", l2,
        "--line", l3,
        "--line", l4,
        "-t", "Dual-Band Hotspot Router",
        "KDB_HOTSPOT_ROUTER",
        summary,
        NULL
    };
    run_exec_bg(2000, argv);
}

/* --- Status JSON builder --- */

static void print_bss_json_sb(struct sbuf *sb, const struct bss_info *b) {
    sb_putc(sb, '{');
    sb_puts(sb, "\"iface\":"); sb_jstr(sb, b->iface);
    sb_puts(sb, ",\"up\":"); sb_puts(sb, (b->net_up && b->enabled) ? "true" : "false");
    sb_puts(sb, ",\"sock\":"); sb_puts(sb, b->sock_present ? "true" : "false");
    sb_puts(sb, ",\"freq\":"); sb_int(sb, b->freq);
    sb_puts(sb, ",\"channel\":"); sb_int(sb, b->channel);
    sb_puts(sb, ",\"bw\":"); sb_int(sb, b->chwidth_mhz);
    sb_puts(sb, ",\"clients\":"); sb_int(sb, b->num_sta);
    sb_puts(sb, ",\"ssid\":"); sb_jstr(sb, b->live_ssid);
    sb_puts(sb, ",\"base_ssid\":"); sb_jstr(sb, b->base_ssid);
    sb_puts(sb, ",\"bssid\":"); sb_jstr(sb, b->bssid);
    sb_putc(sb, '}');
}

static void build_portal_urls_json(struct sbuf *sb, const char *gw_ip, const struct hs_config *cfg) {
    sb_putc(sb, '[');
    int first = 1;
    if (cfg->portal_en && gw_ip[0]) {
        if (g_alias_1_1_active) {
            sb_jstr(sb, "http://192.168.1.1");
            first = 0;
        }
        if (g_alias_43_1_active) {
            if (!first) sb_putc(sb, ',');
            sb_jstr(sb, "http://192.168.43.1");
            first = 0;
        }
        if (!first) sb_putc(sb, ',');
        sb_jstr(sb, "http://router.lan");
        sb_putc(sb, ',');
        char u[40];
        struct sbuf usb;
        sb_init_buf(&usb, u, sizeof(u));
        sb_puts(&usb, "http://");
        sb_puts(&usb, gw_ip);
        sb_jstr(sb, u);
    }
    sb_putc(sb, ']');
}

static int daemon_running(void) {
    char pbuf[32];
    int fd = (int)sc6(SYS_openat, AT_FDCWD, (long)PID_PATH, O_RDONLY, 0, 0, 0);
    if (fd < 0) return 0;
    if (sc6(SYS_flock, fd, LOCK_EX | LOCK_NB, 0, 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return 1;
    }
    sc6(SYS_flock, fd, LOCK_UN, 0, 0, 0, 0);
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    if (read_file_all(PID_PATH, pbuf, sizeof(pbuf)) > 0) {
        int pid = parse_int(pbuf);
        if (pid > 1 && sc6(SYS_kill, pid, 0, 0, 0, 0, 0) == 0) return 1;
    }
    return 0;
}

static void build_status_json(struct sbuf *sb, const struct hs_config *cfg,
                              int include_clients, int force_scan) {
    struct bss_info b2, b3;
    query_bss("wlan2", &b2);
    query_bss("wlan3", &b3);

    uint32_t br_ip = 0, br_mask = 0;
    char gw_ip[20] = "", netmask[20] = "";
    if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0) {
        fmt_ipv4(br_ip, gw_ip, sizeof(gw_ip));
        fmt_ipv4(br_mask, netmask, sizeof(netmask));
    }

    int di_sup = 0, di_auto = 0;
    devinfo_get_autoboot(&di_sup, &di_auto);

    sb_puts(sb, "{\"version\":\"v3.2\"");
    sb_puts(sb, ",\"mode\":"); sb_jstr(sb, cfg->mode);
    sb_puts(sb, ",\"ssid_2g\":"); sb_jstr(sb, cfg->ssid_2g);
    sb_puts(sb, ",\"ssid_5g\":"); sb_jstr(sb, cfg->ssid_5g);
    sb_puts(sb, ",\"keep_5g\":"); sb_puts(sb, cfg->keep_5g ? "true" : "false");
    sb_puts(sb, ",\"portal_en\":"); sb_puts(sb, cfg->portal_en ? "true" : "false");
    sb_puts(sb, ",\"notify_en\":"); sb_puts(sb, cfg->notify_en ? "true" : "false");
    sb_puts(sb, ",\"auto_hotspot\":"); sb_puts(sb, cfg->auto_hotspot ? "true" : "false");
    sb_puts(sb, ",\"charger_autoboot_supported\":"); sb_puts(sb, di_sup ? "true" : "false");
    sb_puts(sb, ",\"charger_autoboot\":"); sb_puts(sb, di_auto ? "true" : "false");
    sb_puts(sb, ",\"pin_enabled\":"); sb_puts(sb, cfg->portal_pin[0] ? "true" : "false");
    sb_puts(sb, ",\"bridge\":"); sb_puts(sb, file_exists("/sys/class/net/ap_br_wlan2/flags") ? "true" : "false");
    sb_puts(sb, ",\"active\":"); sb_puts(sb, hotspot_active() ? "true" : "false");
    sb_puts(sb, ",\"daemon\":"); sb_puts(sb, daemon_running() ? "true" : "false");
    sb_puts(sb, ",\"gateway_ip\":"); sb_jstr(sb, gw_ip);
    sb_puts(sb, ",\"netmask\":"); sb_jstr(sb, netmask);
    sb_puts(sb, ",\"portal_urls\":"); build_portal_urls_json(sb, gw_ip, cfg);

    sb_puts(sb, ",\"ifaces\":[");
    print_bss_json_sb(sb, &b2);
    sb_putc(sb, ',');
    print_bss_json_sb(sb, &b3);
    sb_putc(sb, ']');

    if (include_clients) {
        struct client_info cl[MAX_CLIENTS];
        int ncl = 0;
        refresh_clients(cl, &ncl, force_scan);
        char cam_ip[20];
        pick_best_camera_ip(cl, ncl, cam_ip, sizeof(cam_ip));
        sb_puts(sb, ",\"tapo_ip\":"); sb_jstr(sb, cam_ip);
        sb_puts(sb, ",\"clients\":[");
        for (int i = 0; i < ncl; i++) {
            if (i > 0) sb_putc(sb, ',');
            sb_putc(sb, '{');
            sb_puts(sb, "\"mac\":"); sb_jstr(sb, cl[i].mac);
            sb_puts(sb, ",\"ip\":"); sb_jstr(sb, cl[i].ip);
            sb_puts(sb, ",\"band\":"); sb_jstr(sb, cl[i].band);
            sb_puts(sb, ",\"iface\":"); sb_jstr(sb, cl[i].iface);
            sb_puts(sb, ",\"vendor\":"); sb_jstr(sb, cl[i].vendor);
            sb_puts(sb, ",\"tx_rate\":"); sb_jstr(sb, cl[i].tx_rate);
            sb_puts(sb, ",\"signal\":"); sb_int(sb, cl[i].signal);
            sb_puts(sb, ",\"rx_bytes\":"); sb_int(sb, cl[i].rx_bytes);
            sb_puts(sb, ",\"tx_bytes\":"); sb_int(sb, cl[i].tx_bytes);
            sb_puts(sb, ",\"connected_sec\":"); sb_int(sb, cl[i].connected_sec);
            sb_puts(sb, ",\"rtsp\":"); sb_puts(sb, cl[i].rtsp_open ? "true" : "false");
            sb_puts(sb, ",\"is_camera\":"); sb_puts(sb, cl[i].is_camera ? "true" : "false");
            sb_putc(sb, '}');
        }
        sb_putc(sb, ']');
    } else {
        sb_puts(sb, ",\"tapo_ip\":\"\",\"clients\":[]");
    }
    sb_puts(sb, "}\n");
}

static void cmd_status_json(int force_scan) {
    struct hs_config cfg;
    load_config(&cfg);
    /* Reflect active NAT aliases in standalone CLI calls */
    uint32_t br_ip = 0, br_mask = 0;
    if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0 && cfg.portal_en) {
        g_alias_43_1_active = !has_upstream_subnet_hex("002BA8C0");
        g_alias_1_1_active = !has_upstream_subnet_hex("0001A8C0");
    }
    struct sbuf sb;
    if (sb_init_mmap(&sb, 65536) < 0) return;
    build_status_json(&sb, &cfg, 1, force_scan);
    w_fd(1, sb.data, sb.len);
    sb_free(&sb);
}

/* --- Minimal RFC-1035 UDP DNS responder (IPv4 + IPv6 TPROXY) for router.lan / hotspot.lan / hs.lan --- */

static int build_dns_reply(const uint8_t *buf, long n, uint32_t br_ip, uint8_t *resp, size_t resp_cap, long *out_len) {
    if (n < 17 || n > 512) return 0;
    if ((buf[2] & 0x80) != 0) return 0; /* Ignore non-queries */
    uint16_t qdcount = (uint16_t)((buf[4] << 8) | buf[5]);
    if (qdcount == 0) return 0;

    char qname[64];
    size_t qpos = 0;
    long pos = 12;
    while (pos < n) {
        uint8_t llen = buf[pos++];
        if (llen == 0) break;
        if (llen > 63 || pos + llen >= n) return 0;
        if (qpos > 0 && qpos + 1 < sizeof(qname)) qname[qpos++] = '.';
        for (uint8_t k = 0; k < llen && qpos + 1 < sizeof(qname); k++) {
            qname[qpos++] = to_lower_c((char)buf[pos + k]);
        }
        pos += llen;
    }
    qname[qpos] = '\0';
    if (pos + 4 > n) return 0;
    uint16_t qtype = (uint16_t)((buf[pos] << 8) | buf[pos + 1]);
    uint16_t qclass = (uint16_t)((buf[pos + 2] << 8) | buf[pos + 3]);
    long qend = pos + 4;

    if (qclass != 1) return 0;
    if (!s_eq(qname, "router.lan") && !s_eq(qname, "hotspot.lan") && !s_eq(qname, "hs.lan")) {
        return 0;
    }
    if ((size_t)qend > resp_cap) return 0;

    memcpy(resp, buf, (size_t)qend);
    resp[2] = (uint8_t)(0x84 | (buf[2] & 0x01)); /* QR=1, AA=1, copy RD */
    resp[3] = 0x80;                              /* RA=1, RCODE=0 (NOERROR) */
    resp[4] = 0; resp[5] = 1;                    /* QDCOUNT = 1 */
    resp[8] = 0; resp[9] = 0;                    /* NSCOUNT = 0 */
    resp[10] = 0; resp[11] = 0;                  /* ARCOUNT = 0 */

    long rlen = qend;
    if (qtype == 1) { /* A record */
        resp[6] = 0; resp[7] = 1; /* ANCOUNT = 1 */
        uint8_t ans[16] = {
            0xC0, 0x0C,             /* Name pointer to offset 12 */
            0x00, 0x01,             /* Type A */
            0x00, 0x01,             /* Class IN */
            0x00, 0x00, 0x00, 0x05, /* TTL 5 sec */
            0x00, 0x04,             /* RDLENGTH 4 */
            0, 0, 0, 0
        };
        memcpy(ans + 12, &br_ip, 4);
        if ((size_t)(rlen + 16) <= resp_cap) {
            memcpy(resp + rlen, ans, 16);
            rlen += 16;
        }
    } else {
        /* AAAA / HTTPS / SVCB -> valid NOERROR empty answer */
        resp[6] = 0; resp[7] = 0;
    }
    *out_len = rlen;
    return 1;
}

static int is_local_ipv4(uint32_t ip_be) {
    int fd = (int)sc6(SYS_socket, AF_INET, SOCK_DGRAM | SOCK_CLOEXEC, 0, 0, 0, 0);
    if (fd < 0) return 0;
    struct sockaddr_in sa;
    s_zero(&sa, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = ip_be;
    long rc = sc6(SYS_bind, fd, (long)&sa, sizeof(sa), 0, 0, 0);
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    return rc == 0;
}

static void handle_dns_udp(int dns_fd) {
    uint8_t buf[512];
    struct sockaddr_in peer;
    uint32_t plen = sizeof(peer);
    long n = sc6(SYS_recvfrom, dns_fd, (long)buf, sizeof(buf), 0, (long)&peer, (long)&plen);
    if (n < 17 || n > 512) return;

    uint32_t br_ip = 0, br_mask = 0;
    if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) < 0 || br_ip == 0) return;
    if ((peer.sin_addr.s_addr & br_mask) != (br_ip & br_mask) &&
        peer.sin_addr.s_addr != HTONL(0x7F000001U) &&
        !is_local_ipv4(peer.sin_addr.s_addr)) {
        return;
    }

    uint8_t resp[512];
    long rlen = 0;
    if (!build_dns_reply(buf, n, br_ip, resp, sizeof(resp), &rlen)) return;
    sc6(SYS_sendto, dns_fd, (long)resp, rlen, MSG_NOSIGNAL, (long)&peer, (long)plen);
}

static size_t cmsg_align8(size_t v) { return (v + 7UL) & ~7UL; }

static void handle_dns_udp6(int dns6_fd, int raw6_fd) {
    uint8_t buf[512], cbuf[256];
    struct sockaddr_in6 peer;
    struct iovec iov = { buf, sizeof(buf) };
    struct msghdr msg;
    s_zero(&msg, sizeof(msg));
    s_zero(&peer, sizeof(peer));
    s_zero(cbuf, sizeof(cbuf));
    msg.msg_name = &peer;
    msg.msg_namelen = sizeof(peer);
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_control = cbuf;
    msg.msg_controllen = sizeof(cbuf);

    long n = sc6(SYS_recvmsg, dns6_fd, (long)&msg, 0, 0, 0, 0);
    if (n < 17 || n > 512 || raw6_fd < 0) return;

    int br_if = get_iface_ifindex("ap_br_wlan2");
    uint32_t br_ip = 0, br_mask = 0;
    if (br_if <= 0 || get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) < 0 || br_ip == 0) return;

    struct sockaddr_in6 origdst;
    struct in6_pktinfo rx_pi;
    int has_orig = 0, has_pi = 0;
    s_zero(&origdst, sizeof(origdst));
    s_zero(&rx_pi, sizeof(rx_pi));

    size_t off = 0;
    while (off + sizeof(struct cmsghdr) <= msg.msg_controllen) {
        struct cmsghdr *cm = (struct cmsghdr *)(cbuf + off);
        if (cm->cmsg_len < sizeof(struct cmsghdr) || off + cm->cmsg_len > msg.msg_controllen) break;
        const uint8_t *data = cbuf + off + sizeof(struct cmsghdr);
        size_t dlen = cm->cmsg_len - sizeof(struct cmsghdr);
        if (cm->cmsg_level == SOL_IPV6 && cm->cmsg_type == IPV6_ORIGDSTADDR && dlen >= sizeof(origdst)) {
            memcpy(&origdst, data, sizeof(origdst));
            has_orig = 1;
        } else if (cm->cmsg_level == SOL_IPV6 && cm->cmsg_type == IPV6_PKTINFO && dlen >= sizeof(rx_pi)) {
            memcpy(&rx_pi, data, sizeof(rx_pi));
            has_pi = 1;
        }
        off += cmsg_align8(cm->cmsg_len);
    }

    /* Enforce bridge interface isolation strictly so WAN packets are never answered */
    int rx_if = has_pi ? rx_pi.ipi6_ifindex : (int)peer.sin6_scope_id;
    if (rx_if != br_if) return;

    uint8_t resp[512];
    long rlen = 0;
    if (!build_dns_reply(buf, n, br_ip, resp, sizeof(resp), &rlen)) return;

    uint16_t src_port_be = has_orig ? origdst.sin6_port : HTONS(53);
    struct in6_addr src_addr = has_orig ? origdst.sin6_addr : rx_pi.ipi6_addr;
    uint16_t udp_len_be = HTONS((uint16_t)(8 + rlen));
    uint8_t uhdr[8] = {
        (uint8_t)(src_port_be & 0xff), (uint8_t)(src_port_be >> 8),
        (uint8_t)(peer.sin6_port & 0xff), (uint8_t)(peer.sin6_port >> 8),
        (uint8_t)(udp_len_be & 0xff), (uint8_t)(udp_len_be >> 8),
        0, 0
    };

    struct sockaddr_in6 dst;
    s_zero(&dst, sizeof(dst));
    dst.sin6_family = AF_INET6;
    dst.sin6_port = 0; /* IPPROTO_UDP carried by socket proto */
    dst.sin6_addr = peer.sin6_addr;
    dst.sin6_scope_id = (uint32_t)br_if;

    uint8_t out_cbuf[64];
    s_zero(out_cbuf, sizeof(out_cbuf));
    struct cmsghdr *ocm = (struct cmsghdr *)out_cbuf;
    ocm->cmsg_len = sizeof(struct cmsghdr) + sizeof(struct in6_pktinfo);
    ocm->cmsg_level = SOL_IPV6;
    ocm->cmsg_type = IPV6_PKTINFO;
    struct in6_pktinfo *opi = (struct in6_pktinfo *)(out_cbuf + sizeof(struct cmsghdr));
    opi->ipi6_addr = src_addr;
    opi->ipi6_ifindex = br_if;

    struct iovec siov[2] = { { uhdr, sizeof(uhdr) }, { resp, (size_t)rlen } };
    struct msghdr smsg;
    s_zero(&smsg, sizeof(smsg));
    smsg.msg_name = &dst;
    smsg.msg_namelen = sizeof(dst);
    smsg.msg_iov = siov;
    smsg.msg_iovlen = 2;
    smsg.msg_control = out_cbuf;
    smsg.msg_controllen = cmsg_align8(ocm->cmsg_len);
    sc6(SYS_sendmsg, raw6_fd, (long)&smsg, MSG_NOSIGNAL, 0, 0, 0);
}

/* --- HTTP Portal Auth Sessions & Helpers --- */

#define MAX_SESS 16
#define MAX_HTTP_CONNS 16
#define HTTP_READ 1
#define HTTP_WRITE 2

struct sess_entry {
    char token[33];
    int64_t exp_ms;
};

static struct sess_entry g_sess[MAX_SESS];
static int g_login_fails = 0;
static int64_t g_login_lock_until_ms = 0;
static int64_t g_self_save_ms = 0;

static void make_random_hex(char *out, size_t nbytes) {
    uint8_t rnd[16];
    const char *hx = "0123456789abcdef";
    if (nbytes > sizeof(rnd)) nbytes = sizeof(rnd);
    sc6(SYS_getrandom, (long)rnd, (long)nbytes, 0, 0, 0, 0);
    for (size_t i = 0; i < nbytes; i++) {
        out[i * 2] = hx[(rnd[i] >> 4) & 0xf];
        out[i * 2 + 1] = hx[rnd[i] & 0xf];
    }
    out[nbytes * 2] = '\0';
}

static int ct_eq(const char *a, const char *b) {
    size_t la = s_len(a), lb = s_len(b);
    uint8_t diff = (la != lb) ? 1 : 0;
    size_t lim = la < lb ? la : lb;
    for (size_t i = 0; i < lim; i++) diff |= (uint8_t)(a[i] ^ b[i]);
    return diff == 0;
}

static int extract_cookie_token(const char *hdrs, char *tok, size_t max) {
    tok[0] = '\0';
    const char *p = hdrs;
    while (*p) {
        const char *ls = p;
        while (*p && *p != '\n') p++;
        if (s_startsi(ls, "Cookie:")) {
            const char *c = s_find(ls, "kdb_sess=");
            if (c && c < p) {
                c += 9;
                size_t k = 0;
                while (c < p && *c != ';' && *c != '\r' && *c != ' ' && k + 1 < max) {
                    tok[k++] = *c++;
                }
                tok[k] = '\0';
                return k > 0;
            }
        }
        if (*p == '\n') p++;
    }
    return 0;
}

static int check_auth(const char *hdrs, const struct hs_config *cfg) {
    if (cfg->portal_pin[0] == '\0') return 1;
    char tok[40];
    if (!extract_cookie_token(hdrs, tok, sizeof(tok))) return 0;
    int64_t now = mono_ms();
    for (int i = 0; i < MAX_SESS; i++) {
        if (g_sess[i].token[0] && g_sess[i].exp_ms > now && ct_eq(g_sess[i].token, tok)) {
            return 1;
        }
    }
    return 0;
}

static void create_session(char *tok_out) {
    make_random_hex(tok_out, 16);
    int64_t now = mono_ms();
    int slot = 0;
    int64_t oldest = g_sess[0].exp_ms;
    for (int i = 0; i < MAX_SESS; i++) {
        if (g_sess[i].token[0] == '\0' || g_sess[i].exp_ms <= now) {
            slot = i;
            break;
        }
        if (g_sess[i].exp_ms < oldest) {
            oldest = g_sess[i].exp_ms;
            slot = i;
        }
    }
    s_cpy(g_sess[slot].token, tok_out, sizeof(g_sess[slot].token));
    g_sess[slot].exp_ms = now + 12LL * 3600 * 1000;
}

static void revoke_session(const char *hdrs) {
    char tok[40];
    if (!extract_cookie_token(hdrs, tok, sizeof(tok))) return;
    for (int i = 0; i < MAX_SESS; i++) {
        if (ct_eq(g_sess[i].token, tok)) g_sess[i].token[0] = '\0';
    }
}

/* Minimal JSON key-value parser for small POST bodies (string, bool) */
static int json_get_str(const char *json, const char *key, char *out, size_t max) {
    char pat[48];
    struct sbuf sb;
    sb_init_buf(&sb, pat, sizeof(pat));
    sb_putc(&sb, '"'); sb_puts(&sb, key); sb_putc(&sb, '"');
    const char *p = s_find(json, pat);
    if (!p) return 0;
    p += s_len(pat);
    while (*p == ' ' || *p == '\t' || *p == ':') p++;
    if (*p != '"') return 0;
    p++;
    size_t k = 0;
    while (*p && *p != '"') {
        if (*p == '\\' && p[1]) {
            p++;
            char c = *p++;
            if (c == 'n') c = '\n';
            else if (c == 'r') c = '\r';
            else if (c == 't') c = '\t';
            else if (c == 'u' && p[0] && p[1] && p[2] && p[3]) {
                /* Basic ASCII BMP \u00XX decode */
                int d0 = hex_val(p[0]), d1 = hex_val(p[1]), d2 = hex_val(p[2]), d3 = hex_val(p[3]);
                p += 4;
                if (d0 == 0 && d1 == 0 && d2 >= 0 && d3 >= 0) c = (char)((d2 << 4) | d3);
                else continue;
            }
            if (k + 1 < max) out[k++] = c;
        } else {
            if (k + 1 < max) out[k++] = *p;
            p++;
        }
    }
    out[k] = '\0';
    return 1;
}

static int json_get_bool(const char *json, const char *key, int defval) {
    char pat[48];
    struct sbuf sb;
    sb_init_buf(&sb, pat, sizeof(pat));
    sb_putc(&sb, '"'); sb_puts(&sb, key); sb_putc(&sb, '"');
    const char *p = s_find(json, pat);
    if (!p) return defval;
    p += s_len(pat);
    while (*p == ' ' || *p == '\t' || *p == ':') p++;
    if (s_starts(p, "true") || *p == '1') return 1;
    if (s_starts(p, "false") || *p == '0') return 0;
    return defval;
}

/* --- Non-Blocking Multiplexed HTTP Server --- */

struct http_conn {
    int fd;
    int state;
    int64_t last_ms;
    char inbuf[8192];
    size_t in_len;
    struct sbuf out;
    size_t out_off;
};

static struct http_conn g_conns[MAX_HTTP_CONNS];

static void init_http_conns(void) {
    for (int i = 0; i < MAX_HTTP_CONNS; i++) {
        s_zero(&g_conns[i], sizeof(g_conns[i]));
        g_conns[i].fd = -1;
    }
}

static void close_http_conn(struct http_conn *c) {
    if (c->fd >= 0) sc6(SYS_close, c->fd, 0, 0, 0, 0, 0);
    sb_free(&c->out);
    s_zero(c, sizeof(*c));
    c->fd = -1;
}

static void set_http_resp(struct http_conn *c, const char *status, const char *ctype,
                          const char *extra_hdr, const char *body, size_t body_len) {
    size_t cap = body_len + 1024;
    if (cap < 4096) cap = 4096;
    if (sb_init_mmap(&c->out, cap) < 0) {
        close_http_conn(c);
        return;
    }
    sb_puts(&c->out, "HTTP/1.1 "); sb_puts(&c->out, status); sb_puts(&c->out, "\r\n");
    sb_puts(&c->out, "Content-Type: "); sb_puts(&c->out, ctype); sb_puts(&c->out, "\r\n");
    sb_puts(&c->out, "Content-Length: "); sb_int(&c->out, (int64_t)body_len); sb_puts(&c->out, "\r\n");
    sb_puts(&c->out, "Cache-Control: no-store\r\n");
    sb_puts(&c->out, "Connection: close\r\n");
    if (extra_hdr && extra_hdr[0]) sb_puts(&c->out, extra_hdr);
    sb_puts(&c->out, "\r\n");
    if (body && body_len > 0) sb_putn(&c->out, body, body_len);
    c->state = HTTP_WRITE;
    c->out_off = 0;
}

static void handle_http_request(struct http_conn *c, struct hs_config *cfg, int *cfg_dirty_out) {
    c->inbuf[c->in_len] = '\0';
    const char *hdr_end = s_find(c->inbuf, "\r\n\r\n");
    size_t body_off = hdr_end ? (size_t)(hdr_end - c->inbuf + 4) : c->in_len;
    const char *body = c->inbuf + body_off;

    /* Parse METHOD /PATH */
    char method[12], path[128];
    size_t p = 0, k = 0;
    while (p < body_off && c->inbuf[p] != ' ' && k + 1 < sizeof(method)) method[k++] = c->inbuf[p++];
    method[k] = '\0';
    while (p < body_off && c->inbuf[p] == ' ') p++;
    k = 0;
    while (p < body_off && c->inbuf[p] != ' ' && c->inbuf[p] != '?' && c->inbuf[p] != '\r' && k + 1 < sizeof(path)) {
        path[k++] = c->inbuf[p++];
    }
    path[k] = '\0';

    if (s_eq(path, "/favicon.ico")) {
        set_http_resp(c, "204 No Content", "image/x-icon", NULL, NULL, 0);
        return;
    }

    if (s_eq(method, "GET") && (s_eq(path, "/") || s_eq(path, "/index.html"))) {
        struct sbuf html;
        if (sb_init_mmap(&html, 131072) < 0) {
            set_http_resp(c, "500 Internal Server Error", "text/plain", NULL, "OOM", 3);
            return;
        }
        int n = read_file_all(WEB_HTML_PATH, html.data, html.cap);
        if (n <= 0) {
            sb_free(&html);
            set_http_resp(c, "404 Not Found", "text/plain", NULL, "UI missing", 10);
            return;
        }
        set_http_resp(c, "200 OK", "text/html; charset=utf-8", NULL, html.data, (size_t)n);
        sb_free(&html);
        return;
    }

    if (s_eq(method, "POST") && s_eq(path, "/api/login")) {
        int64_t now = mono_ms();
        if (now < g_login_lock_until_ms) {
            const char *msg = "{\"ok\":false,\"error\":\"Too many attempts; wait 15s\"}\n";
            set_http_resp(c, "429 Too Many Requests", "application/json", NULL, msg, s_len(msg));
            return;
        }
        char pin[40] = "";
        json_get_str(body, "pin", pin, sizeof(pin));
        if (cfg->portal_pin[0] == '\0' || ct_eq(pin, cfg->portal_pin)) {
            g_login_fails = 0;
            char tok[40], hdr[128];
            create_session(tok);
            struct sbuf hsb;
            sb_init_buf(&hsb, hdr, sizeof(hdr));
            sb_puts(&hsb, "Set-Cookie: kdb_sess=");
            sb_puts(&hsb, tok);
            sb_puts(&hsb, "; Path=/; HttpOnly; SameSite=Lax\r\n");
            const char *msg = "{\"ok\":true}\n";
            set_http_resp(c, "200 OK", "application/json", hdr, msg, s_len(msg));
        } else {
            g_login_fails++;
            if (g_login_fails >= 5) {
                g_login_lock_until_ms = now + 15000;
                g_login_fails = 0;
            }
            const char *msg = "{\"ok\":false,\"error\":\"Incorrect PIN\"}\n";
            set_http_resp(c, "401 Unauthorized", "application/json", NULL, msg, s_len(msg));
        }
        s_zero(pin, sizeof(pin));
        return;
    }

    if (s_eq(method, "POST") && s_eq(path, "/api/logout")) {
        revoke_session(c->inbuf);
        const char *hdr = "Set-Cookie: kdb_sess=; Path=/; Max-Age=0; HttpOnly\r\n";
        const char *msg = "{\"ok\":true}\n";
        set_http_resp(c, "200 OK", "application/json", hdr, msg, s_len(msg));
        return;
    }

    int authed = check_auth(c->inbuf, cfg);

    if (s_eq(method, "GET") && s_eq(path, "/api/status")) {
        if (!authed) {
            uint32_t br_ip = 0, br_mask = 0;
            char gw[20] = "";
            if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0) {
                fmt_ipv4(br_ip, gw, sizeof(gw));
            }
            char locked_json[256];
            struct sbuf lsb;
            sb_init_buf(&lsb, locked_json, sizeof(locked_json));
            sb_puts(&lsb, "{\"version\":\"v3.2\",\"locked\":true,\"pin_enabled\":true,\"gateway_ip\":");
            sb_jstr(&lsb, gw);
            sb_puts(&lsb, "}\n");
            set_http_resp(c, "200 OK", "application/json", NULL, lsb.data, lsb.len);
            return;
        }
        struct sbuf js;
        if (sb_init_mmap(&js, 65536) < 0) {
            set_http_resp(c, "500 Internal Server Error", "text/plain", NULL, "OOM", 3);
            return;
        }
        build_status_json(&js, cfg, 1, 0);
        set_http_resp(c, "200 OK", "application/json", NULL, js.data, js.len);
        sb_free(&js);
        return;
    }

    if (!authed) {
        const char *msg = "{\"ok\":false,\"locked\":true,\"error\":\"Authentication required\"}\n";
        set_http_resp(c, "401 Unauthorized", "application/json", NULL, msg, s_len(msg));
        return;
    }

    if (s_eq(method, "POST") && s_eq(path, "/api/scan")) {
        struct sbuf js;
        if (sb_init_mmap(&js, 65536) < 0) {
            set_http_resp(c, "500 Internal Server Error", "text/plain", NULL, "OOM", 3);
            return;
        }
        build_status_json(&js, cfg, 1, 1);
        set_http_resp(c, "200 OK", "application/json", NULL, js.data, js.len);
        sb_free(&js);
        return;
    }

    if (s_eq(method, "POST") && s_eq(path, "/api/apply")) {
        char m[16] = "", s2[40] = "", s5[40] = "", pin_act[16] = "", new_pin[40] = "";
        int prev_keep5g = cfg->keep_5g;
        char prev_mode[16];
        s_cpy(prev_mode, cfg->mode, sizeof(prev_mode));

        if (json_get_str(body, "mode", m, sizeof(m))) {
            if (s_eq(m, "split") || s_eq(m, "dual") || s_eq(m, "5g") || s_eq(m, "2g")) {
                s_cpy(cfg->mode, m, sizeof(cfg->mode));
            }
        }
        if (json_get_str(body, "ssid_2g", s2, sizeof(s2))) {
            s_cpy(cfg->ssid_2g, s2, sizeof(cfg->ssid_2g));
            sanitize_ssid(cfg->ssid_2g);
        }
        if (json_get_str(body, "ssid_5g", s5, sizeof(s5))) {
            s_cpy(cfg->ssid_5g, s5, sizeof(cfg->ssid_5g));
            sanitize_ssid(cfg->ssid_5g);
        }
        cfg->keep_5g = json_get_bool(body, "keep_5g", cfg->keep_5g);
        cfg->portal_en = json_get_bool(body, "portal_en", cfg->portal_en);
        cfg->notify_en = json_get_bool(body, "notify_en", cfg->notify_en);
        cfg->auto_hotspot = json_get_bool(body, "auto_hotspot", cfg->auto_hotspot);

        int req_autoboot = json_get_bool(body, "charger_autoboot", -1);
        if (req_autoboot == 0 || req_autoboot == 1) {
            devinfo_set_autoboot(req_autoboot);
        }

        if (json_get_str(body, "pin_action", pin_act, sizeof(pin_act))) {
            if (s_eq(pin_act, "clear")) {
                cfg->portal_pin[0] = '\0';
            } else if (s_eq(pin_act, "set") && json_get_str(body, "portal_pin", new_pin, sizeof(new_pin))) {
                sanitize_pin(new_pin);
                if (new_pin[0]) s_cpy(cfg->portal_pin, new_pin, sizeof(cfg->portal_pin));
            }
        }
        s_zero(new_pin, sizeof(new_pin));

        int do_restart = json_get_bool(body, "restart", 0);
        save_config(cfg);
        g_self_save_ms = mono_ms();
        *cfg_dirty_out = 1;

        /* Apply radio overlay/band/SSID updates cleanly */
        if (do_restart || cfg->keep_5g != prev_keep5g || !s_eq(cfg->mode, prev_mode)) {
            apply_overlays(cfg);
        }
        if (do_restart) {
            restart_hotspot(s_eq(cfg->mode, "split") || s_eq(cfg->mode, "dual"));
        }
        sync_all(cfg);
        setup_portal_nat(cfg);
        maybe_post_notification(cfg, 1);

        struct sbuf js;
        if (sb_init_mmap(&js, 65536) < 0) {
            set_http_resp(c, "500 Internal Server Error", "text/plain", NULL, "OOM", 3);
            return;
        }
        build_status_json(&js, cfg, 1, 0);
        set_http_resp(c, "200 OK", "application/json", NULL, js.data, js.len);
        sb_free(&js);
        return;
    }

    set_http_resp(c, "404 Not Found", "text/plain", NULL, "Not Found", 9);
}

static void accept_http_client(int listen_fd) {
    struct sockaddr_in peer, local;
    uint32_t plen = sizeof(peer), llen = sizeof(local);
    int cfd = (int)sc6(SYS_accept4, listen_fd, (long)&peer, (long)&plen,
                       SOCK_NONBLOCK | SOCK_CLOEXEC, 0, 0);
    if (cfd < 0) return;

    if (sc6(SYS_getsockname, cfd, (long)&local, (long)&llen, 0, 0, 0) < 0) {
        sc6(SYS_close, cfd, 0, 0, 0, 0, 0);
        return;
    }

    uint32_t lip = local.sin_addr.s_addr;
    uint32_t pip = peer.sin_addr.s_addr;
    int allowed = 0;
    if (lip == HTONL(0x7F000001U)) {
        allowed = 1;
    } else {
        uint32_t br_ip = 0, br_mask = 0;
        if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0 && lip == br_ip) {
            if ((pip & br_mask) == (br_ip & br_mask)) allowed = 1;
        }
    }
    if (!allowed) {
        sc6(SYS_close, cfd, 0, 0, 0, 0, 0);
        return;
    }

    int slot = -1;
    for (int i = 0; i < MAX_HTTP_CONNS; i++) {
        if (g_conns[i].fd < 0) { slot = i; break; }
    }
    if (slot < 0) {
        sc6(SYS_close, cfd, 0, 0, 0, 0, 0);
        return;
    }
    g_conns[slot].fd = cfd;
    g_conns[slot].state = HTTP_READ;
    g_conns[slot].last_ms = mono_ms();
    g_conns[slot].in_len = 0;
    g_conns[slot].out_off = 0;
}

static void pump_http_conn(struct http_conn *c, int revents, struct hs_config *cfg, int *cfg_dirty_out) {
    if (revents & (POLLERR | POLLHUP)) {
        if (c->state == HTTP_WRITE || c->in_len == 0) {
            close_http_conn(c);
            return;
        }
    }
    if (c->state == HTTP_READ && (revents & POLLIN)) {
        long r = sc6(SYS_recvfrom, c->fd, (long)(c->inbuf + c->in_len),
                     (long)(sizeof(c->inbuf) - 1 - c->in_len), 0, 0, 0);
        if (r <= 0) {
            if (r == 0 || (r != -EAGAIN && r != -EINTR)) close_http_conn(c);
            return;
        }
        c->in_len += (size_t)r;
        c->inbuf[c->in_len] = '\0';
        c->last_ms = mono_ms();

        const char *hdr_end = s_find(c->inbuf, "\r\n\r\n");
        if (hdr_end) {
            size_t body_start = (size_t)(hdr_end - c->inbuf + 4);
            size_t content_len = 0;
            const char *cl_hdr = s_findi(c->inbuf, "\r\nContent-Length:");
            if (cl_hdr && cl_hdr < hdr_end) {
                content_len = (size_t)parse_int(cl_hdr + 17);
            }
            if (c->in_len >= body_start + content_len || c->in_len + 1 >= sizeof(c->inbuf)) {
                handle_http_request(c, cfg, cfg_dirty_out);
            }
        } else if (c->in_len + 1 >= sizeof(c->inbuf)) {
            set_http_resp(c, "413 Payload Too Large", "text/plain", NULL, "Too large", 9);
        }
    } else if (c->state == HTTP_WRITE && (revents & POLLOUT)) {
        long w = sc6(SYS_sendto, c->fd, (long)(c->out.data + c->out_off),
                     (long)(c->out.len - c->out_off), MSG_NOSIGNAL, 0, 0);
        if (w > 0) {
            c->out_off += (size_t)w;
            c->last_ms = mono_ms();
            if (c->out_off >= c->out.len) close_http_conn(c);
        } else if (w != -EAGAIN && w != -EINTR) {
            close_http_conn(c);
        }
    }
}

static int bind_udp_port(uint16_t port) {
    int fd = (int)sc6(SYS_socket, AF_INET, SOCK_DGRAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0, 0, 0, 0);
    if (fd < 0) return -1;
    int one = 1;
    sc6(SYS_setsockopt, fd, SOL_SOCKET, SO_REUSEADDR, (long)&one, sizeof(one), 0);
    struct sockaddr_in sa;
    s_zero(&sa, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = HTONS(port);
    sa.sin_addr.s_addr = 0;
    if (sc6(SYS_bind, fd, (long)&sa, sizeof(sa), 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -1;
    }
    return fd;
}

static int bind_udp6_tproxy_port(uint16_t port) {
    int fd = (int)sc6(SYS_socket, AF_INET6, SOCK_DGRAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0, 0, 0, 0);
    if (fd < 0) return -1;
    int one = 1;
    sc6(SYS_setsockopt, fd, SOL_SOCKET, SO_REUSEADDR, (long)&one, sizeof(one), 0);
    sc6(SYS_setsockopt, fd, SOL_IPV6, IPV6_V6ONLY, (long)&one, sizeof(one), 0);
    sc6(SYS_setsockopt, fd, SOL_IPV6, IPV6_TRANSPARENT, (long)&one, sizeof(one), 0);
    sc6(SYS_setsockopt, fd, SOL_IPV6, IPV6_RECVORIGDSTADDR, (long)&one, sizeof(one), 0);
    sc6(SYS_setsockopt, fd, SOL_IPV6, IPV6_RECVPKTINFO, (long)&one, sizeof(one), 0);
    struct sockaddr_in6 sa;
    s_zero(&sa, sizeof(sa));
    sa.sin6_family = AF_INET6;
    sa.sin6_port = HTONS(port);
    if (sc6(SYS_bind, fd, (long)&sa, sizeof(sa), 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -1;
    }
    return fd;
}

static int open_raw6_udp(void) {
    int fd = (int)sc6(SYS_socket, AF_INET6, SOCK_RAW | SOCK_CLOEXEC, IPPROTO_UDP, 0, 0, 0);
    if (fd < 0) return -1;
    int off6 = 6;
    sc6(SYS_setsockopt, fd, SOL_IPV6, IPV6_CHECKSUM, (long)&off6, sizeof(off6), 0);
    return fd;
}

static int bind_tcp_port(uint16_t port) {
    int fd = (int)sc6(SYS_socket, AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0, 0, 0, 0);
    if (fd < 0) return -1;
    int one = 1;
    sc6(SYS_setsockopt, fd, SOL_SOCKET, SO_REUSEADDR, (long)&one, sizeof(one), 0);
    struct sockaddr_in sa;
    s_zero(&sa, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = HTONS(port);
    sa.sin_addr.s_addr = 0;
    if (sc6(SYS_bind, fd, (long)&sa, sizeof(sa), 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -1;
    }
    if (sc6(SYS_listen, fd, 16, 0, 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return -1;
    }
    return fd;
}

/* --- Multiplexed Zero-CPU Daemon (inotify + HTTP portal + router.lan DNS) --- */

static int run_daemon(int bg, int replace) {
    if (replace) {
        char oldp[24];
        if (read_file_all(PID_PATH, oldp, sizeof(oldp)) > 0) {
            int opid = parse_int(oldp);
            if (opid > 1 && opid != (int)sc6(SYS_getpid, 0, 0, 0, 0, 0, 0)) {
                sc6(SYS_kill, opid, 15 /* SIGTERM */, 0, 0, 0, 0);
                for (int w = 0; w < 10; w++) {
                    if (sc6(SYS_kill, opid, 0, 0, 0, 0, 0) < 0) break;
                    sleep_ms(80);
                }
                sc6(SYS_kill, opid, 9 /* SIGKILL */, 0, 0, 0, 0);
                sleep_ms(80);
            }
        }
    }

    if (bg) {
        long pid = sc6(SYS_clone, SIGCHLD, 0, 0, 0, 0, 0);
        if (pid < 0) return 1;
        if (pid > 0) return 0;
        sc6(SYS_setsid, 0, 0, 0, 0, 0, 0);
    }

    int nfd = (int)sc6(SYS_openat, AT_FDCWD, (long)"/dev/null", O_RDWR, 0, 0, 0);
    if (nfd >= 0) {
        sc6(SYS_dup3, nfd, 0, 0, 0, 0, 0);
        sc6(SYS_dup3, nfd, 1, 0, 0, 0, 0);
        sc6(SYS_dup3, nfd, 2, 0, 0, 0, 0);
        if (nfd > 2) sc6(SYS_close, nfd, 0, 0, 0, 0, 0);
    }

    int lock_fd = (int)sc6(SYS_openat, AT_FDCWD, (long)PID_PATH, O_RDWR | O_CREAT, 0644, 0, 0);
    if (lock_fd < 0) return 1;
    if (sc6(SYS_flock, lock_fd, LOCK_EX | LOCK_NB, 0, 0, 0, 0) < 0) {
        sc6(SYS_close, lock_fd, 0, 0, 0, 0, 0);
        return 0;
    }

    char pbuf[24];
    fmt_int(sc6(SYS_getpid, 0, 0, 0, 0, 0, 0), pbuf, sizeof(pbuf));
    size_t plen = s_len(pbuf);
    pbuf[plen++] = '\n';
    sc6(SYS_ftruncate, lock_fd, 0, 0, 0, 0, 0);
    w_fd(lock_fd, pbuf, plen);

    init_http_conns();
    struct hs_config cfg;
    load_config(&cfg);
    sync_all(&cfg);

    int http_fd = cfg.portal_en ? bind_tcp_port(PORTAL_PORT) : -1;
    int dns_fd = cfg.portal_en ? bind_udp_port(DNS_PORT) : -1;
    int dns6_fd = cfg.portal_en ? bind_udp6_tproxy_port(DNS6_PORT) : -1;
    int raw6_fd = cfg.portal_en ? open_raw6_udp() : -1;

    uint32_t br_ip = 0, br_mask = 0;
    int nat_ready = 0;
    int wait_ip_retries = 0;
    if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0) {
        setup_portal_nat(&cfg);
        maybe_post_notification(&cfg, 1);
        nat_ready = 1;
    } else if (hotspot_active()) {
        wait_ip_retries = 60;
    }

    int inot_fd = -1, wd_ctrl = -1, wd_parent = -1, wd_adb = -1;
    for (;;) {
        if (inot_fd < 0) {
            inot_fd = (int)sc6(SYS_inotify_init1, IN_CLOEXEC | IN_NONBLOCK, 0, 0, 0, 0, 0);
            wd_ctrl = wd_parent = wd_adb = -1;
        }
        if (inot_fd >= 0) {
            if (wd_ctrl < 0) {
                wd_ctrl = (int)sc6(SYS_inotify_add_watch, inot_fd, (long)CTRL_DIR,
                                   IN_CREATE | IN_DELETE | IN_MOVED_TO | IN_DELETE_SELF | IN_MOVE_SELF,
                                   0, 0, 0);
            }
            if (wd_parent < 0) {
                wd_parent = (int)sc6(SYS_inotify_add_watch, inot_fd, (long)HOSTAPD_DIR,
                                     IN_CREATE | IN_MOVED_TO | IN_DELETE_SELF, 0, 0, 0);
            }
            if (wd_adb < 0) {
                wd_adb = (int)sc6(SYS_inotify_add_watch, inot_fd, (long)ADB_DIR,
                                  IN_CLOSE_WRITE | IN_MOVED_TO, 0, 0, 0);
            }
        }

        /* Maintain HTTP/DNS listening sockets matching portal_en */
        if (cfg.portal_en) {
            if (http_fd < 0) http_fd = bind_tcp_port(PORTAL_PORT);
            if (dns_fd < 0) dns_fd = bind_udp_port(DNS_PORT);
            if (dns6_fd < 0) dns6_fd = bind_udp6_tproxy_port(DNS6_PORT);
            if (raw6_fd < 0) raw6_fd = open_raw6_udp();
        } else {
            if (http_fd >= 0) { sc6(SYS_close, http_fd, 0, 0, 0, 0, 0); http_fd = -1; }
            if (dns_fd >= 0) { sc6(SYS_close, dns_fd, 0, 0, 0, 0, 0); dns_fd = -1; }
            if (dns6_fd >= 0) { sc6(SYS_close, dns6_fd, 0, 0, 0, 0, 0); dns6_fd = -1; }
            if (raw6_fd >= 0) { sc6(SYS_close, raw6_fd, 0, 0, 0, 0, 0); raw6_fd = -1; }
            for (int i = 0; i < MAX_HTTP_CONNS; i++) {
                if (g_conns[i].fd >= 0) close_http_conn(&g_conns[i]);
            }
        }

        struct pollfd pfds[4 + MAX_HTTP_CONNS];
        int pmap[MAX_HTTP_CONNS];
        int idx_inot = -1, idx_http = -1, idx_dns = -1, idx_dns6 = -1;
        int nfds = 0, active_http = 0;

        if (inot_fd >= 0) {
            idx_inot = nfds;
            pfds[nfds].fd = inot_fd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0; nfds++;
        }
        if (http_fd >= 0) {
            idx_http = nfds;
            pfds[nfds].fd = http_fd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0; nfds++;
        }
        if (dns_fd >= 0) {
            idx_dns = nfds;
            pfds[nfds].fd = dns_fd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0; nfds++;
        }
        if (dns6_fd >= 0) {
            idx_dns6 = nfds;
            pfds[nfds].fd = dns6_fd; pfds[nfds].events = POLLIN; pfds[nfds].revents = 0; nfds++;
        }
        int conn_start = nfds;
        for (int i = 0; i < MAX_HTTP_CONNS; i++) {
            if (g_conns[i].fd >= 0) {
                pfds[nfds].fd = g_conns[i].fd;
                pfds[nfds].events = (g_conns[i].state == HTTP_WRITE) ? POLLOUT : POLLIN;
                pfds[nfds].revents = 0;
                pmap[nfds - conn_start] = i;
                nfds++;
                active_http++;
            }
        }

        int hs_up = hotspot_active();
        struct timespec ts;
        struct timespec *tsp = NULL;
        if (wait_ip_retries > 0) {
            ts.tv_sec = 0; ts.tv_nsec = 350000000L; tsp = &ts;
        } else if (active_http > 0) {
            ts.tv_sec = 2; ts.tv_nsec = 0; tsp = &ts;
        } else if (hs_up && cfg.portal_en) {
            ts.tv_sec = 5; ts.tv_nsec = 0; tsp = &ts;
        }

        long pr = sc6(SYS_ppoll, (long)pfds, nfds, (long)tsp, 0, 0, 0);
        if (pr < 0) {
            if (pr == -EINTR) continue;
            sleep_ms(200);
            continue;
        }

        if (idx_dns >= 0 && (pfds[idx_dns].revents & POLLIN)) {
            handle_dns_udp(dns_fd);
        }
        if (idx_dns6 >= 0 && (pfds[idx_dns6].revents & POLLIN)) {
            handle_dns_udp6(dns6_fd, raw6_fd);
        }
        if (idx_http >= 0 && (pfds[idx_http].revents & POLLIN)) {
            accept_http_client(http_fd);
        }

        int cfg_dirty = 0;
        for (int k = conn_start; k < nfds; k++) {
            if (pfds[k].revents != 0) {
                int ci = pmap[k - conn_start];
                if (g_conns[ci].fd >= 0) pump_http_conn(&g_conns[ci], pfds[k].revents, &cfg, &cfg_dirty);
            }
        }

        /* Reap stale idle HTTP sockets (>10s) */
        if (active_http > 0) {
            int64_t now = mono_ms();
            for (int i = 0; i < MAX_HTTP_CONNS; i++) {
                if (g_conns[i].fd >= 0 && (now - g_conns[i].last_ms) > 10000) {
                    close_http_conn(&g_conns[i]);
                }
            }
        }

        int need_sync = 0, need_cfg_reload = 0, hotspot_stopped = 0;
        if (idx_inot >= 0 && (pfds[idx_inot].revents & POLLIN)) {
            char ebuf[2048];
            for (;;) {
                long n = sc6(SYS_read, inot_fd, (long)ebuf, sizeof(ebuf), 0, 0, 0);
                if (n <= 0) break;
                long off = 0;
                while (off < n) {
                    struct inotify_event *ev = (struct inotify_event *)(ebuf + off);
                    if (ev->mask & (IN_DELETE_SELF | IN_MOVE_SELF | IN_IGNORED)) {
                        if (ev->wd == wd_ctrl) wd_ctrl = -1;
                        if (ev->wd == wd_parent) wd_parent = -1;
                        if (ev->wd == wd_adb) wd_adb = -1;
                    }
                    if (ev->len > 0) {
                        if (ev->wd == wd_adb && s_eq(ev->name, "dualband_hotspot.conf")) {
                            need_cfg_reload = 1;
                        } else if (ev->wd == wd_parent && s_eq(ev->name, "ctrl")) {
                            wd_ctrl = -1;
                            need_sync = 1;
                        } else if (ev->wd == wd_ctrl && s_starts(ev->name, "wlan") && !s_eq(ev->name, "wlan0")) {
                            if (ev->mask & (IN_CREATE | IN_MOVED_TO)) need_sync = 1;
                            if (ev->mask & IN_DELETE) hotspot_stopped = 1;
                        }
                    }
                    off += (long)(sizeof(struct inotify_event) + ev->len);
                }
            }
        }

        if (need_cfg_reload && !cfg_dirty && (mono_ms() - g_self_save_ms) > 1500) {
            load_config(&cfg);
            need_sync = 1;
        } else {
            need_cfg_reload = 0;
        }

        if (need_sync) {
            sleep_ms(250);
            load_config(&cfg);
            sync_all(&cfg);
            nat_ready = 0;
            wait_ip_retries = 60;
        }

        if (hotspot_stopped && !hotspot_active()) {
            teardown_portal_nat();
            nat_ready = 0;
            wait_ip_retries = 0;
            g_last_notified_up = 0;
            g_cached_count = 0;
        }

        /* Finish NAT setup + Android notification once ap_br_wlan2 gets its IPv4 */
        if (wait_ip_retries > 0) {
            if (!hotspot_active()) {
                teardown_portal_nat();
                nat_ready = 0;
                wait_ip_retries = 0;
            } else if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0) {
                setup_portal_nat(&cfg);
                maybe_post_notification(&cfg, 1);
                nat_ready = 1;
                wait_ip_retries = 0;
            } else {
                wait_ip_retries--;
            }
        } else if (need_cfg_reload && !cfg_dirty && hotspot_active()) {
            if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0) {
                setup_portal_nat(&cfg);
                maybe_post_notification(&cfg, 1);
                nat_ready = 1;
            } else if (!cfg.portal_en) {
                teardown_portal_nat();
            }
        } else if (hotspot_active() && cfg.portal_en) {
            int64_t now = mono_ms();
            if (!nat_ready) {
                if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0) {
                    setup_portal_nat(&cfg);
                    maybe_post_notification(&cfg, 1);
                    nat_ready = 1;
                }
            } else if ((now - g_last_nat_chk_ms) >= 10000) {
                g_last_nat_chk_ms = now;
                if (!portal_nat_intact(g_nat_br_ip)) {
                    setup_portal_nat(&cfg);
                    maybe_post_notification(&cfg, 0);
                }
            }
        }
    }
}

/* --- CLI Entrypoint --- */

static int main_c(int argc, char **argv, char **envp) {
    g_envp = envp;
    if (argc < 2) {
        w_err("usage: hsctl <status [--scan]|sync|apply [--restart]|set-hex <mode> <keep5g> <hex2g> <hex5g> [--restart]|portal-set <portal_en> <notify_en> <pin_action> <pin_hex>|daemon [--bg]|cmd <sock> <args...>>\n");
        return 2;
    }

    const char *sub = argv[1];
    if (s_eq(sub, "cmd")) {
        if (argc < 4) return 2;
        char cmd[512], rep[8192];
        struct sbuf sb;
        sb_init_buf(&sb, cmd, sizeof(cmd));
        for (int i = 3; i < argc; i++) {
            if (i > 3) sb_putc(&sb, ' ');
            sb_puts(&sb, argv[i]);
        }
        if (hostapd_cmd(argv[2], cmd, rep, sizeof(rep)) < 0) {
            w_err("recv timeout\n");
            return 1;
        }
        w_out(rep);
        w_out("\n");
        return 0;
    }

    if (s_eq(sub, "status")) {
        int force_scan = (argc >= 3 && s_eq(argv[2], "--scan")) ? 1 : 0;
        cmd_status_json(force_scan);
        return 0;
    }

    if (s_eq(sub, "sync")) {
        struct hs_config cfg;
        load_config(&cfg);
        sync_all(&cfg);
        return 0;
    }

    if (s_eq(sub, "apply")) {
        struct hs_config cfg;
        load_config(&cfg);
        save_config(&cfg);
        apply_overlays(&cfg);
        if (argc >= 3 && s_eq(argv[2], "--restart")) {
            restart_hotspot(s_eq(cfg.mode, "split") || s_eq(cfg.mode, "dual"));
        }
        sync_all(&cfg);
        setup_portal_nat(&cfg);
        return 0;
    }

    if (s_eq(sub, "set-hex")) {
        if (argc < 6) return 2;
        struct hs_config cfg;
        load_config(&cfg);
        if (s_eq(argv[2], "split") || s_eq(argv[2], "dual") || s_eq(argv[2], "5g") || s_eq(argv[2], "2g")) {
            s_cpy(cfg.mode, argv[2], sizeof(cfg.mode));
        }
        cfg.keep_5g = (parse_int(argv[3]) != 0) ? 1 : 0;
        decode_hex(argv[4], cfg.ssid_2g, sizeof(cfg.ssid_2g));
        decode_hex(argv[5], cfg.ssid_5g, sizeof(cfg.ssid_5g));
        sanitize_ssid(cfg.ssid_2g);
        sanitize_ssid(cfg.ssid_5g);
        save_config(&cfg);
        apply_overlays(&cfg);
        if (argc >= 7 && s_eq(argv[6], "--restart")) {
            restart_hotspot(s_eq(cfg.mode, "split") || s_eq(cfg.mode, "dual"));
        }
        sync_all(&cfg);
        return 0;
    }

    if (s_eq(sub, "portal-set")) {
        if (argc < 6) return 2;
        struct hs_config cfg;
        load_config(&cfg);
        cfg.portal_en = (parse_int(argv[2]) != 0) ? 1 : 0;
        cfg.notify_en = (parse_int(argv[3]) != 0) ? 1 : 0;
        if (s_eq(argv[4], "clear")) {
            cfg.portal_pin[0] = '\0';
        } else if (s_eq(argv[4], "set")) {
            char tmp[40];
            decode_hex(argv[5], tmp, sizeof(tmp));
            sanitize_pin(tmp);
            if (tmp[0]) s_cpy(cfg.portal_pin, tmp, sizeof(cfg.portal_pin));
            s_zero(tmp, sizeof(tmp));
        }
        save_config(&cfg);
        setup_portal_nat(&cfg);
        return 0;
    }

    if (s_eq(sub, "notify")) {
        struct hs_config cfg;
        load_config(&cfg);
        uint32_t br_ip = 0, br_mask = 0;
        if (get_iface_ipv4("ap_br_wlan2", &br_ip, &br_mask) == 0 && br_ip != 0 && cfg.portal_en) {
            g_alias_43_1_active = !has_upstream_subnet_hex("002BA8C0");
            g_alias_1_1_active = !has_upstream_subnet_hex("0001A8C0");
        }
        maybe_post_notification(&cfg, 1);
        return 0;
    }

    if (s_eq(sub, "portal-teardown")) {
        teardown_portal_nat();
        return 0;
    }

    if (s_eq(sub, "start-hotspot")) {
        struct hs_config cfg;
        load_config(&cfg);
        apply_overlays(&cfg);
        if (!hotspot_active()) {
            start_hotspot(s_eq(cfg.mode, "split") || s_eq(cfg.mode, "dual"));
        }
        sync_all(&cfg);
        setup_portal_nat(&cfg);
        return hotspot_active() ? 0 : 1;
    }

    if (s_eq(sub, "charger-autoboot")) {
        int sup = 0, cur = 0;
        if (argc < 3 || s_eq(argv[2], "status")) {
            devinfo_get_autoboot(&sup, &cur);
            w_out(sup ? (cur ? "enabled\n" : "disabled\n") : "unsupported\n");
            return sup ? 0 : 1;
        }
        int en = (s_eq(argv[2], "1") || s_eq(argv[2], "on") || s_eq(argv[2], "enable")) ? 1 : 0;
        int rc = devinfo_set_autoboot(en);
        if (rc < 0) {
            w_err("devinfo update failed\n");
            return 1;
        }
        w_out(en ? "enabled\n" : "disabled\n");
        return 0;
    }

    if (s_eq(sub, "boot-set")) {
        if (argc < 4) return 2;
        struct hs_config cfg;
        load_config(&cfg);
        cfg.auto_hotspot = (parse_int(argv[2]) != 0) ? 1 : 0;
        save_config(&cfg);
        if (!s_eq(argv[3], "keep")) {
            devinfo_set_autoboot(parse_int(argv[3]) != 0 ? 1 : 0);
        }
        return 0;
    }

    if (s_eq(sub, "daemon")) {
        int bg = 0, replace = 0;
        for (int i = 2; i < argc; i++) {
            if (s_eq(argv[i], "--bg")) bg = 1;
            else if (s_eq(argv[i], "--replace")) replace = 1;
        }
        return run_daemon(bg, replace);
    }

    w_err("unknown subcommand\n");
    return 2;
}

void _start(void) __attribute__((naked));
void _start(void) {
    __asm__ volatile(
        "ldr x0, [sp]\n"
        "add x1, sp, #8\n"
        "add x3, x0, #1\n"
        "add x2, x1, x3, lsl #3\n"
        "bl %0\n"
        "mov x8, #94\n"
        "svc #0\n"
        :
        : "S"(main_c));
}
