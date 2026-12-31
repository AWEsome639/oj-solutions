#include <cstdio>
#include <cstdlib>

static char ibuf[1 << 16];
static int ip = 0, il = 0;
static int gc() {
    if (ip == il) { il = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ip = 0; if (il <= 0) return -1; }
    return (unsigned char)ibuf[ip++];
}
static unsigned long long rd() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    unsigned long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (unsigned long long)(c - '0'); c = gc(); }
    return v;
}

int main() {
    int t = (int)rd();
    char out[1 << 16];
    int op = 0;
    for (int i = 0; i < t; i++) {
        unsigned long long n = rd();
        if (n == 2ULL) {
            out[op++] = '-'; out[op++] = '1'; out[op++] = '\n';
        } else {
            unsigned long long x = (n + 1ULL) / 2ULL, y = (n - 1ULL) / 2ULL;
            // X and Y
            char tmp[32]; int tp = 0;
            unsigned long long v = x;
            do { tmp[tp++] = (char)('0' + (int)(v % 10)); v /= 10; } while (v);
            while (tp) out[op++] = tmp[--tp];
            out[op++] = ' ';
            v = y; tp = 0;
            do { tmp[tp++] = (char)('0' + (int)(v % 10)); v /= 10; } while (v);
            while (tp) out[op++] = tmp[--tp];
            out[op++] = '\n';
        }
    }
    fwrite(out, 1, (size_t)op, stdout);
    return 0;
}
