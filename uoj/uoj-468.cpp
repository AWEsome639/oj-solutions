// UOJ #468  minimax
// 模型：
//  设 v(u) 为整棵树在原权值(i=叶子编号)下的值，W = v(1)。
//  唯一见证叶 = 编号为 W 的叶子。
//  对集合 S，能改根的充要条件是根的可达值区间 [lo,hi] 离开 W：
//    E_raise = min E 使 hi(1) > W ,  E_lower = min E 使 lo(1) < W
//  w(S) = min(E_raise, E_lower)，不可行记 n。
//  阈值化后：
//    hi(1) > W  <=>  OR(奇层)/AND(偶层) 树上，叶子"真" = (编号>W) 或 (编号∈S 且 编号>W-E)
//    lo(1) < W  <=>  AND(奇层)/OR(偶层) 树上，叶子"真" = (编号<W) 或 (编号∈S 且 编号<=W+E-1)
//  => 两个条件只共享叶子 W，其余叶子集合互不相交 -> 可分解计数。
//  记 A(E,b)=#(S∩{叶子<W}) 使 raise 在预算 E 失败(叶子W 是否在 S 由 b 定)，
//     B(E,b) 对称。则 F(E)=#(w>E)=A(E,0)B(E,0)+A(E,1)B(E,1)，
//  cnt[k]=F(k-1)-F(k) (k<n), cnt[n]=F(n-1)-1(去掉空集)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <vector>
#include <algorithm>
using namespace std;
static const long long MOD = 998244353;

int n, L, R;
vector<int> par_, ord_, dep_;
vector<vector<int>> ch;
vector<char> isLeaf;
vector<int> vval;
int W;
vector<long long> pw2;

struct Solver {
    // typ[u]: 0 => OR(取子节点"假数"求积=f)，1 => AND(取子节点"真数"求积=g)
    vector<char> typ;
    vector<long long> f, g, prodF, prodG, contrib;
    vector<int> zcF, zcG, V;   // 零个数 / 活跃叶子数
    vector<int> activeStep;    // 该叶子在哪一步被激活（-1 表示不属于本方向/永不变）
    vector<int> schedAt;       // bucket: 本步要激活的叶子

    void build(int dir) {
        int N = n + 1;
        typ.assign(N, 0); f.assign(N, 0); g.assign(N, 0);
        prodF.assign(N, 1); prodG.assign(N, 1);
        zcF.assign(N, 0); zcG.assign(N, 0); V.assign(N, 0);
        contrib.assign(N, 0);
        for (int u = 1; u <= n; u++) {
            // dir=0(raise): 奇层 = max 节点 = OR ; dir=1(lower): 奇层 = AND
            int odd = (dep_[u] & 1);
            typ[u] = (dir == 0) ? (odd ? 0 : 1) : (odd ? 1 : 0);
        }
    }
    // 按初态(全部 const)自底向上算一遍
    void initConst(long long fv, long long gv) {
        for (int i = (int)ord_.size() - 1; i >= 0; i--) {
            int u = ord_[i];
            if (isLeaf[u]) { f[u] = fv; g[u] = gv; V[u] = 0; }
            else {
                long long pf = 1, pg = 1; int zf = 0, zg = 0; int sv = 0;
                for (int c : ch[u]) {
                    sv += V[c];
                    if (typ[u] == 0) { if (f[c] == 0) zf++; else pf = pf * f[c] % MOD; }
                    else { if (g[c] == 0) zg++; else pg = pg * g[c] % MOD; }
                }
                V[u] = sv; prodF[u] = pf; zcF[u] = zf; prodG[u] = pg; zcG[u] = zg;
                if (typ[u] == 0) { f[u] = zf ? 0 : pf; g[u] = (pw2[V[u]] - f[u] + MOD) % MOD; }
                else { g[u] = zg ? 0 : pg; f[u] = (pw2[V[u]] - g[u] + MOD) % MOD; }
                for (int c : ch[u]) contrib[c] = (typ[u] == 0) ? f[c] : g[c];
            }
        }
    }
    static long long mpow(long long a, long long e) {
        long long r = 1; a %= MOD;
        while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
        return r;
    }
    void setLeaf(int u, long long nf, long long ng) { f[u] = nf; g[u] = ng; }
    // 把叶子 u 从 const-false 变成 var，并向上传播
    void activate(int u) {
        setLeaf(u, 1, 1); V[u] = 1;
        int cur = u;
        while (true) {
            int p = par_[cur];
            if (p == 0) break;
            V[p] = V[p] + 1;
            // 从 p 的乘积中移除旧贡献
            long long oldc = contrib[cur];
            if (typ[p] == 0) {
                if (oldc == 0) zcF[p]--; else prodF[p] = prodF[p] * mpow(oldc, MOD - 2) % MOD;
            } else {
                if (oldc == 0) zcG[p]--; else prodG[p] = prodG[p] * mpow(oldc, MOD - 2) % MOD;
            }
            long long newc = (typ[p] == 0) ? f[cur] : g[cur];
            if (typ[p] == 0) {
                if (newc == 0) zcF[p]++; else prodF[p] = prodF[p] * newc % MOD;
            } else {
                if (newc == 0) zcG[p]++; else prodG[p] = prodG[p] * newc % MOD;
            }
            contrib[cur] = newc;
            long long oldf = f[p];
            if (typ[p] == 0) { f[p] = zcF[p] ? 0 : prodF[p]; g[p] = (pw2[V[p]] - f[p] + MOD) % MOD; }
            else { g[p] = zcG[p] ? 0 : prodG[p]; f[p] = (pw2[V[p]] - g[p] + MOD) % MOD; }
            if (f[p] == oldf && cur != u) { /* 仍要更新上级乘积，故不早停 */ }
            cur = p;
            if (p == 1) break;
        }
    }
};

