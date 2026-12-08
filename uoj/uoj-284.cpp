// UOJ #284 快乐游戏鸡  (标准 IO, 需 main)
//
// 模型: 每次死亡后回到 s; 第 D 次死亡(D=0..)需走到某点 u 使 w[u] > D,
// 花费 dist(s,u); s,t 上的程序猿被忽略 => 只统计子树(s)\{s} 内的点。
// D* = 路径 (s,t) 内部结点的 max w = 需要的死亡次数。
// 答案 = L + sum_{D=0}^{D*-1} c(D),  c(D) = min{ dist(s,u) : u in subtree(s)\{s}, w[u]>D }
//      = L + sum_{k=0}^{K-1} (D* - M_k),   M_0=0, M_k = max{w[u] : dist(s,u)<=k},
//        K = min{ k : M_k >= D* }  (必有 K <= L-1: 路径上有 w=D* 的内部点)
// 关键裁剪: 因 c(D) <= L-1 恒成立(路径给出见证), 偏移 >= L 的点永不需要 => 只扫 dist <= L-1。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;

static int n, q;
static std::vector<int> wv, par1, dep, tin, tout, eul;
static std::vector<int> head, nxt, to;

// ---- fast input ----
static char *ibuf; static size_t ipos, ilen;
static inline int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    int sgn = 1; if (ipos < ilen && ibuf[ipos] == '-') { sgn = -1; ipos++; }
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return x * sgn;
}

int main() {
    ibuf = (char*)malloc(1 << 25); // 32MB
    ilen = fread(ibuf, 1, 1 << 25, stdin);
    ipos = 0;

    n = readInt();
    wv.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) wv[i] = readInt();
    par1.assign(n + 1, 0);
    head.assign(n + 1, -1); nxt.assign(n, -1); to.assign(n, 0);
    dep.assign(n + 1, 0);
    int ec = 0;
    for (int i = 2; i <= n; i++) {
        int p = readInt();
        par1[i] = p;
        dep[i] = dep[p] + 1;
        to[ec] = i; nxt[ec] = head[p]; head[p] = ec; ec++;
    }

    // preorder: tin/tout/eul (subtree = contiguous range)
    tin.assign(n + 1, 0); tout.assign(n + 1, 0); eul.assign(n, 0);
    {
        std::vector<int> it(n + 1), stk;
        stk.reserve(n);
        for (int i = 1; i <= n; i++) it[i] = head[i];
        int timer = 0;
        tin[1] = timer; eul[timer++] = 1;
        stk.push_back(1);
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u] == -1) { tout[u] = timer - 1; stk.pop_back(); continue; }
            int e = it[u]; it[u] = nxt[e];
            int v = to[e];
            tin[v] = timer; eul[timer++] = v;
            stk.push_back(v);
        }
    }

    // binary lifting: up[k][v], mx[k][v] = max w over v, up(v), ..., up^{2^k-1}(v)
    int LOG = 1; while ((1 << LOG) <= n) LOG++;
    std::vector<std::vector<int> > up(LOG, std::vector<int>(n + 1, 0)), mx(LOG, std::vector<int>(n + 1, 0));
    for (int v = 1; v <= n; v++) { up[0][v] = par1[v]; mx[0][v] = wv[v]; }
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= n; v++) {
            int m = up[k - 1][v];
            up[k][v] = up[k - 1][m];
            int a = mx[k - 1][v], b = mx[k - 1][m];
            mx[k][v] = a > b ? a : b;
        }
    }

    std::vector<int> best(n + 2, 0), touched;
    touched.reserve(1024);

    q = readInt();
    // output buffer
    std::vector<char> obuf; obuf.reserve((size_t)q * 20 + 16);
    char tmp[24];

    for (int qi = 0; qi < q; qi++) {
        int s = readInt(), t = readInt();
        int L = dep[t] - dep[s];
        if (L <= 0) { obuf.push_back('0'); obuf.push_back('\n'); continue; }
        if (L == 1) { obuf.push_back('1'); obuf.push_back('\n'); continue; }

        // D* = max w over internal path nodes (depth in [dep[s]+1, dep[t]-1])
        int Dstar = 0, cur = par1[t], rem = L - 1;
        for (int k = LOG - 1; k >= 0; k--) {
            if ((rem >> k) & 1) {
                if (mx[k][cur] > Dstar) Dstar = mx[k][cur];
                cur = up[k][cur];
                rem -= (1 << k);
            }
        }

        // scan subtree(s), only dist <= L-1 (skip deeper subtrees via tout)
        int ds = dep[s], dt = dep[t];
        touched.clear();
        for (int idx = tin[s]; idx <= tout[s];) {
            int u = eul[idx];
            if (dep[u] >= dt) { idx = tout[u] + 1; continue; }
            if (dep[u] > ds) {
                int off = dep[u] - ds;
                if (wv[u] > best[off]) { if (best[off] == 0) touched.push_back(off); best[off] = wv[u]; }
            }
            idx++;
        }
        std::sort(touched.begin(), touched.end());
        ll sum = 0; int curM = 0, startK = 0;
        for (size_t j = 0; j < touched.size(); j++) {
            int o = touched[j];
            if (curM >= Dstar) break;
            int cnt = o - startK;
            sum += (ll)cnt * (ll)(Dstar - curM);
            if (best[o] > curM) curM = best[o];
            startK = o;
        }
        for (size_t j = 0; j < touched.size(); j++) best[touched[j]] = 0;

        ll ans = (ll)L + sum;
        int len = 0;
        if (ans == 0) tmp[len++] = '0';
        while (ans > 0) { tmp[len++] = char('0' + (int)(ans % 10)); ans /= 10; }
        while (len > 0) obuf.push_back(tmp[--len]);
        obuf.push_back('\n');
    }
    fwrite(obuf.data(), 1, obuf.size(), stdout);
    return 0;
}
