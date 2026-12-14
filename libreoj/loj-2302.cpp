#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
// NOI2017 integer.  Store x in signed 62-bit limbs a[] (each limb can be
// negative).  A small index tree (bitset) tracks nonzero limbs so that the
// nearest nonzero lower limb can be found in O(log n); its sign tells whether
// the queried limb is borrowed from below.  Addition only needs to normalize
// from the touched limb upward (two iterations when no carry, few more when
// carrying through quotients).
struct FastIn {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int p, n;
    FastIn() : p(0), n(0) {}
    inline char gc() {
        if (p >= n) { n = (int)fread(buf, 1, SZ, stdin); p = 0; if (n <= 0) return 0; }
        return buf[p++];
    }
    bool readInt(ll &x) {
        char c = gc();
        while (c && c != '-' && (c < '0' || c > '9')) c = gc();
        if (!c) return false;
        bool neg = false;
        if (c == '-') { neg = true; c = gc(); }
        ll v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
        x = neg ? -v : v;
        return true;
    }
} fin;

static const int LT = 62;
static const int ST = 30;
static const ll Base = (1LL << LT);
static int dlt;
static ll a[500005];

struct BitsetTree {
    bitset<1 << 20> f;
    inline void ins(int x) {
        x += dlt;
        while (!f[x]) { f[x] = 1; x >>= 1; }
    }
    inline void del(int x) {
        x += dlt;
        while (f[x]) {
            f[x] = 0;
            if (f[x ^ 1]) return;
            x >>= 1;
        }
    }
    inline int pre(int x) {
        if (!x) return -1;
        x += dlt - 1;
        if (f[x]) return x - dlt;
        while (x > 1) {
            if ((x & 1) && f[x ^ 1]) break;
            x >>= 1;
        }
        x ^= 1;
        if (!x) return -1;
        while (x < dlt) {
            x <<= 1;
            if (f[x ^ 1]) x ^= 1;
        }
        return x - dlt;
    }
} ds;

static inline void upd(int x, ll v) {
    if (!v) return;
    if (!a[x]) ds.ins(x);
    a[x] += v;
    if (!a[x]) ds.del(x);
}
static void inc(int x, int t) {
    bool sig = false;
    if (x < 0) { sig = true; x = -x; }
    int bl = t / LT;
    int wid = LT * (bl + 1) - t;
    if (wid > ST) wid = ST;
    ll mask = (1LL << wid) - 1;
    ll low = (ll)x & mask;
    int sh = t - bl * LT;
    if (sig) {
        upd(bl, -(low << sh));
        upd(bl + 1, -(ll)(x >> wid));
    } else {
        upd(bl, low << sh);
        upd(bl + 1, (ll)(x >> wid));
    }
    ll tmp = 0;
    int fl = 0;
    do {
        upd(bl, tmp);
        tmp = a[bl] / Base;
        upd(bl, -Base * tmp);
        ++bl;
        ++fl;
    } while (fl < 2 || tmp);
}
static inline bool qry(int x) {
    int bl = x / LT, off = x % LT;
    int p = ds.pre(bl);
    if (p >= 0 && a[p] < 0) return (((a[bl] - 1) >> off) & 1LL) != 0;
    return ((a[bl] >> off) & 1LL) != 0;
}

int main() {
    ll n;
    if (!fin.readInt(n)) return 0;
    ll t1, t2, t3;
    fin.readInt(t1); fin.readInt(t2); fin.readInt(t3);
    for (dlt = 1; dlt <= (int)(n >> 1) + 1; dlt <<= 1) ;
    string out;
    out.reserve((size_t)n * 2 + 16);
    for (ll i = 0; i < n; ++i) {
        ll op, x;
        if (!fin.readInt(op)) break;
        fin.readInt(x);
        if (op == 1) {
            ll b;
            fin.readInt(b);
            inc((int)x, (int)b);
        } else {
            out.push_back(qry((int)x) ? '1' : '0');
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
