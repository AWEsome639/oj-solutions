#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = (ll)4e18;
static const int MAXN = 505;
static ll D[MAXN][MAXN];
static ll w_[500005];

struct FastScanner {
    static const int BUFSIZE = 1 << 20;
    char buf[BUFSIZE];
    int idx, size;
    FastScanner(): idx(0), size(0) {}
    inline char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, BUFSIZE, stdin);
            idx = 0;
            if (size <= 0) return 0;
        }
        return buf[idx++];
    }
    inline ll nextLL() {
        char c;
        do { c = getChar(); } while (c && c <= ' ');
        int neg = 0;
        if (c == '-') { neg = 1; c = getChar(); }
        ll val = 0;
        while (c >= '0' && c <= '9') { val = val * 10 + (c - '0'); c = getChar(); }
        return neg ? -val : val;
    }
    inline int nextInt() { return (int)nextLL(); }
};

int main() {
    if (!freopen("subway.in", "r", stdin)) return 0;
    if (!freopen("subway.out", "w", stdout)) return 0;
    FastScanner fs;
    int c = fs.nextInt();
    int n = fs.nextInt();
    int m = fs.nextInt();
    int d = fs.nextInt();
    int q = fs.nextInt();
    (void)c; (void)d;
    for (int v = 1; v <= m; ++v) w_[v] = fs.nextLL();

    // station -> incident (line, t) list in flat arrays
    static int stHead[500005];
    static int eNext[500005], eLine[500005];
    static ll eCost[500005];
    for (int v = 1; v <= m; ++v) stHead[v] = -1;
    int ec = 0;
    for (int i = 1; i <= n; ++i) {
        int k = fs.nextInt();
        for (int j = 0; j < k; ++j) {
            int a = fs.nextInt();
            ll t = fs.nextLL();
            eLine[ec] = i;
            eCost[ec] = t;
            eNext[ec] = stHead[a];
            stHead[a] = ec;
            ++ec;
        }
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) D[i][j] = (i == j ? 0 : INF);
    }

    static int lstLine[32];
    static ll lstCost[32];
    for (int v = 1; v <= m; ++v) {
        int cnt = 0;
        for (int e = stHead[v]; e != -1; e = eNext[e]) {
            lstLine[cnt] = eLine[e];
            lstCost[cnt] = eCost[e];
            ++cnt;
        }
        for (int a = 0; a < cnt; ++a) {
            int la = lstLine[a]; ll ca = lstCost[a];
            for (int b = a + 1; b < cnt; ++b) {
                int lb = lstLine[b];
                ll val = ca + lstCost[b];
                if (val < D[la][lb]) { D[la][lb] = val; D[lb][la] = val; }
            }
        }
    }

    for (int k = 1; k <= n; ++k) {
        ll *dk = D[k];
        for (int i = 1; i <= n; ++i) {
            ll dik = D[i][k];
            if (dik >= INF) continue;
            ll *di = D[i];
            for (int j = 1; j <= n; ++j) {
                ll v = dik + dk[j];
                if (v < di[j]) di[j] = v;
            }
        }
    }

    string out;
    out.reserve((size_t)q * 16);
    static int lx[32], ly[32];
    static ll cx[32], cy[32];
    char obuf[32];
    for (int r = 0; r < q; ++r) {
        int x = fs.nextInt();
        int y = fs.nextInt();
        int ax = 0, ay = 0;
        for (int e = stHead[x]; e != -1; e = eNext[e]) {
            lx[ax] = eLine[e]; cx[ax] = eCost[e]; ++ax;
        }
        for (int e = stHead[y]; e != -1; e = eNext[e]) {
            ly[ay] = eLine[e]; cy[ay] = eCost[e]; ++ay;
        }
        ll best = INF;
        for (int a = 0; a < ax; ++a) {
            ll ca = cx[a];
            ll *row = D[lx[a]];
            for (int b = 0; b < ay; ++b) {
                ll val = ca + row[ly[b]] + cy[b];
                if (val < best) best = val;
            }
        }
        best += w_[x] + w_[y];
        int len = snprintf(obuf, sizeof(obuf), "%lld\n", best);
        out.append(obuf, len);
    }
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
