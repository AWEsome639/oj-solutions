#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int BS = 1 << 15;   /* block size for exponent table */
static const int BS2 = 1 << 13;  /* number of blocks: BS*BS2 = 2^28 > 2*10^8 */
static const ll CAPV = 1000000007LL;

static int n, m;
static ll P, C;

static vector<ll> mods;   /* phi chain: mods[0]=P, mods[L]=1 */
static int L;
static int STABLE;        /* after STABLE updates a value never changes again */
static vector<vector<int> > smallT, largeT;

static vector<int> a0v;   /* initial value of each position */
static vector<int> cntv;  /* how many times the position was updated (capped) */
static vector<int> valv;  /* current value mod P */
static vector<int> Etab;  /* Etab[i*(STABLE+1)+d] = min(tower_d, CAPV) */

static vector<int> sumv, mnv;

/* ---------- fast input ---------- */
static char ibuf[1 << 20];
static int ilen, ipos;
static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

/* ---------- fast output ---------- */
static char obuf[1 << 20];
static int olen;
static inline void oc(char c) {
    if (olen >= (1 << 20) - 1) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    obuf[olen++] = c;
}
static void writeInt(int x) {
    char tmp[16];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) oc(tmp[--t]);
    oc('\n');
}

static ll phiOf(ll x) {
    ll r = x, i;
    for (i = 2; i * i <= x; ++i) {
        if (x % i == 0) {
            r = r / i * (i - 1);
            while (x % i == 0) x /= i;
        }
    }
    if (x > 1) r = r / x * (x - 1);
    return r;
}

/* C^x mod mods[j], exponent x < 2^28 */
static inline int powC(int x, int j) {
    ll mo = mods[j];
    if (mo == 1) return 0;
    ll a = smallT[j][x & (BS - 1)];
    ll b = largeT[j][(x >> 15) & (BS2 - 1)];
    return (int)((a * b) % mo);
}

/* value of the tower after k applications of (x -> C^x) at position idx */
static int computeValue(int idx) {
    int k = cntv[idx];
    const int *E = &Etab[(size_t)idx * (STABLE + 1)];
    int jb = (k <= L) ? k : L;
    ll v;
    if (jb >= L) v = 0;                      /* modulus 1 */
    else v = (ll)a0v[idx] % mods[jb];
    for (int jj = jb - 1; jj >= 0; --jj) {
        int d0 = k - jj - 1;                 /* exponent is tower of depth d0 */
        ll x = v;
        if (E[d0] >= mods[jj + 1]) x += mods[jj + 1];
        v = powC((int)x, jj);
    }
    return (int)v;
}

static void build(int node, int l, int r) {
    if (l == r) {
        valv[l] = (int)((ll)a0v[l] % P);
        sumv[node] = valv[l];
        mnv[node] = cntv[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    sumv[node] = (int)(((ll)sumv[node << 1] + sumv[node << 1 | 1]) % P);
    mnv[node] = min(mnv[node << 1], mnv[node << 1 | 1]);
}

static void update(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return;
    if (mnv[node] >= STABLE) return;         /* every value frozen already */
    if (l == r) {
        if (cntv[l] < STABLE) ++cntv[l];
        valv[l] = computeValue(l);
        sumv[node] = valv[l];
        mnv[node] = cntv[l];
        return;
    }
    int mid = (l + r) >> 1;
    update(node << 1, l, mid, ql, qr);
    update(node << 1 | 1, mid + 1, r, ql, qr);
    sumv[node] = (int)(((ll)sumv[node << 1] + sumv[node << 1 | 1]) % P);
    mnv[node] = min(mnv[node << 1], mnv[node << 1 | 1]);
}

static int query(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return sumv[node];
    int mid = (l + r) >> 1;
    int a = query(node << 1, l, mid, ql, qr);
    int b = query(node << 1 | 1, mid + 1, r, ql, qr);
    return (int)(((ll)a + b) % P);
}

int main() {
    n = readInt();
    m = readInt();
    if (n < 0) n = 0;
    P = readInt();
    C = readInt();
    if (P < 1) P = 1;
    if (C < 1) C = 1;

    mods.push_back(P);
    while (mods.back() != 1) mods.push_back(phiOf(mods.back()));
    L = (int)mods.size() - 1;
    STABLE = L + 2;
    if (STABLE < 1) STABLE = 1;

    smallT.assign(L, vector<int>());
    largeT.assign(L, vector<int>());
    for (int j = 0; j < L; ++j) {
        ll mo = mods[j];
        if (mo == 1) continue;
        smallT[j].resize(BS);
        smallT[j][0] = (int)(1 % mo);
        for (int i = 1; i < BS; ++i)
            smallT[j][i] = (int)((ll)smallT[j][i - 1] * C % mo);
        ll cBS = (ll)smallT[j][BS - 1] * C % mo;
        largeT[j].resize(BS2);
        largeT[j][0] = (int)(1 % mo);
        for (int t = 1; t < BS2; ++t)
            largeT[j][t] = (int)((ll)largeT[j][t - 1] * cBS % mo);
    }

    a0v.resize(n);
    cntv.assign(n, 0);
    valv.assign(n, 0);
    Etab.assign((size_t)n * (STABLE + 1), 0);
    for (int i = 0; i < n; ++i) {
        a0v[i] = readInt();
        if (a0v[i] < 0) a0v[i] = 0;
        int *E = &Etab[(size_t)i * (STABLE + 1)];
        E[0] = a0v[i];
        for (int d = 1; d <= STABLE; ++d) {
            if (C == 1) { E[d] = 1; continue; }
            ll prev = E[d - 1];
            if (prev >= 60) { E[d] = (int)CAPV; continue; }
            ll v = 1;
            bool cap = false;
            for (ll t = 0; t < prev; ++t) {
                v *= C;
                if (v >= CAPV) { v = CAPV; cap = true; break; }
            }
            (void)cap;
            E[d] = (int)v;
        }
    }

    if (n > 0) {
        sumv.assign((size_t)4 * n + 4, 0);
        mnv.assign((size_t)4 * n + 4, 0);
        build(1, 0, n - 1);
    }

    for (int q = 0; q < m; ++q) {
        int t = readInt();
        if (t < 0) break;
        int l = readInt();
        int r = readInt();
        if (l < 0 || r < 0) continue;
        --l; --r;
        if (l > r) { int tmp = l; l = r; r = tmp; }
        if (l < 0) l = 0;
        if (r > n - 1) r = n - 1;
        if (l > r) continue;
        if (t == 0) {
            if (n > 0) update(1, 0, n - 1, l, r);
        } else {
            int ans = (n > 0) ? query(1, 0, n - 1, l, r) : 0;
            writeInt(ans);
        }
    }
    if (olen > 0) fwrite(obuf, 1, olen, stdout);
    return 0;
}
