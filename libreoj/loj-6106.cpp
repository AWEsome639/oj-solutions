#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

static const int MAXNODE = 2100005;
static ll tkey[MAXNODE];
static ll tsum[MAXNODE];
static int tlc[MAXNODE], trc[MAXNODE], tsz[MAXNODE], tcnt[MAXNODE];
static uint32_t tpri[MAXNODE];
static int totNodes = 0;
static ull rngState = 0x9e3779b97f4a7c15ULL;

static inline uint32_t nextRand() {
    rngState += 0x9e3779b97f4a7c15ULL;
    ull z = rngState;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    z = z ^ (z >> 31);
    return (uint32_t)z;
}
inline int getsz(int t) { return t ? tsz[t] : 0; }
inline ll getsum(int t) { return t ? tsum[t] : 0; }
inline void pull(int t) {
    tsz[t] = getsz(tlc[t]) + getsz(trc[t]) + tcnt[t];
    tsum[t] = getsum(tlc[t]) + getsum(trc[t]) + tkey[t] * (ll)tcnt[t];
}
int newNode(ll key, int cnt) {
    int t = ++totNodes;
    tkey[t] = key; tcnt[t] = cnt; tsz[t] = cnt; tsum[t] = key * (ll)cnt;
    tlc[t] = trc[t] = 0; tpri[t] = nextRand();
    return t;
}
int mergeTreap(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    if (tpri[a] < tpri[b]) {
        trc[a] = mergeTreap(trc[a], b);
        pull(a);
        return a;
    } else {
        tlc[b] = mergeTreap(a, tlc[b]);
        pull(b);
        return b;
    }
}
void splitLess(int t, ll k, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    if (tkey[t] < k) {
        a = t;
        splitLess(trc[t], k, trc[a], b);
        pull(a);
    } else {
        b = t;
        splitLess(tlc[t], k, a, tlc[b]);
        pull(b);
    }
}
void splitLE(int t, ll k, int &a, int &b) {
    if (!t) { a = b = 0; return; }
    if (tkey[t] <= k) {
        a = t;
        splitLE(trc[t], k, trc[a], b);
        pull(a);
    } else {
        b = t;
        splitLE(tlc[t], k, a, tlc[b]);
        pull(b);
    }
}
int insertCount(int t, ll key, int cnt) {
    if (cnt <= 0) return t;
    int a, b, mid, right;
    splitLess(t, key, a, b);
    splitLE(b, key, mid, right);
    if (mid) {
        tcnt[mid] += cnt;
        pull(mid);
    } else {
        mid = newNode(key, cnt);
    }
    return mergeTreap(mergeTreap(a, mid), right);
}
ll prefixStored(int t, int rk) {
    if (!t || rk <= 0) return 0;
    int ls = getsz(tlc[t]);
    if (rk <= ls) return prefixStored(tlc[t], rk);
    ll res = getsum(tlc[t]);
    int rem = rk - ls;
    int take = tcnt[t] < rem ? tcnt[t] : rem;
    res += tkey[t] * (ll)take;
    rem -= take;
    if (rem > 0) res += prefixStored(trc[t], rem);
    return res;
}
int truncateTreap(int t, int k) {
    if (!t || k <= 0) return 0;
    int ls = getsz(tlc[t]);
    if (k <= ls) {
        return truncateTreap(tlc[t], k);
    }
    if (k < ls + tcnt[t]) {
        tcnt[t] = k - ls;
        trc[t] = 0;
        pull(t);
        return t;
    }
    trc[t] = truncateTreap(trc[t], k - ls - tcnt[t]);
    pull(t);
    return t;
}

struct FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ]; int pos, len;
    FastInput(): pos(0), len(0) {}
    inline int gc() {
        if (pos >= len) { len = (int)fread(buf, 1, SZ, stdin); pos = 0; if (len <= 0) return -1; }
        return buf[pos++];
    }
    inline ll readLong() {
        int c = gc();
        while (c <= ' ' && c != -1) c = gc();
        int sign = 1;
        if (c == '-') { sign = -1; c = gc(); }
        ll x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
        return x * sign;
    }
};

int main() {
    FastInput in;
    int n = (int)in.readLong();
    ll k = in.readLong();
    int root = 0;
    ll offset = 0;
    int dead = 0;
    string out;
    out.reserve((size_t)n * 4);
    char numbuf[32];
    for (int i = 1; i <= n; ++i) {
        ll v = in.readLong();
        ll c = v - 1;
        if (c < 0) c = 0;
        bool fail = false;
        ll needLL = 0, ztakeLL = 0, ptakeLL = 0;
        ll cost = 0;
        if (c > (ll)(i - 1)) {
            fail = true;
        } else {
            ll alive = (ll)(i - 1 - dead);
            int posSize = getsz(root);
            ll z = alive - (ll)posSize;
            if (z < 0) z = 0;
            needLL = c > (ll)dead ? c - (ll)dead : 0;
            if (needLL > alive) fail = true;
            else {
                ztakeLL = z < needLL ? z : needLL;
                ptakeLL = needLL - ztakeLL;
                if (ptakeLL > (ll)posSize) fail = true;
                else {
                    int ptake = (int)ptakeLL;
                    ll sumStored = ptake ? prefixStored(root, ptake) : 0;
                    ll sumP = sumStored + offset * (ll)ptake;
                    cost = needLL + sumP;
                    if (cost > k) fail = true;
                }
            }
        }
        if (fail) {
            dead++;
            out += "-1\n";
        } else {
            int ztake = (int)ztakeLL;
            int ptake = (int)ptakeLL;
            root = truncateTreap(root, ptake);
            offset += 1;
            if (ztake > 0) root = insertCount(root, 1 - offset, ztake);
            ll rem = k - cost;
            if (rem > 0) root = insertCount(root, rem - offset, 1);
            dead = 0;
            int len = 0;
            if (rem == 0) numbuf[len++] = '0';
            else {
                ll x = rem;
                while (x > 0) { numbuf[len++] = (char)('0' + x % 10); x /= 10; }
            }
            while (len--) out += numbuf[len];
            out += '\n';
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
