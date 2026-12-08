// UOJ 705 黄忠庆功宴
// Query: sum_{t=0}^{l-1} a[(x-1 + (k-1) + t*k) mod p]   (p prime)
// Key: any AP with diff k can be written as Y contiguous value-semgments, where
//      k == X/Y (mod p), X,Y <= sqrt(p)  [pigeonhole].  In array b_i = a[i*X mod p]
//      indices walk by +-1, so each segment is O(1) with prefix sums.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
using namespace std;
typedef long long ll;

static char ibuf[1 << 25];
static char obuf[1 << 23];

static inline int modpow(int b, int e, int m) {
    ll r = 1, x = b;
    while (e) { if (e & 1) r = r * x % m; x = x * x % m; e >>= 1; }
    return (int)r;
}

int main() {
    size_t inlen = fread(ibuf, 1, sizeof(ibuf), stdin);
    if (!inlen) return 0;
    const char *q = ibuf, *qend = ibuf + inlen;
    auto rd = [&]() -> int {
        while (q < qend && (*q < '0' || *q > '9')) ++q;
        int x = 0;
        while (q < qend && *q >= '0' && *q <= '9') { x = x * 10 + (*q - '0'); ++q; }
        return x;
    };
    int p = rd(), Q = rd();
    vector<int> a(p);
    ll total = 0;
    for (int i = 0; i < p; i++) { a[i] = rd(); total += a[i]; }

    // ---- best (X,Y) for each k : k == X * inv(Y) (mod p), X,Y <= s ----
    int s = (int)sqrt((double)p) + 1;
    if (s > p - 1) s = p - 1;
    if (s < 1) s = 1;
    vector<int> inv(s + 1);
    if (s >= 1) inv[1] = 1;
    for (int i = 2; i <= s; i++) inv[i] = (int)((ll)(p - p / i) * inv[p % i] % p);
    vector<unsigned short> bestY(p, 65535), bestX(p, 0);
    for (int X = 1; X <= s; X++) {
        for (int Y = 1; Y <= s; Y++) {
            int k1 = (int)((ll)X * inv[Y] % p);
            if (k1) {
                if (bestY[k1] > Y) { bestY[k1] = (unsigned short)Y; bestX[k1] = (unsigned short)X; }
                int k2 = p - k1;
                if (bestY[k2] > Y) { bestY[k2] = (unsigned short)Y; bestX[k2] = (unsigned short)X; }
            }
        }
    }

    // ---- read queries, plan ----
    vector<int> qk(Q), qlen(Q), qst(Q), qY(Q), qX(Q);
    vector<unsigned char> qneg(Q), qdirect(Q);
    vector<int> order;          // queries assigned to the "segment" branch
    order.reserve(Q);
    for (int i = 0; i < Q; i++) {
        int x = rd(), k = rd(), l = rd();
        int s0 = (int)(((ll)x - 1 + k - 1) % p);
        int len, st; unsigned char neg;
        if (l <= p - l) { len = l; st = s0; neg = 0; }
        else { len = p - l; st = (int)(((ll)s0 + (ll)l * k) % p); neg = 1; }
        qk[i] = k; qlen[i] = len; qst[i] = st; qneg[i] = neg;
        int Y = bestY[k], X = bestX[k];
        if (len > 0 && Y != 65535 && (int)Y < len) {
            qY[i] = Y; qX[i] = X; qdirect[i] = 0; order.push_back(i);
        } else qdirect[i] = 1;
    }

    // ---- group by X, decide whether precomputing b^X pays off ----
    vector<int> bucket(s + 1, -1), nxt(order.size()), head(s + 1, -1);
    for (size_t t = 0; t < order.size(); t++) {
        int i = order[t], X = qX[i];
        nxt[t] = head[X]; head[X] = (int)t;
    }
    vector<ll> P(p + 1);
    vector<ll> ans(Q);
    for (int X = 1; X <= s; X++) {
        if (head[X] < 0) continue;
        ll sumLen = 0, sumY = 0;
        for (int t = head[X]; t >= 0; t = nxt[t]) { int i = order[t]; sumLen += qlen[i]; sumY += qY[i]; }
        if (sumLen <= (ll)p + sumY) {          // cheaper to walk directly
            for (int t = head[X]; t >= 0; t = nxt[t]) qdirect[order[t]] = 1;
            continue;
        }
        // build prefix sums of b_i = a[(i*X) mod p]
        { int cur = 0; ll acc = 0; P[0] = 0;
          for (int i = 0; i < p; i++) { acc += a[cur]; P[i + 1] = acc; cur += X; if (cur >= p) cur -= p; } }
        int invX = modpow(X, p - 2, p);
        for (int t = head[X]; t >= 0; t = nxt[t]) {
            int i = order[t], k = qk[i], len = qlen[i], Y = qY[i];
            int step = (int)((ll)k * invX % p);
            int sp = (int)((ll)qst[i] * invX % p);
            int J = (int)((ll)Y * step % p);
            ll sum = 0;
            int R = (Y < len) ? Y : len;
            for (int r = 0; r < R; r++) {
                int cnt = (len - 1 - r) / Y + 1;
                if (J == 1) {
                    int e = sp + cnt;
                    if (e <= p) sum += P[e] - P[sp];
                    else sum += (P[p] - P[sp]) + P[e - p];
                } else {                     // descending by 1: [sp-cnt+1 .. sp]
                    int stt = sp - cnt + 1;
                    if (stt >= 0) sum += P[sp + 1] - P[stt];
                    else sum += P[sp + 1] + (P[p] - P[stt + p]);
                }
                sp += step; if (sp >= p) sp -= p;
            }
            ans[i] = qneg[i] ? total - sum : sum;
        }
    }
    // ---- direct branch ----
    for (int i = 0; i < Q; i++) {
        if (!qdirect[i]) continue;
        int len = qlen[i], cur = qst[i], k = qk[i];
        ll sum = 0;
        for (int t = 0; t < len; t++) { sum += a[cur]; cur += k; if (cur >= p) cur -= p; }
        ans[i] = qneg[i] ? total - sum : sum;
    }
    // ---- output ----
    char *op = obuf;
    for (int i = 0; i < Q; i++) {
        ll v = ans[i];
        char tmp[24]; int n = 0;
        if (!v) tmp[n++] = '0';
        while (v) { tmp[n++] = (char)('0' + v % 10); v /= 10; }
        while (n) *op++ = tmp[--n];
        *op++ = '\n';
    }
    fwrite(obuf, 1, op - obuf, stdout);
    return 0;
}