// 把节点 u 的 (f,g[,V]) 设为新值并向上传播；dV = 活跃叶子增量
static void propagate(Solver& S, int u, long long nf, long long ng, int dV) {
    S.f[u] = nf; S.g[u] = ng; S.V[u] += dV;
    int cur = u;
    while (cur != 1) {
        int p = par_[cur];
        S.V[p] += dV;
        long long oldc = S.contrib[cur];
        if (S.typ[p] == 0) { if (oldc == 0) S.zcF[p]--; else S.prodF[p] = S.prodF[p] * Solver::mpow(oldc, MOD - 2) % MOD; }
        else { if (oldc == 0) S.zcG[p]--; else S.prodG[p] = S.prodG[p] * Solver::mpow(oldc, MOD - 2) % MOD; }
        long long newc = (S.typ[p] == 0) ? S.f[cur] : S.g[cur];
        if (S.typ[p] == 0) { if (newc == 0) S.zcF[p]++; else S.prodF[p] = S.prodF[p] * newc % MOD; }
        else { if (newc == 0) S.zcG[p]++; else S.prodG[p] = S.prodG[p] * newc % MOD; }
        S.contrib[cur] = newc;
        if (S.typ[p] == 0) { S.f[p] = S.zcF[p] ? 0 : S.prodF[p]; S.g[p] = (pw2[S.V[p]] - S.f[p] + MOD) % MOD; }
        else { S.g[p] = S.zcG[p] ? 0 : S.prodG[p]; S.f[p] = (pw2[S.V[p]] - S.g[p] + MOD) % MOD; }
        cur = p;
    }
}

