// LOJ #175 模立方根：求 x^3 ≡ a (mod p)，p 为奇素数，输出任一解，无解输出 0
// p % 3 == 2 时立方映射是双射：x = a^((2p-1)/3)
// p % 3 == 1 时用 AMM 分解：p-1 = 3^t * s，拆成 s 部分与 3^t 部分，CRT 合并
#include <cstdio>
#include <cstring>
typedef long long ll;

static char inbuf[1 << 22];
static int inlen = 0, inpos = 0;
static inline int gc() {
    if (inpos == inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return -1;
    }
    return inbuf[inpos++];
}
static ll readInt() {
    int c;
    while ((c = gc()) <= 32 && c != -1) {}
    ll v = 0;
    while (c > 32 && c != -1) { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

static ll modpow(ll a, ll e, ll p) {
    a %= p; if (a < 0) a += p;
    ll r = 1 % p;
    while (e) {
        if (e & 1) r = r * a % p;
        a = a * a % p;
        e >>= 1;
    }
    return r;
}

static ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll g = extgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

static const ll P3[20] = {1,3,9,27,81,243,729,2187,6561,19683,59049,177147,531441,1594323,
    4782969,14348907,43046721,129140163,387420489,1162261467LL};

static ll cubeRoot(ll a, ll p) {
    if (p == 3) return a % 3;
    if (p % 3 == 2) return modpow(a, (2 * p - 1) / 3, p);
    // p % 3 == 1
    if (modpow(a, (p - 1) / 3, p) != 1) return 0;   // 非三次剩余
    ll N = p - 1;
    int t = 0;
    ll s = N;
    while (s % 3 == 0) { s /= 3; t++; }
    ll p3t = P3[t];
    ll x3 = 1;
    if (t >= 2) {
        // 找 3^t 阶元素 b
        ll b = 1;
        for (ll r = 2;; r++) {
            b = modpow(r, s, p);
            if (b != 1 && modpow(b, p3t / 3, p) != 1) break;
        }
        ll omega = modpow(b, p3t / 3, p);
        ll om2 = omega * omega % p;
        // bk[j] = b^(3^j), ibk[j] = b^(-3^j)
        static ll bk[20], ibk[20];
        bk[0] = b;
        ibk[0] = modpow(b, p - 2, p);
        for (int j = 1; j < t; j++) { bk[j] = bk[j-1]*bk[j-1]%p*bk[j-1]%p; ibk[j] = ibk[j-1]*ibk[j-1]%p*ibk[j-1]%p; }
        ll cur = modpow(a, s, p);   // a_3 = b^B
        ll x = 1;
        for (int k = 0; k <= t - 2; k++) {
            ll w = cur;
            for (int q = 0; q < t - 2 - k; q++) w = w * w % p * w % p;
            int c = 0;
            if (w == omega) c = 1;
            else if (w == om2) c = 2;
            else if (w != 1) { c = 0; }
            if (c == 1) x = x * bk[k] % p;
            else if (c == 2) x = x * bk[k] % p * bk[k] % p;
            if (c == 1) cur = cur * ibk[k+1] % p;
            else if (c == 2) cur = cur * ibk[k+1] % p * ibk[k+1] % p;
        }
        x3 = x;
    }
    // s 部分的立方根: x_s = a^(3^t * inv3_s)
    ll inv3s = 1;
    if (s > 1) {
        ll yy;
        extgcd(3, s, inv3s, yy);   // 3*inv3s + s*yy = 1
        inv3s %= s; if (inv3s < 0) inv3s += s;
    }
    ll xs = (s == 1) ? 1 : modpow(a, p3t * inv3s % N, p);
    // CRT: u*3^t + v*s = 1
    ll u, v;
    extgcd(p3t, s, u, v);
    ll eu = u % N; if (eu < 0) eu += N;
    ll ev = v % N; if (ev < 0) ev += N;
    ll X = modpow(xs, eu, p) * modpow(x3, ev, p) % p;
    return X;
}

int main() {
    ll T = readInt();
    static char outbuf[1 << 22];
    int opos = 0;
    for (ll i = 0; i < T; i++) {
        ll a = readInt(), p = readInt();
        ll x = cubeRoot(a, p);
        char tmp[24];
        int len = 0;
        if (x == 0) tmp[len++] = '0';
        else { ll z = x; char rev[24]; int rl = 0; while (z) { rev[rl++] = (char)('0' + z % 10); z /= 10; } while (rl) tmp[len++] = rev[--rl]; }
        for (int j = 0; j < len; j++) {
            if (opos == (int)sizeof(outbuf)) { fwrite(outbuf, 1, opos, stdout); opos = 0; }
            outbuf[opos++] = tmp[j];
        }
        if (opos == (int)sizeof(outbuf)) { fwrite(outbuf, 1, opos, stdout); opos = 0; }
        outbuf[opos++] = '\n';
    }
    if (opos) fwrite(outbuf, 1, opos, stdout);
    return 0;
}
