// LOJ-2491 「BJOI2018」求和
// 树上前缀和：pref[k][v] = 根到 v（含）路径上 depth^k 之和 mod 998244353。
// 询问 (u,v,k) 答案 = pref[u]+pref[v]-pref[lca]-pref[par[lca]]。
// n,m<=3e5, k<=50；LCA 用倍增，预处理 50*n 个前缀。
#include <cstdio>
#include <vector>
using namespace std;

static const int MOD = 998244353;
static const int LOG = 20; // 2^19 > 3e5

static char ibuf[1 << 22];
static int ilen = 0, ipos = 0;
static inline int readInt() {
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) return 0;
        }
        if (ibuf[ipos] >= '0' && ibuf[ipos] <= '9') break;
        ++ipos;
    }
    int x = 0;
    while (true) {
        if (ipos >= ilen) {
            ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
            ipos = 0;
            if (ilen <= 0) break;
        }
        char c = ibuf[ipos];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
        ++ipos;
    }
    return x;
}

static char obuf[1 << 22];
static int olen = 0;
static inline void writeInt(int x) {
    if (x == 0) {
        if (olen + 1 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
        obuf[olen++] = '0';
        return;
    }
    char tmp[12];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    if (olen + t + 1 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    while (t > 0) obuf[olen++] = tmp[--t];
}
static inline void writeChar(char c) {
    if (olen + 1 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    obuf[olen++] = c;
}

int main() {
    int n = readInt();
    if (n <= 0) return 0;
    vector<int> head(n + 1, -1), nxt(2 * (n + 1)), to(2 * (n + 1));
    int ec = 0;
    for (int i = 1; i < n; ++i) {
        int a = readInt(), b = readInt();
        to[ec] = b; nxt[ec] = head[a]; head[a] = ec++;
        to[ec] = a; nxt[ec] = head[b]; head[b] = ec++;
    }

    vector<int> depth(n + 1, 0), par(n + 1, 0), order;
    order.reserve(n);
    vector<int> stk;
    stk.reserve(n);
    stk.push_back(1);
    par[1] = 0;
    depth[1] = 0;
    vector<char> seen(n + 1, 0);
    seen[1] = 1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!seen[v]) {
                seen[v] = 1;
                par[v] = u;
                depth[v] = depth[u] + 1;
                stk.push_back(v);
            }
        }
    }

    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    for (int v = 1; v <= n; ++v) up[0][v] = par[v];
    for (int j = 1; j < LOG; ++j)
        for (int v = 1; v <= n; ++v)
            up[j][v] = up[j - 1][up[j - 1][v]];

    const int KMAX = 50;
    vector<vector<int>> pref(KMAX + 1, vector<int>(n + 1, 0));
    for (int idx = 0; idx < (int)order.size(); ++idx) {
        int v = order[idx];
        long long d = depth[v];
        long long p = 1;
        int pv = par[v];
        for (int k = 1; k <= KMAX; ++k) {
            p = p * d % MOD;
            int val = pref[k][pv] + (int)p;
            if (val >= MOD) val -= MOD;
            pref[k][v] = val;
        }
    }

    int m = readInt();
    for (int q = 0; q < m; ++q) {
        int u = readInt(), v = readInt(), k = readInt();
        int a = u, b = v;
        if (depth[a] < depth[b]) { int t = a; a = b; b = t; }
        int diff = depth[a] - depth[b];
        for (int j = 0; j < LOG; ++j)
            if (diff & (1 << j)) a = up[j][a];
        int l;
        if (a == b) {
            l = a;
        } else {
            for (int j = LOG - 1; j >= 0; --j) {
                if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
            }
            l = par[a];
        }
        long long ans = (long long)pref[k][u] + pref[k][v] - pref[k][l] - pref[k][par[l]];
        ans %= MOD;
        if (ans < 0) ans += MOD;
        writeInt((int)ans);
        writeChar('\n');
    }
    if (olen > 0) fwrite(obuf, 1, olen, stdout);
    return 0;
}
