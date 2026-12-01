/*
 * hsctl.c - Static ARM64 freestanding helper & zero-CPU inotify watcher
 * for OnePlus 8T Dual-Band Hotspot (hostapd control + band/SSID sync).
 *
 * Build:
 *   clang --target=aarch64-linux-gnu -ffreestanding -nostdlib -static \
 *         -fuse-ld=lld -O2 -Wall -Wextra -Werror -s -o hsctl hsctl.c
 */

typedef __SIZE_TYPE__ size_t;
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
#define O_CLOEXEC 02000000
#define O_DIRECTORY 0200000

#define AF_UNIX 1
#define SOCK_DGRAM 2
#define POLLIN 1
#define SIGCHLD 17
#define LOCK_EX 2
#define LOCK_NB 4

#define IN_CREATE 0x00000100U
#define IN_MOVED_TO 0x00000080U
#define IN_DELETE_SELF 0x00000400U
#define IN_MOVE_SELF 0x00000800U
#define IN_IGNORED 0x00008000U
#define IN_CLOEXEC O_CLOEXEC

#define SYS_dup3 24

#define SYS_inotify_init1 26
#define SYS_inotify_add_watch 27
#define SYS_flock 32
#define SYS_unlinkat 35
#define SYS_fchmodat 53
#define SYS_openat 56
#define SYS_close 57
#define SYS_getdents64 61
#define SYS_read 63
#define SYS_write 64
#define SYS_ppoll 73
#define SYS_exit_group 94
#define SYS_nanosleep 101
#define SYS_kill 129
#define SYS_setgid 144
#define SYS_setuid 146
#define SYS_setsid 157
#define SYS_getpid 172
#define SYS_socket 198
#define SYS_bind 200
#define SYS_sendto 206
#define SYS_recvfrom 207
#define SYS_clone 220
#define SYS_execve 221
#define SYS_wait4 260

#define CTRL_DIR "/data/vendor/wifi/hostapd/ctrl"
#define HOSTAPD_DIR "/data/vendor/wifi/hostapd"
#define SOCK_DIR "/data/vendor/wifi/hostapd/sockets"
#define CFG_PATH "/data/adb/dualband_hotspot.conf"
#define PID_PATH "/data/adb/dualband_hotspot.pid"

