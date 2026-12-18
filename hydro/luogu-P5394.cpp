#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static int power_mod(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return (int)res;
}

static vector<int> root_fwd;
static vector<int> root_inv;

static void ensure_roots(int n) {
    if ((int)root_fwd.size() >= n) return;
    if (root_fwd.empty()) {
        root_fwd.assign(2, 0);
        root_inv.assign(2, 0);
        root_fwd[1] = 1;
        root_inv[1] = 1;
    }
    int cur = (int)root_fwd.size();
    while (cur < n) {
        int z = power_mod(PRIMITIVE_ROOT, (MOD - 1) / (cur << 1));
        int zi = power_mod(PRIMITIVE_ROOT, MOD - 1 - (MOD - 1) / (cur << 1));
        root_fwd.resize(cur << 1);
        root_inv.resize(cur << 1);
        for (int i = cur; i < (cur << 1); i++) {
            if (i & 1) {
                root_fwd[i] = (int)((long long)root_fwd[i >> 1] * z % MOD);
                root_inv[i] = (int)((long long)root_inv[i >> 1] * zi % MOD);
            } else {
                root_fwd[i] = root_fwd[i >> 1];
                root_inv[i] = root_inv[i >> 1];
            }
        }
        cur <<= 1;
    }
}

static void ntt(vector<int> &a, bool invert) {
    int n = (int)a.size();
    ensure_roots(n);
    static vector<int> rev;
    if ((int)rev.size() != n) {
        rev.assign(n, 0);
        for (int i = 1; i < n; i++) {
            rev[i] = (rev[i >> 1] >> 1) | ((i & 1) ? (n >> 1) : 0);
        }
    }
    for (int i = 0; i < n; i++) {
        if (i < rev[i]) swap(a[i], a[rev[i]]);
    }
    const vector<int> &rts = invert ? root_inv : root_fwd;
    for (int half = 1; half < n; half <<= 1) {
        int step = half << 1;
        for (int j = 0; j < n; j += step) {
            for (int k = 0; k < half; k++) {
                int x = a[j + k];
                int y = (int)((long long)a[j + k + half] * rts[half + k] % MOD);
                int s = x + y;
                if (s >= MOD) s -= MOD;
                int d = x - y;
                if (d < 0) d += MOD;
                a[j + k] = s;
                a[j + k + half] = d;
            }
        }
    }
    if (invert) {
        int inv_n = power_mod(n, MOD - 2);
        for (int i = 0; i < n; i++) {
            a[i] = (int)((long long)a[i] * inv_n % MOD);
        }
    }
}

namespace io {
static const int BUFSIZE = 1 << 16;
static char buf[BUFSIZE];
static int pos = 0, len = 0;

static char get_char() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFSIZE, stdin);
        pos = 0;
        if (len <= 0) return 0;
    }
    return buf[pos++];
}

static int read_int() {
    char c = get_char();
    while (c < '0' || c > '9') {
        if (c == 0) return 0;
        c = get_char();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = get_char();
    }
    return x;
}

static char out_buf[1 << 23];
static int out_len = 0;

static void write_int(int x) {
    char tmp[12];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) {
        tmp[t++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (t > 0) out_buf[out_len++] = tmp[--t];
    out_buf[out_len++] = ' ';
}

static void flush_out() {
    if (out_len > 0) {
        out_buf[out_len - 1] = '\n';
        fwrite(out_buf, 1, out_len, stdout);
        out_len = 0;
    }
}
}  // namespace io

int main() {
    int n = io::read_int();
    int m = io::read_int();
    vector<int> a(n + 1), b(m + 1);
    for (int i = 0; i <= n; i++) a[i] = io::read_int() % MOD;
    for (int i = 0; i <= m; i++) b[i] = io::read_int() % MOD;

    int deg = n + m;

    vector<int> fact(deg + 1), invfact(deg + 1);
    fact[0] = 1;
    for (int i = 1; i <= deg; i++) fact[i] = (int)((long long)fact[i - 1] * i % MOD);
    invfact[deg] = power_mod(fact[deg], MOD - 2);
    for (int i = deg; i >= 1; i--) invfact[i - 1] = (int)((long long)invfact[i] * i % MOD);

    int len1 = 1;
    int need1 = (n > m ? n : m) + deg + 1;
    while (len1 < need1) len1 <<= 1;

    vector<int> fa(len1, 0), fb(len1, 0), ff(len1, 0);
    for (int i = 0; i <= n; i++) fa[i] = a[i];
    for (int i = 0; i <= m; i++) fb[i] = b[i];
    for (int i = 0; i <= deg; i++) ff[i] = invfact[i];

    ntt(fa, false);
    ntt(fb, false);
    ntt(ff, false);
    for (int i = 0; i < len1; i++) {
        fa[i] = (int)((long long)fa[i] * ff[i] % MOD);
        fb[i] = (int)((long long)fb[i] * ff[i] % MOD);
    }
    ntt(fa, true);
    ntt(fb, true);

    int len2 = 1;
    while (len2 < 2 * deg + 1) len2 <<= 1;

    vector<int> h(len2, 0), e(len2, 0);
    for (int k = 0; k <= deg; k++) {
        long long v = (long long)fa[k] * fb[k] % MOD;
        v = v * fact[k] % MOD;
        h[k] = (int)v;
        e[k] = (k & 1) ? (int)((MOD - invfact[k]) % MOD) : invfact[k];
    }

    ntt(h, false);
    ntt(e, false);
    for (int i = 0; i < len2; i++) h[i] = (int)((long long)h[i] * e[i] % MOD);
    ntt(h, true);

    for (int k = 0; k <= deg; k++) io::write_int(h[k]);
    io::flush_out();
    return 0;
}
