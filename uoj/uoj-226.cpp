// UOJ #226 【UR #15】奥林匹克环城马拉松
//
// 题意：n 点 m 对边（第 i 对有 t_i 条互不相同的无向道路），连通且 m<=n，
//       求"欧拉回路"的条数：序列 = 经过道路编号+方向；相同当且仅当序列相同或
//       循环移位后相同（旋转等价；方向不同视为不同路线）。mod 998244353。
//
// 模型（推导见 uoj-226.md）：
//   m<=n 且连通 => 图只能是树(m=n-1) 或 单环(m=n)。
// 记 k_v = deg(v)/2。总条数
//     A = (∏_v (k_v-1)!) * Σ_{欧拉定向 ρ} [ ∏_e C(t_e, a_e(ρ)) ] * t_w(D_ρ)
//   其中 a_e 为边 e 的 t_e 条拷贝中沿"正向"的条数，t_w 为指向根 w 的内向树个数。
//   · 树：流守恒唯一（每棵桥必须 s_e=t_e/2 条各向，故 t_e 必须偶），
//         t_w = ∏_e s_e  =>  A = ∏(k_v-1)! · ∏_e C(t_e,s_e)·s_e
//   · 单环：环上定向差一个环流 λ（所有环边同奇偶），桥边仍 s_e=t_e/2；
//         t_w(λ) = (∏_{桥} s_e) · Σ_{j=0}^{L-1} (∏_{i>j} a_i)(∏_{i<j} b_i)
//         A = ∏(k_v-1)! · ∏_{桥} C(t_e,s_e)s_e · Σ_λ ∏_{环i} C(t_i,a_i) · t_w(λ)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
static const int MOD = 998244353;
static const int MAXN = 1000;    // n <= 1000
static const int MAXT = 10000;   // t_i <= 1e4

static int n, m;
static int eu[MAXN + 5], ev[MAXN + 5], et[MAXN + 5];
static ll degSum[MAXN + 5];

static vector<int> fact, invfact;