struct sockaddr_un {
    uint16_t sun_family;
    char sun_path[108];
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

static int s_eq(const char *a, const char *b) {
    size_t i = 0;
    while (a[i] && b[i]) {
        if (a[i] != b[i]) return 0;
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

static int parse_int(const char *s) {
    int neg = 0, val = 0;
    size_t i = 0;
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
    /* Trim trailing broken UTF-8 lead/continuation bytes so <= 32 bytes stays valid UTF-8 */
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
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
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

/* --- Config & Status structs --- */

struct hs_config {
    char mode[16];     /* "split", "dual", "5g", "2g" */
    char ssid_2g[40];  /* custom 2.4 GHz SSID (empty = base Settings SSID) */
    char ssid_5g[40];  /* custom 5 GHz SSID (empty in split = "<base>-5G") */
    int keep_5g;       /* 1 = disable 5 min idle drop, 0 = stock 300s */
};

static void load_config(struct hs_config *cfg) {
    s_zero(cfg, sizeof(*cfg));
    s_cpy(cfg->mode, "split", sizeof(cfg->mode));
    cfg->keep_5g = 1;

    char buf[1024];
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
        }
    }
}

static int save_config(const struct hs_config *cfg) {
    char out[512];
    size_t pos = 0;
    const char *parts[] = {
        "mode=", cfg->mode, "\n",
        "ssid_2g=", cfg->ssid_2g, "\n",
        "ssid_5g=", cfg->ssid_5g, "\n",
        "keep_5g=", cfg->keep_5g ? "1" : "0", "\n",
        NULL
    };
    for (int p = 0; parts[p]; p++) {
        size_t l = s_len(parts[p]);
        if (pos + l + 1 < sizeof(out)) {
            for (size_t k = 0; k < l; k++) out[pos++] = parts[p][k];
        }
    }
    out[pos] = '\0';
    return write_file_all(CFG_PATH, out, pos, 0644);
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
    base_ssid[0] = pw[0] = sae[0] = '\0';
    size_t p = 0;
    const char *pfx = HOSTAPD_DIR "/hostapd_";
    const char *sfx = ".conf";
    for (size_t i = 0; pfx[i]; i++) cpath[p++] = pfx[i];
    for (size_t i = 0; iface[i] && p < 75; i++) cpath[p++] = iface[i];
    for (size_t i = 0; sfx[i]; i++) cpath[p++] = sfx[i];
    cpath[p] = '\0';

    if (read_file_all(cpath, cbuf, sizeof(cbuf)) <= 0) return;

    if (kv_get(cbuf, "ssid2", tmp, sizeof(tmp))) {
        decode_hex(tmp, base_ssid, 40);
    } else if (kv_get(cbuf, "ssid", tmp, sizeof(tmp))) {
        s_cpy(base_ssid, tmp, 40);
    }
    sanitize_ssid(base_ssid);
    if (kv_get(cbuf, "wpa_passphrase", tmp, sizeof(tmp))) {
        s_cpy(pw, tmp, 128);
    }
    if (kv_get(cbuf, "sae_password", tmp, sizeof(tmp))) {
        s_cpy(sae, tmp, 128);
    }
}

static void query_bss(const char *iface, struct bss_info *info) {
    s_zero(info, sizeof(*info));
    s_cpy(info->iface, iface, sizeof(info->iface));

    char spath[96], npath[96], rep[8192], tmp[64], pw[128], sae[128];
    size_t p = 0;
    const char *cpfx = CTRL_DIR "/";
    for (size_t i = 0; cpfx[i]; i++) spath[p++] = cpfx[i];
    for (size_t i = 0; iface[i] && p < 90; i++) spath[p++] = iface[i];
    spath[p] = '\0';

    p = 0;
    const char *npfx = "/sys/class/net/";
    const char *nsfx = "/flags";
    for (size_t i = 0; npfx[i]; i++) npath[p++] = npfx[i];
    for (size_t i = 0; iface[i] && p < 80; i++) npath[p++] = iface[i];
    for (size_t i = 0; nsfx[i]; i++) npath[p++] = nsfx[i];
    npath[p] = '\0';

    info->net_up = file_exists(npath);
    read_base_conf(iface, info->base_ssid, pw, sae);
    s_zero(pw, sizeof(pw));
    s_zero(sae, sizeof(sae));

    if (hostapd_cmd(spath, "STATUS", rep, sizeof(rep)) <= 0) return;
    info->sock_present = 1;

    if (kv_get(rep, "state", tmp, sizeof(tmp))) {
        info->enabled = s_eq(tmp, "ENABLED");
    }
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
        /* Copy complete UTF-8 codepoints up to max_base */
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
    /* Wait up to 8s for ACS / startup to complete if socket was just created */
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
    size_t p = 0;
    const char *cpfx = CTRL_DIR "/";
    for (size_t i = 0; cpfx[i]; i++) spath[p++] = cpfx[i];
    for (size_t i = 0; iface[i] && p < 90; i++) spath[p++] = iface[i];
    spath[p] = '\0';

    /* SET ssid <desired> */
    p = 0;
    const char *p1 = "SET ssid ";
    for (size_t i = 0; p1[i]; i++) cmd[p++] = p1[i];
    for (size_t i = 0; desired[i] && p + 1 < sizeof(cmd); i++) cmd[p++] = desired[i];
    cmd[p] = '\0';
    if (hostapd_cmd(spath, cmd, rep, sizeof(rep)) <= 0 || !s_starts(rep, "OK")) {
        s_zero(pw, sizeof(pw)); s_zero(sae, sizeof(sae));
        return -1;
    }

    int has_wpa = 0;
    if (pw[0]) {
        has_wpa = 1;
        p = 0;
        const char *p2 = "SET wpa_passphrase ";
        for (size_t i = 0; p2[i]; i++) cmd[p++] = p2[i];
        for (size_t i = 0; pw[i] && p + 1 < sizeof(cmd); i++) cmd[p++] = pw[i];
        cmd[p] = '\0';
        hostapd_cmd(spath, cmd, rep, sizeof(rep));
    }
    if (sae[0]) {
        has_wpa = 1;
        p = 0;
        const char *p3 = "SET sae_password ";
        for (size_t i = 0; p3[i]; i++) cmd[p++] = p3[i];
        for (size_t i = 0; sae[i] && p + 1 < sizeof(cmd); i++) cmd[p++] = sae[i];
        cmd[p] = '\0';
        hostapd_cmd(spath, cmd, rep, sizeof(rep));
    }
    s_zero(pw, sizeof(pw));
    s_zero(sae, sizeof(sae));
    s_zero(cmd, sizeof(cmd));

    if (has_wpa) {
        hostapd_cmd(spath, "RELOAD_WPA_PSK", rep, sizeof(rep));
    }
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

/* --- Subprocess helper (safe /dev/null stdio for Binder SELinux) --- */

static int run_exec(int uid, char *const argv[], char *const envp[]) {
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
        sc6(SYS_execve, (long)argv[0], (long)argv, (long)envp, 0, 0, 0);
        sc6(SYS_exit_group, 127, 0, 0, 0, 0, 0);
    }
    int st = 0;
    sc6(SYS_wait4, pid, (long)&st, 0, 0, 0, 0);
    return (st >> 8) & 0xff;
}

static void apply_overlays(const struct hs_config *cfg, char *const envp[]) {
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

    run_exec(0, a1, envp);
    run_exec(0, a2, envp);
    run_exec(0, a3, envp);
    run_exec(0, a4, envp);

    if (s_eq(cfg->mode, "5g")) {
        char *ab[] = {"/system/bin/cmd", "wifi", "force-softap-band", "enabled", "5", NULL};
        run_exec(0, ab, envp);
    } else if (s_eq(cfg->mode, "2g")) {
        char *ab[] = {"/system/bin/cmd", "wifi", "force-softap-band", "enabled", "2", NULL};
        run_exec(0, ab, envp);
    } else {
        char *ab[] = {"/system/bin/cmd", "wifi", "force-softap-band", "disabled", NULL};
        run_exec(0, ab, envp);
    }
}

static int hotspot_active(void) {
    if (file_exists("/sys/class/net/ap_br_wlan2/flags")) return 1;
    if (file_exists("/sys/class/net/wlan2/flags")) return 1;
    if (file_exists("/sys/class/net/wlan3/flags")) return 1;
    return 0;
}

static int restart_hotspot(int expect_dual, char *const envp[]) {
    if (hotspot_active()) {
        char *stop_cmd[] = {"/system/bin/cmd", "wifi", "stop-softap", NULL};
        run_exec(0, stop_cmd, envp);
        for (int i = 0; i < 25; i++) {
            if (!hotspot_active() && !file_exists(CTRL_DIR "/wlan2")) break;
            sleep_ms(200);
        }
        sleep_ms(400);
    }
    char *start_cmd[] = {
        "/system/bin/service", "call", "tethering", "4",
        "i32", "1", "i32", "48", "i32", "0", "i32", "0",
        "i32", "0", "i32", "0", "i32", "0", "i32", "0",
        "i32", "1", "i32", "0", "i32", "-1", "i32", "-1", "i32", "-1",
        "s16", "com.android.shell", "s16", "", "null", NULL
    };
    int rc = run_exec(2000, start_cmd, envp);
    for (int i = 0; i < 35; i++) {
        int h2 = file_exists(CTRL_DIR "/wlan2");
        int h3 = file_exists(CTRL_DIR "/wlan3");
        if (expect_dual ? (h2 && h3) : (h2 || h3)) break;
        sleep_ms(200);
    }
    return rc;
}

/* --- JSON status output for KernelSU WebUI --- */

static void json_str(const char *s) {
    char hex[7];
    w_out("\"");
    for (size_t i = 0; s[i]; i++) {
        uint8_t c = (uint8_t)s[i];
        if (c == '"' || c == '\\') {
            char b[2] = {'\\', (char)c};
            w_fd(1, b, 2);
        } else if (c < 0x20) {
            const char *hx = "0123456789abcdef";
            hex[0] = '\\'; hex[1] = 'u'; hex[2] = '0'; hex[3] = '0';
            hex[4] = hx[(c >> 4) & 0xf]; hex[5] = hx[c & 0xf]; hex[6] = '\0';
            w_out(hex);
        } else {
            w_fd(1, &s[i], 1);
        }
    }
    w_out("\"");
}

static void json_int(long v) {
    char buf[32];
    fmt_int(v, buf, sizeof(buf));
    w_out(buf);
}

static int daemon_running(void) {
    char pbuf[32];
    int fd = (int)sc6(SYS_openat, AT_FDCWD, (long)PID_PATH, O_RDONLY, 0, 0, 0);
    if (fd < 0) return 0;
    if (sc6(SYS_flock, fd, LOCK_EX | LOCK_NB, 0, 0, 0, 0) < 0) {
        sc6(SYS_close, fd, 0, 0, 0, 0, 0);
        return 1;
    }
    sc6(SYS_flock, fd, 8 /* LOCK_UN */, 0, 0, 0, 0);
    sc6(SYS_close, fd, 0, 0, 0, 0, 0);
    if (read_file_all(PID_PATH, pbuf, sizeof(pbuf)) > 0) {
        int pid = parse_int(pbuf);
        if (pid > 1 && sc6(SYS_kill, pid, 0, 0, 0, 0, 0) == 0) return 1;
    }
    return 0;
}

static void print_bss_json(const struct bss_info *b) {
    w_out("{");
    w_out("\"iface\":"); json_str(b->iface);
    w_out(",\"up\":"); w_out((b->net_up && b->enabled) ? "true" : "false");
    w_out(",\"sock\":"); w_out(b->sock_present ? "true" : "false");
    w_out(",\"freq\":"); json_int(b->freq);
    w_out(",\"channel\":"); json_int(b->channel);
    w_out(",\"bw\":"); json_int(b->chwidth_mhz);
    w_out(",\"clients\":"); json_int(b->num_sta);
    w_out(",\"ssid\":"); json_str(b->live_ssid);
    w_out(",\"base_ssid\":"); json_str(b->base_ssid);
    w_out(",\"bssid\":"); json_str(b->bssid);
    w_out("}");
}

static void cmd_status_json(void) {
    struct hs_config cfg;
    struct bss_info b2, b3;
    load_config(&cfg);
    query_bss("wlan2", &b2);
    query_bss("wlan3", &b3);

    w_out("{\"mode\":"); json_str(cfg.mode);
    w_out(",\"ssid_2g\":"); json_str(cfg.ssid_2g);
    w_out(",\"ssid_5g\":"); json_str(cfg.ssid_5g);
    w_out(",\"keep_5g\":"); w_out(cfg.keep_5g ? "true" : "false");
    w_out(",\"bridge\":"); w_out(file_exists("/sys/class/net/ap_br_wlan2/flags") ? "true" : "false");
    w_out(",\"active\":"); w_out(hotspot_active() ? "true" : "false");
    w_out(",\"daemon\":"); w_out(daemon_running() ? "true" : "false");
    w_out(",\"ifaces\":[");
    print_bss_json(&b2);
    w_out(",");
    print_bss_json(&b3);
    w_out("]}\n");
}

/* --- Zero-CPU inotify daemon --- */

static int run_daemon(int bg) {
    if (bg) {
        long pid = sc6(SYS_clone, SIGCHLD, 0, 0, 0, 0, 0);
        if (pid < 0) return 1;
        if (pid > 0) return 0; /* parent exits cleanly right away */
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
        return 0; /* already running */
    }
    char pbuf[24];
    fmt_int(sc6(SYS_getpid, 0, 0, 0, 0, 0, 0), pbuf, sizeof(pbuf));
    size_t plen = s_len(pbuf);
    pbuf[plen++] = '\n';
    sc6(46 /* SYS_ftruncate */, lock_fd, 0, 0, 0, 0, 0);
    w_fd(lock_fd, pbuf, plen);

    struct hs_config cfg;
    load_config(&cfg);
    sync_all(&cfg);

    for (;;) {
        int inot_fd = (int)sc6(SYS_inotify_init1, IN_CLOEXEC, 0, 0, 0, 0, 0);
        if (inot_fd < 0) {
            sleep_ms(5000);
            continue;
        }
        int wd = (int)sc6(SYS_inotify_add_watch, inot_fd, (long)CTRL_DIR,
                          IN_CREATE | IN_MOVED_TO | IN_DELETE_SELF | IN_MOVE_SELF, 0, 0, 0);
        if (wd < 0) {
            /* ctrl dir created only when hostapd starts; watch parent or sleep cleanly */
            int pwd = (int)sc6(SYS_inotify_add_watch, inot_fd, (long)HOSTAPD_DIR,
                               IN_CREATE | IN_MOVED_TO | IN_DELETE_SELF, 0, 0, 0);
            if (pwd < 0) {
                sc6(SYS_close, inot_fd, 0, 0, 0, 0, 0);
                sleep_ms(3000);
                continue;
            }
        }

        char ebuf[1024];
        for (;;) {
            long n = sc6(SYS_read, inot_fd, (long)ebuf, sizeof(ebuf), 0, 0, 0);
            if (n <= 0) break;
            int need_sync = 0, need_rewatch = 0;
            long off = 0;
            while (off < n) {
                struct inotify_event *ev = (struct inotify_event *)(ebuf + off);
                if (ev->mask & (IN_DELETE_SELF | IN_MOVE_SELF | IN_IGNORED)) need_rewatch = 1;
                if (ev->len > 0) {
                    if (s_eq(ev->name, "ctrl")) need_rewatch = 1;
                    else if (s_starts(ev->name, "wlan") && !s_eq(ev->name, "wlan0")) need_sync = 1;
                }
                off += (long)(sizeof(struct inotify_event) + ev->len);
            }
            if (need_sync) {
                sleep_ms(250);
                load_config(&cfg);
                sync_all(&cfg);
            }
            if (need_rewatch) break;
        }
        sc6(SYS_close, inot_fd, 0, 0, 0, 0, 0);
    }
}

static int main_c(int argc, char **argv, char **envp) {
    if (argc < 2) {
        w_err("usage: hsctl <status|sync|apply [--restart]|set-hex <mode> <keep5g> <hex2g> <hex5g> [--restart]|daemon|cmd <sock> <args...>>\n");
        return 2;
    }

    const char *sub = argv[1];
    if (s_eq(sub, "cmd")) {
        if (argc < 4) return 2;
        char cmd[512], rep[8192];
        size_t pos = 0;
        for (int i = 3; i < argc; i++) {
            size_t l = s_len(argv[i]);
            if (pos + l + 2 >= sizeof(cmd)) return 2;
            if (i > 3) cmd[pos++] = ' ';
            for (size_t j = 0; j < l; j++) cmd[pos++] = argv[i][j];
        }
        cmd[pos] = '\0';
        if (hostapd_cmd(argv[2], cmd, rep, sizeof(rep)) < 0) {
            w_err("recv timeout\n");
            return 1;
        }
        w_out(rep);
        w_out("\n");
        return 0;
    }

    if (s_eq(sub, "status")) {
        cmd_status_json();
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
        apply_overlays(&cfg, envp);
        if (argc >= 3 && s_eq(argv[2], "--restart")) {
            restart_hotspot(s_eq(cfg.mode, "split") || s_eq(cfg.mode, "dual"), envp);
        }
        sync_all(&cfg);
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
        apply_overlays(&cfg, envp);
        if (argc >= 7 && s_eq(argv[6], "--restart")) {
            restart_hotspot(s_eq(cfg.mode, "split") || s_eq(cfg.mode, "dual"), envp);
        }
        sync_all(&cfg);
        return 0;
    }

    if (s_eq(sub, "daemon")) {
        int bg = (argc >= 3 && s_eq(argv[2], "--bg")) ? 1 : 0;
        return run_daemon(bg);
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
