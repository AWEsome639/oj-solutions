#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static inline int hiBit(ull x){ return 63 - __builtin_clzll(x); }
static inline int loBit(ull x){ return __builtin_ctzll(x); }
struct BucketSet {
    int size, shift;
    vector<int> cnt, ver;
    vector<ull> b0, b1, b2, b3;
    int stamp;
    int cur; // current extreme index
    bool isMax;
    void init(int sz, int sh, bool mx) {
        size = sz; shift = sh; isMax = mx;
        cnt.assign(sz, 0); ver.assign(sz, 0); stamp = 0; cur = -1;
        int w0 = (sz + 63) >> 6; b0.assign(w0, 0);
        int w1 = (w0 + 63) >> 6; b1.assign(w1, 0);
        int w2 = (w1 + 63) >> 6; b2.assign(w2, 0);
        int w3 = (w2 + 63) >> 6; b3.assign(w3, 0);
    }
    inline void begin() {
        stamp++;
        fill(b0.begin(), b0.end(), 0ULL);
        fill(b1.begin(), b1.end(), 0ULL);
        fill(b2.begin(), b2.end(), 0ULL);
        fill(b3.begin(), b3.end(), 0ULL);
        cur = isMax ? -1 : -1;
    }
    inline void setBit(int idx) {
        int w0 = idx >> 6; ull bit = 1ULL << (idx & 63);
        bool was0 = (b0[w0] == 0);
        b0[w0] |= bit;
        if (!was0) return;
        int w1 = w0 >> 6; ull bit1 = 1ULL << (w0 & 63);
        bool was01 = (b1[w1] == 0);
        b1[w1] |= bit1;
        if (!was01) return;
        int w2 = w1 >> 6; ull bit2 = 1ULL << (w1 & 63);
        bool was02 = (b2[w2] == 0);
        b2[w2] |= bit2;
        if (!was02) return;
        int w3 = w2 >> 6; ull bit3 = 1ULL << (w2 & 63);
        b3[w3] |= bit3;
    }
    inline void clearBit(int idx) {
        int w0 = idx >> 6; ull bit = 1ULL << (idx & 63);
        b0[w0] &= ~bit;
        if (b0[w0] != 0) return;
        int w1 = w0 >> 6; ull bit1 = 1ULL << (w0 & 63);
        b1[w1] &= ~bit1;
        if (b1[w1] != 0) return;
        int w2 = w1 >> 6; ull bit2 = 1ULL << (w1 & 63);
        b2[w2] &= ~bit2;
        if (b2[w2] != 0) return;
        int w3 = w2 >> 6; ull bit3 = 1ULL << (w2 & 63);
        b3[w3] &= ~bit3;
    }
    inline int findPrev(int pos) const {
        if (pos < 0) return -1;
        if (pos >= size) pos = size - 1;
        int w0 = pos >> 6, bp = pos & 63;
        ull mask = b0[w0] & (bp == 63 ? ~0ULL : ((1ULL << (bp + 1)) - 1));
        if (mask) return (w0 << 6) + hiBit(mask);
        int w1 = w0 >> 6, bp1 = w0 & 63;
        if (bp1 > 0) {
            ull m1 = b1[w1] & ((1ULL << bp1) - 1);
            if (m1) { int pw0 = (w1 << 6) + hiBit(m1); return (pw0 << 6) + hiBit(b0[pw0]); }
        }
        int w2 = w1 >> 6, bp2 = w1 & 63;
        if (bp2 > 0) {
            ull m2 = b2[w2] & ((1ULL << bp2) - 1);
            if (m2) { int pw1 = (w2 << 6) + hiBit(m2); int pw0 = (pw1 << 6) + hiBit(b1[pw1]); return (pw0 << 6) + hiBit(b0[pw0]); }
        }
        int w3 = w2 >> 6, bp3 = w2 & 63;
        if (bp3 > 0) {
            ull m3 = b3[w3] & ((1ULL << bp3) - 1);
            if (m3) { int pw2 = (w3 << 6) + hiBit(m3); int pw1 = (pw2 << 6) + hiBit(b2[pw2]); int pw0 = (pw1 << 6) + hiBit(b1[pw1]); return (pw0 << 6) + hiBit(b0[pw0]); }
        }
        return -1;
    }
    inline int findNext(int pos) const {
        if (pos >= size) return -1;
        if (pos < 0) pos = 0;
        int w0 = pos >> 6, bp = pos & 63;
        ull mask = b0[w0] & (~0ULL << bp);
        if (mask) return (w0 << 6) + loBit(mask);
        int w1 = w0 >> 6, bp1 = w0 & 63;
        if (bp1 < 63) {
            ull m1 = b1[w1] & (~0ULL << (bp1 + 1));
            if (m1) { int pw0 = (w1 << 6) + loBit(m1); return (pw0 << 6) + loBit(b0[pw0]); }
        }
        int w2 = w1 >> 6, bp2 = w1 & 63;
        if (bp2 < 63) {
            ull m2 = b2[w2] & (~0ULL << (bp2 + 1));
            if (m2) { int pw1 = (w2 << 6) + loBit(m2); int pw0 = (pw1 << 6) + loBit(b1[pw1]); return (pw0 << 6) + loBit(b0[pw0]); }
        }
        int w3 = w2 >> 6, bp3 = w2 & 63;
        if (bp3 < 63) {
            ull m3 = b3[w3] & (~0ULL << (bp3 + 1));
            if (m3) { int pw2 = (w3 << 6) + loBit(m3); int pw1 = (pw2 << 6) + loBit(b2[pw2]); int pw0 = (pw1 << 6) + loBit(b1[pw1]); return (pw0 << 6) + loBit(b0[pw0]); }
        }
        return -1;
    }
    inline void pushKey(int key) {
        int idx = key + shift;
        if (ver[idx] != stamp) { ver[idx] = stamp; cnt[idx] = 0; }
        if (cnt[idx] == 0) {
            setBit(idx);
            if (isMax) { if (idx > cur) cur = idx; }
            else { if (cur < 0 || idx < cur) cur = idx; }
        }
        cnt[idx]++;
    }
    inline int topKey() const { return cur - shift; }
    inline bool empty() const { return cur < 0; }
    inline void popKey() {
        if (--cnt[cur] == 0) {
            clearBit(cur);
            cur = isMax ? findPrev(cur - 1) : findNext(cur + 1);
        }
    }
};
static int n; static vector<int> a;
static BucketSet ql, qr;
static ll calc(int x) {
    int tagl = 0, tagr = 0;
    ll val = 0;
    ql.begin(); qr.begin();
    for (int i = 0; i < n; i++) { ql.pushKey(x); qr.pushKey(x); }
    for (int i = 1; i <= n; i++) {
        tagl += a[i] - 1;
        tagr += a[i];
        int lp = ql.topKey() + tagl;
        int rp = qr.topKey() + tagr;
        if (lp <= 0 && 0 <= rp) {
            ql.pushKey(-tagl);
            qr.pushKey(-tagr);
        } else if (lp > 0) {
            val += lp;
            ql.popKey();
            ql.pushKey(-tagl); ql.pushKey(-tagl);
            qr.pushKey(lp - tagr);
        } else {
            val -= rp;
            ql.pushKey(rp - tagl);
            qr.popKey();
            qr.pushKey(-tagr); qr.pushKey(-tagr);
        }
    }
    while (!ql.empty()) {
        int lp = ql.topKey() + tagl; ql.popKey();
        if (lp <= x) break;
        val += (ll)lp - x;
    }
    while (!qr.empty()) {
        int rp = qr.topKey() + tagr; qr.popKey();
        if (rp >= x) break;
        val += (ll)x - rp;
    }
    return val;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(0);
    int T; if (!(cin >> T)) return 0;
    while (T--) {
        cin >> n;
        a.assign(n + 1, 0);
        int suma = 0;
        for (int i = 1; i <= n; i++) { cin >> a[i]; suma += a[i]; }
        int shift = 8 * n + 2048;
        int sz = 16 * n + 4096;
        ql.init(sz, shift, true);
        qr.init(sz, shift, false);
        int L = -suma, R = suma, res = 0;
        while (L <= R) {
            int mid = L + (R - L) / 2;
            ll c1 = calc(mid), c2 = calc(mid + 1);
            if (c1 < c2) { res = mid; R = mid - 1; }
            else L = mid + 1;
        }
        cout << calc(res) << "\n";
    }
    return 0;
}