// 返回 arr[E] = #(该侧叶子子集) 使 eval 在预算 E 失败 (叶子W 状态由 b 决定)
// dir 0 = raise: 变量 = 叶子<W，窗口 (W-E,W]；dir 1 = lower: 变量 = 叶子>W，窗口 [W,W+E-1]
vector<long long> runDir(int dir, int b) {
    vector<long long> res(n, 0);
    Solver S; S.build(dir);
    vector<char> side(n + 1, 0);
    int sideCnt = 0;
    for (int u = 1; u <= n; u++) if (isLeaf[u]) {
        if (dir == 0) { if (u < W) { side[u] = 1; sideCnt++; } }
        else { if (u > W) { side[u] = 1; sideCnt++; } }
    }
    long long fF = 1, fG = 0, fT = 0, fGt = 1; (void)fF; (void)fG; (void)fT; (void)fGt;
    for (int u = 1; u <= n; u++) if (isLeaf[u]) {
        if (u == W) { S.f[u] = 1; S.g[u] = 0; }          // 叶子W 先按 b=0 / E=0 取 const-false
        else if (side[u]) { S.f[u] = 1; S.g[u] = 0; }    // 本侧：const-false
        else { S.f[u] = 0; S.g[u] = 1; }                 // 另一侧：const-true
        S.V[u] = 0;
    }
    for (int i = (int)ord_.size() - 1; i >= 0; i--) {
        int u = ord_[i];
        if (isLeaf[u]) continue;
        long long pf = 1, pg = 1; int zf = 0, zg = 0, sv = 0;
        for (int c : ch[u]) {
            sv += S.V[c];
            if (S.typ[u] == 0) { if (S.f[c] == 0) zf++; else pf = pf * S.f[c] % MOD; }
            else { if (S.g[c] == 0) zg++; else pg = pg * S.g[c] % MOD; }
        }
        S.V[u] = sv; S.prodF[u] = pf; S.zcF[u] = zf; S.prodG[u] = pg; S.zcG[u] = zg;
        if (S.typ[u] == 0) { S.f[u] = zf ? 0 : pf; S.g[u] = (pw2[S.V[u]] - S.f[u] + MOD) % MOD; }
        else { S.g[u] = zg ? 0 : pg; S.f[u] = (pw2[S.V[u]] - S.g[u] + MOD) % MOD; }
        for (int c : ch[u]) S.contrib[c] = (S.typ[u] == 0) ? S.f[c] : S.g[c];
    }
    vector<vector<int>> bucket(n + 1);
    for (int u = 1; u <= n; u++) if (isLeaf[u] && side[u]) {
        int step = (dir == 0) ? (W - u + 1) : (u - W + 1);
        if (step < 1) step = 1;
        if (step <= n - 1) bucket[step].push_back(u);
    }
    long long inact = sideCnt;
    res[0] = S.f[1] % MOD * Solver::mpow(2, inact) % MOD;   // E=0 叶子W 恒 const-false
    for (int E = 1; E <= n - 1; E++) {
        if (E == 1 && b == 1) propagate(S, W, 0, 1, 0);      // 预算>=1 时叶子W 必可达 => const-true
        for (int u : bucket[E]) { propagate(S, u, 1, 1, 1); inact--; }  // const-false -> var
        res[E] = S.f[1] % MOD * Solver::mpow(2, inact) % MOD;
    }
    return res;
}

int main() {
    if (scanf("%d %d %d", &n, &L, &R) != 3) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v; if (scanf("%d %d", &u, &v) != 2) return 0;
        adj[u].push_back(v); adj[v].push_back(u);
    }
    pw2.assign(n + 2, 1);
    for (int i = 1; i <= n + 1; i++) pw2[i] = pw2[i - 1] * 2 % MOD;
    par_.assign(n + 1, 0); dep_.assign(n + 1, 0);
    ch.assign(n + 1, {}); isLeaf.assign(n + 1, 0);
    ord_.clear(); ord_.reserve(n);
    vector<char> vis(n + 1, 0);
    ord_.push_back(1); vis[1] = 1; dep_[1] = 1;
    for (size_t i = 0; i < ord_.size(); i++) {
        int u = ord_[i];
        for (int w : adj[u]) if (!vis[w]) { vis[w] = 1; par_[w] = u; dep_[w] = dep_[u] + 1; ch[u].push_back(w); ord_.push_back(w); }
    }
    for (int u = 1; u <= n; u++) if (ch[u].empty()) isLeaf[u] = 1;
    vval.assign(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        int u = ord_[i];
        if (isLeaf[u]) vval[u] = u;
        else if (dep_[u] & 1) { int m = 0; for (int c : ch[u]) m = max(m, vval[c]); vval[u] = m; }
        else { int m = INT_MAX; for (int c : ch[u]) m = min(m, vval[c]); vval[u] = m; }
    }
    W = vval[1];
    vector<long long> A0 = runDir(0, 0), A1 = runDir(0, 1), B0 = runDir(1, 0), B1 = runDir(1, 1);
    vector<long long> F(n, 0);
    for (int E = 0; E <= n - 1; E++) F[E] = (A0[E] * B0[E] + A1[E] * B1[E]) % MOD;
    vector<long long> ans(n + 2, 0);
    for (int k = 1; k <= n - 1; k++) ans[k] = (F[k - 1] - F[k] + MOD) % MOD;
    ans[n] = (F[n - 1] - 1 + MOD) % MOD;
    for (int k = L; k <= R; k++) printf("%lld%c", ans[k], k == R ? '\n' : ' ');
    return 0;
}
