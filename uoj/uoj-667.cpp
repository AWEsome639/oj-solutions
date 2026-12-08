// UOJ #667 【UNR #5】提问系统
// 每个 push 选 R/B；任意时刻栈内 R 数 <= c_r, B 数 <= c_b；求 sum p_r * p_b^2。
// 关键：p_r + p_b = k（总问题数），故权值只依赖 R 的总数：
//   p_r * p_b^2 = p_r (k - p_r)^2 = k^2 p_r - 2k p_r^2 + p_r^3
// 故只需统计 0..3 阶矩。任意时刻栈内容是一条嵌套链 ⇒ 约束等价于每个节点到根的路径上
// R 数 <= c_r 且 B 数 <= c_b；depth = R+B，故状态只需记录"路径上 R 的个数" a。
// dp[v][a]：祖先（不含 v）中恰有 a 个 R 时，v 子树内合法方案 R 数的 0..3 阶矩。
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
static const int MOD = 998244353;

static inline int add2(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }

int main() {
    int K, CR, CB;
    if (scanf("%d %d %d", &K, &CR, &CB) != 3) return 0;

    vector<int> par;
    vector<vector<int> > kids;
    vector<int> stk;
    par.reserve(K); kids.reserve(K); stk.reserve(K);

    char buf[16];
    int n = 0;
    for (int i = 0; i < 2 * K; i++) {
        if (scanf("%s", buf) != 1) break;
        if (buf[0] == 'p' && buf[1] == 'u') {          // push
            int p = stk.empty() ? -1 : stk.back();
            par.push_back(p);
            kids.push_back(vector<int>());
            if (p >= 0) kids[p].push_back(n);
            stk.push_back(n);
            n++;
        } else if (!stk.empty()) {                      // pop
            stk.pop_back();
        }
    }
    if (n == 0) { printf("0\n"); return 0; }

    // 深度：父下标恒小于子下标
    vector<int> dep(n, 0);
    for (int i = 1; i < n; i++) dep[i] = (par[i] < 0 ? 0 : dep[par[i]] + 1);
    // 路径节点数 = dep+1 <= c_r + c_b，违者无解
    for (int i = 0; i < n; i++)
        if (dep[i] + 1 > CR + CB) { printf("0\n"); return 0; }

    vector<int> off(n, -1), lenv(n, 0);
    vector<int> M0, M1, M2, M3;                         // 扁平存储的四阶矩
    vector<int> g0, g1, g2, g3;                         // 子节点乘积 G（临时）

    {                                                   // 预分配，避免 vector 倍增的峰值内存
        long long tot = 0;
        for (int i = 0; i < n; i++)
            tot += min(CR, dep[i]) - max(0, dep[i] - CB) + 1;
        M0.reserve((size_t)tot); M1.reserve((size_t)tot);
        M2.reserve((size_t)tot); M3.reserve((size_t)tot);
    }

    for (int v = n - 1; v >= 0; v--) {                   // 逆前序 = 子先于父
        int d = dep[v];
        int lv = max(0, d - CB), hv = min(CR, d);        // v 的合法 a 区间
        int lc = max(0, d + 1 - CB), hc = min(CR, d + 1); // 子节点的合法 a 区间
        int L = hv - lv + 1;
        int Lc = (lc <= hc) ? (hc - lc + 1) : 0;

        // G = 各子 dp 在共同区间 [lc,hc] 上的乘积（矩的合并）
        g0.assign(Lc, 1); g1.assign(Lc, 0); g2.assign(Lc, 0); g3.assign(Lc, 0);
        if (Lc > 0) {
            for (size_t ci = 0; ci < kids[v].size(); ci++) {
                int c = kids[v][ci];
                if (lenv[c] != Lc) {                     // 子空/失配 ⇒ 全零
                    for (int i = 0; i < Lc; i++) { g0[i] = g1[i] = g2[i] = g3[i] = 0; }
                    break;
                }
                int ob = off[c];
                for (int i = 0; i < Lc; i++) {
                    int b0 = M0[ob + i], b1 = M1[ob + i], b2 = M2[ob + i], b3 = M3[ob + i];
                    int a0 = g0[i], a1 = g1[i], a2 = g2[i], a3 = g3[i];
                    ll n0 = (ll)a0 * b0 % MOD;
                    ll n1 = ((ll)a1 * b0 + (ll)a0 * b1) % MOD;
                    ll n2 = ((ll)a2 * b0 + 2LL * a1 * b1 + (ll)a0 * b2) % MOD;
                    ll n3 = ((ll)a3 * b0 + 3LL * a2 * b1 + 3LL * a1 * b2 + (ll)a0 * b3) % MOD;
                    g0[i] = (int)n0; g1[i] = (int)n1; g2[i] = (int)n2; g3[i] = (int)n3;
                }
            }
        }

        int base = (int)M0.size();
        off[v] = base; lenv[v] = L;
        M0.resize(base + L); M1.resize(base + L); M2.resize(base + L); M3.resize(base + L);
        for (int j = 0; j < L; j++) {
            int a = lv + j;
            int s0 = 0, s1 = 0, s2 = 0, s3 = 0;          // 选 R 的分支（+1 位移）
            if (a + 1 <= CR && Lc > 0) {
                int ri = (a + 1) - lc;
                if (ri >= 0 && ri < Lc) {
                    int r0 = g0[ri], r1 = g1[ri], r2 = g2[ri], r3 = g3[ri];
                    s0 = r0;
                    s1 = add2(r1, r0);
                    s2 = add2(add2(r2, 2 * r1 % MOD), r0);
                    s3 = add2(add2(add2(r3, 3LL * r2 % MOD), 3LL * r1 % MOD), r0);
                }
            }
            int b1i = 0, b2i = 0, b3i = 0, b0i = 0;      // 选 B 的分支
            if (d + 1 - a <= CB) {
                int bi = a - lc;
                if (Lc > 0 && bi >= 0 && bi < Lc) {
                    b0i = g0[bi]; b1i = g1[bi]; b2i = g2[bi]; b3i = g3[bi];
                }
            }
            M0[base + j] = add2(s0, b0i);
            M1[base + j] = add2(s1, b1i);
            M2[base + j] = add2(s2, b2i);
            M3[base + j] = add2(s3, b3i);
        }
    }

    // 各棵树的根（森林）用同一套矩合并
    int r0 = 1, r1 = 0, r2 = 0, r3 = 0;
    for (int v = 0; v < n; v++) {
        if (par[v] != -1) continue;
        if (lenv[v] != 1) { r0 = r1 = r2 = r3 = 0; break; }
        int ob = off[v];
        int b0 = M0[ob], b1 = M1[ob], b2 = M2[ob], b3 = M3[ob];
        ll n0 = (ll)r0 * b0 % MOD;
        ll n1 = ((ll)r1 * b0 + (ll)r0 * b1) % MOD;
        ll n2 = ((ll)r2 * b0 + 2LL * r1 * b1 + (ll)r0 * b2) % MOD;
        ll n3 = ((ll)r3 * b0 + 3LL * r2 * b1 + 3LL * r1 * b2 + (ll)r0 * b3) % MOD;
        r0 = (int)n0; r1 = (int)n1; r2 = (int)n2; r3 = (int)n3;
    }

    // ans = k^2 S1 - 2k S2 + S3
    ll k = K;
    ll ans = (k % MOD) * (k % MOD) % MOD * r1 % MOD;
    ans = (ans - (2 * k % MOD) * r2 % MOD + MOD) % MOD;
    ans = (ans + r3) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