static ll modpow(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

// 组合数 C(t,a)，t <= MAXT
static inline ll comb(int t, int a) {
    if (a < 0 || a > t) return 0;
    return (ll)fact[t] * invfact[a] % MOD * invfact[t - a] % MOD;
}

// ---------------- DSU ----------------
static int dsuPar[MAXN + 5];
static int dsuFind(int x) {
    while (dsuPar[x] != x) { dsuPar[x] = dsuPar[dsuPar[x]]; x = dsuPar[x]; }
    return x;
}

// 生成森林（用于取环 / 判环边）
static vector<pair<int, int> > tadj[MAXN + 5];  // (neighbor, edge id)
static vector<int> compVert[MAXN + 5];          // 连通分量顶点表（按 DSU 根）

int main() {
    // ---------- 读入（只读 stdin） ----------
    if (scanf("%d %d", &n, &m) != 2) abort();
    if (n < 1 || n > MAXN) abort();          // 超限
    if (m < 0 || m > n) abort();             // 超限
    for (int i = 0; i < m; i++) {
        if (scanf("%d %d %d", &eu[i], &ev[i], &et[i]) != 3) abort();
        if (eu[i] < 1 || eu[i] > n) abort(); // 超限
        if (ev[i] < 1 || ev[i] > n) abort(); // 超限
        if (eu[i] == ev[i]) abort();         // 保证 v_i != u_i
        if (et[i] < 1 || et[i] > MAXT) abort();
    }

    ll Eedge = 0;
    for (int i = 0; i < m; i++) {
        degSum[eu[i]] += et[i];
        degSum[ev[i]] += et[i];
        Eedge += et[i];
    }

    // n == 1 且无边：空路线
    if (Eedge == 0) {
        printf("1\n");
        return 0;
    }

    // ---------- 连通性 ----------
    for (int v = 1; v <= n; v++) dsuPar[v] = v;
    int comps = n;
    for (int i = 0; i < m; i++) {
        int a = dsuFind(eu[i]), b = dsuFind(ev[i]);
        if (a != b) { dsuPar[a] = b; comps--; }
    }
    if (comps != 1) { printf("0\n"); return 0; }  // 不连通 => 无单一路线

    // ---------- 欧拉条件：所有度偶 ----------
    for (int v = 1; v <= n; v++) {
        if (degSum[v] & 1LL) { printf("0\n"); return 0; }
    }

    // ---------- 阶乘表 ----------
    int maxK = 0;                       // max k_v = deg/2
    for (int v = 1; v <= n; v++) {
        int k = (int)(degSum[v] / 2);
        if (k > maxK) maxK = k;
    }
    int maxNeed = max(MAXT, maxK);
    fact.assign(maxNeed + 1, 1);
    for (int i = 1; i <= maxNeed; i++) fact[i] = (ll)fact[i - 1] * i % MOD;
    invfact.assign(MAXT + 1, 1);
    {
        vector<int> invt(MAXT + 1, 1);
        invt[MAXT] = (int)modpow(fact[MAXT], MOD - 2);
        for (int i = MAXT; i >= 1; i--) invt[i - 1] = (ll)invt[i] * i % MOD;
        for (int i = 0; i <= MAXT; i++) invfact[i] = invt[i];
    }

    // ---------- 建生成森林 + 找唯一非树边 ----------
    for (int v = 1; v <= n; v++) dsuPar[v] = v;
    int backEdge = -1, backCnt = 0;
    for (int i = 0; i < m; i++) {
        int a = dsuFind(eu[i]), b = dsuFind(ev[i]);
        if (a != b) {
            dsuPar[a] = b;
            tadj[eu[i]].push_back(make_pair(ev[i], i));
            tadj[ev[i]].push_back(make_pair(eu[i], i));
        } else {
            backEdge = i;
            backCnt++;
        }
    }

    vector<char> isCycle(m, 0);

    // ---------- 树：m == n-1 ----------
    if (backCnt == 0) {
        if (m != n - 1) { printf("0\n"); return 0; }
        ll ans = 1;
        for (int i = 0; i < m; i++) {
            if (et[i] & 1) { printf("0\n"); return 0; }  // 桥必须偶数度
            int s = et[i] / 2;
            ans = ans * comb(et[i], s) % MOD;
            ans = ans * s % MOD;
        }
        for (int v = 1; v <= n; v++) {
            int k = (int)(degSum[v] / 2);
            ans = ans * fact[k - 1] % MOD;
        }
        printf("%lld\n", ans);
        return 0;
    }

    // ---------- 单环：m == n，恰好一条非树边 ----------
    if (backCnt != 1 || m != n) { printf("0\n"); return 0; }

    // 在生成树上求 backEdge 两端之间的路径 => 环的顶点序列 x_0..x_k
    int s0 = eu[backEdge], t0 = ev[backEdge];
    vector<int> prevV(n + 1, -1), prevE(n + 1, -1);
    vector<int> stk;
    stk.push_back(s0);
    prevV[s0] = 0;
    while (!stk.empty()) {
        int x = stk.back(); stk.pop_back();
        for (size_t q = 0; q < tadj[x].size(); q++) {
            int y = tadj[x][q].first, id = tadj[x][q].second;
            if (prevV[y] == -1) {
                prevV[y] = x;
                prevE[y] = id;
                stk.push_back(y);
            }
        }
    }
    if (prevV[t0] == -1) { printf("0\n"); return 0; }

    vector<int> cycV;   // x_0=s0, x_1, ..., x_k=t0
    for (int x = t0; x != 0; x = prevV[x]) cycV.push_back(x);
    reverse(cycV.begin(), cycV.end());
    int L = (int)cycV.size();     // 环的边数 = 点数

    vector<int> cycT;  // 环上各边重数，顺序：E_i 连接 x_i 与 x_{i+1}
    for (int i = 0; i + 1 < L; i++) {
        int id = prevE[cycV[i + 1]];
        isCycle[id] = 1;
        cycT.push_back(et[id]);
    }
    isCycle[backEdge] = 1;
    cycT.push_back(et[backEdge]);

    // 桥边贡献
    ll ans = 1;
    for (int i = 0; i < m; i++) {
        if (isCycle[i]) continue;
        if (et[i] & 1) { printf("0\n"); return 0; }
        int s = et[i] / 2;
        ans = ans * comb(et[i], s) % MOD;
        ans = ans * s % MOD;
    }
    // ∏ (k_v - 1)!
    for (int v = 1; v <= n; v++) {
        int k = (int)(degSum[v] / 2);
        ans = ans * fact[k - 1] % MOD;
    }

    // 环边同奇偶检查
    int parity = cycT[0] & 1, minT = cycT[0];
    for (int i = 0; i < L; i++) {
        if ((cycT[i] & 1) != parity) { printf("0\n"); return 0; }
        if (cycT[i] < minT) minT = cycT[i];
    }

    // Σ_λ ∏ C(t_i, a_i) · t_w(λ)
    vector<int> av(L), bv(L);
    vector<ll> sufA(L + 1);
    ll lamSum = 0;
    for (int lam = -minT; lam <= minT; lam += 2) {
        if (((lam % 2) + 2) % 2 != parity) continue;
        ll prodC = 1;
        for (int i = 0; i < L; i++) {
            int a = (cycT[i] + lam) / 2;
            int b = (cycT[i] - lam) / 2;
            av[i] = a; bv[i] = b;
            prodC = prodC * comb(cycT[i], a) % MOD;
        }
        sufA[L] = 1;
        for (int i = L - 1; i >= 0; i--) sufA[i] = sufA[i + 1] * av[i] % MOD;
        ll tw = 0, pre = 1;
        for (int j = 0; j < L; j++) {
            tw = (tw + sufA[j + 1] * pre) % MOD;
            pre = pre * bv[j] % MOD;
        }
        lamSum = (lamSum + prodC * tw) % MOD;
    }

    ans = ans * lamSum % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
