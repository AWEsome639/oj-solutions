#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int G_ROOT = 3;

// Fast modular exponentiation
static inline int power_mod(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

// NTT tables, shared by all transforms of one fixed length
static int ntt_n = 1;
static int ntt_lg = 0;
static vector<int> rev_tab;
static vector<int> tw_tab;
static vector<int> tw_off;

static void ntt_init(int n) {
    ntt_n = n;
    int lg = 0;
    while ((1 << lg) < n) ++lg;
    ntt_lg = lg;
    rev_tab.assign(n, 0);
    for (int i = 1; i < n; ++i) {
        rev_tab[i] = (rev_tab[i >> 1] >> 1) | ((i & 1) << (lg - 1));
    }
    if (n <= 1) {
        tw_tab.clear();
        tw_off.assign(lg + 1, 0);
        return;
    }
    // twiddles for every level are stored in one contiguous array
    tw_tab.assign(n - 1, 1);
    tw_off.assign(lg + 1, 0);
    int pos = 0;
    for (int l = 1; l <= lg; ++l) {
        int half = 1 << (l - 1);
        tw_off[l] = pos;
        int wlen = power_mod(G_ROOT, (MOD - 1) >> l);
        long long w = 1;
        for (int j = 0; j < half; ++j) {
            tw_tab[pos + j] = (int)w;
            w = w * wlen % MOD;
        }
        pos += half;
    }
}

// In-place forward transform, data length must equal ntt_n
static void ntt_forward(vector<int> &a) {
    int n = ntt_n;
    for (int i = 0; i < n; ++i) {
        int j = rev_tab[i];
        if (i < j) swap(a[i], a[j]);
    }
    for (int l = 1; l <= ntt_lg; ++l) {
        int len = 1 << l;
        int half = len >> 1;
        const int *tw = tw_tab.data() + tw_off[l];
        int *base = a.data();
        for (int i = 0; i < n; i += len) {
            int *p = base + i;
            for (int j = 0; j < half; ++j) {
                int u = p[j];
                int v = (int)((long long)tw[j] * p[j + half] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                p[j] = x;
                p[j + half] = y;
            }
        }
    }
}

// Inverse transform: forward transform, reverse the order, scale by 1/n
static void ntt_inverse(vector<int> &a) {
    int n = ntt_n;
    ntt_forward(a);
    if (n > 1) reverse(a.begin() + 1, a.end());
    int ninv = power_mod(n, MOD - 2);
    for (int i = 0; i < n; ++i) {
        a[i] = (int)((long long)a[i] * ninv % MOD);
    }
}

// Buffered input
static const int IN_BUF = 1 << 20;
static char in_buf[IN_BUF];
static int in_pos = 0, in_len = 0;

static inline int read_char() {
    if (in_pos == in_len) {
        in_len = (int)fread(in_buf, 1, IN_BUF, stdin);
        in_pos = 0;
        if (in_len <= 0) return -1;
    }
    return (unsigned char)in_buf[in_pos++];
}

static bool read_int(int &out) {
    int c = read_char();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = read_char();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = read_char();
    }
    int val = 0;
    while (c >= '0' && c <= '9') {
        val = val * 10 + (c - '0');
        c = read_char();
    }
    out = val * sign;
    return true;
}

// Buffered output
static char out_buf[1 << 20];
static int out_pos = 0;

static inline void flush_out() {
    if (out_pos > 0) {
        fwrite(out_buf, 1, out_pos, stdout);
        out_pos = 0;
    }
}

static inline void write_int(int v) {
    if (out_pos > (1 << 20) - 16) flush_out();
    if (v == 0) {
        out_buf[out_pos++] = '0';
        return;
    }
    if (v < 0) {
        out_buf[out_pos++] = '-';
        v = -v;
    }
    char tmp[16];
    int cnt = 0;
    while (v > 0) {
        tmp[cnt++] = (char)('0' + v % 10);
        v /= 10;
    }
    while (cnt > 0) out_buf[out_pos++] = tmp[--cnt];
}

int main() {
    int n, m;
    if (!read_int(n) || !read_int(m)) return 0;

    int la = n + 1;
    int lb = m + 1;
    int total = n + m + 1;

    vector<int> a(la), b(lb);
    for (int i = 0; i < la; ++i) read_int(a[i]);
    for (int i = 0; i < lb; ++i) read_int(b[i]);

    long long size = 1;
    while (size < (long long)total) size <<= 1;
    int sz = (int)size;

    a.resize(sz, 0);
    b.resize(sz, 0);

    ntt_init(sz);
    ntt_forward(a);
    ntt_forward(b);
    for (int i = 0; i < sz; ++i) {
        a[i] = (int)((long long)a[i] * b[i] % MOD);
    }
    ntt_inverse(a);

    for (int i = 0; i < total; ++i) {
        if (out_pos > (1 << 20) - 32) flush_out();
        if (i) out_buf[out_pos++] = ' ';
        write_int(a[i]);
    }
    out_buf[out_pos++] = '\n';
    flush_out();
    return 0;
}
