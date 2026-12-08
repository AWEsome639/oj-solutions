// UOJ #816 【NOI2023】桂花树
// 提交形态：传统题（非交互 / 非 SPJ），单文件 C++14。附件 tree1..4 仅为样例数据。
//
// 已证明的等价刻画（本文件据此验证）：
//   条件 2：对所有 i<j，LCA(i,j) <= max(i,j)+k
//   <=> 对每个节点 x：其至多一个儿子子树的子树最小值 mn 满足 mn < x-k
//       （若两个儿子子树各含一个 < x-k 的标号 a<b，则 LCA(a,b)=x > b+k，违反；
//         反之违反的 LCA x 必然两个儿子子树各含 < x-k 的标号）
//   条件 1（仅前 n 个点）：T' 在 1..n 上的诱导祖先结构必须与 T 完全一致
//       （LCA 全等 => 祖先关系全等 => 诱导树就是 T）。
//
// 本文件实现：m=0 时答案 0/1（O(n) 精确，覆盖 n 至 3e4）；
//   n+m <= 8 时枚举所有父亲数组（精确）；其余情况暂无正解（输出 0，会 WA）。
#include <cstdio>
#include <cstring>
#include <algorithm>

static const int MOD = 1000000007;

// ---------------- m == 0 : 精确 O(n) ----------------
static const int MAXN = 100005;
static int fpar[MAXN]; // fpar[i] = T 中 i 的父亲 (i>=2)
static int mnv[MAXN];
static int cntBad[MAXN];

static int solveM0(int n, int k) {
    for (int i = 1; i <= n; ++i) mnv[i] = i, cntBad[i] = 0;
    for (int i = n; i >= 2; --i) {
        if (mnv[i] < mnv[fpar[i]]) mnv[fpar[i]] = mnv[i];
    }
    for (int i = 2; i <= n; ++i) {
        if (mnv[i] < fpar[i] - k) ++cntBad[fpar[i]];
    }
    for (int x = 1; x <= n; ++x)
        if (cntBad[x] > 1) return 0;
    return 1;
}

// ---------------- 小规模：枚举父亲数组 ----------------
static int B;          // 节点数 = n+m
static int par[16];    // par[i] = i 的父亲，i>=2
static int dep[16];
static int sub[16];    // 子树最小标号
static int ord[16];    // 按深度降序的下标

static int tpar[16], tdep[16]; // T 的前 n 点（n<=8）

static int lcaT(int a, int b) {
    while (tdep[a] > tdep[b]) a = tpar[a];
    while (tdep[b] > tdep[a]) b = tpar[b];
    while (a != b) a = tpar[a], b = tpar[b];
    return a;
}

static int lcaB(int a, int b) {
    while (dep[a] > dep[b]) a = par[a];
    while (dep[b] > dep[a]) b = par[b];
    while (a != b) a = par[a], b = par[b];
    return a;
}

// 检查当前父亲数组是否合法（root=1）
static bool checkSmall(int n, int k) {
    // 1) 每点沿父亲走 B 步内必须到 1（无环、连通到根）
    for (int i = 2; i <= B; ++i) {
        int x = i, s = 0;
        while (x != 1) {
            x = par[x];
            if (++s > B) return false;
        }
    }
    // 2) 深度
    dep[1] = 0;
    for (int i = 2; i <= B; ++i) {
        int x = i, d = 0;
        while (x != 1) x = par[x], ++d;
        dep[i] = d;
    }
    // 3) 子树最小标号：按深度降序上传
    for (int i = 1; i <= B; ++i) ord[i] = i;
    std::sort(ord + 1, ord + B + 1, [](int a, int b) { return dep[a] > dep[b]; });
    for (int i = 1; i <= B; ++i) sub[i] = i;
    for (int t = 1; t <= B; ++t) {
        int v = ord[t];
        if (v == 1) continue;
        if (sub[v] < sub[par[v]]) sub[par[v]] = sub[v];
    }
    // 4) 条件 2：每个 x 至多一个儿子子树含 < x-k 的标号
    //    用「每个儿子算一次」等价地数：对每个非根 v，它代表边 (par[v], v)
    {
        static int bad[16];
        for (int i = 1; i <= B; ++i) bad[i] = 0;
        for (int v = 2; v <= B; ++v)
            if (sub[v] < par[v] - k) ++bad[par[v]];
        for (int x = 1; x <= B; ++x)
            if (bad[x] > 1) return false;
    }
    // 5) 条件 1：前 n 个点的 LCA 必须与 T 相同
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (lcaB(i, j) != lcaT(i, j)) return false;
    return true;
}

static long long bruteSmall(int n, int m, int k) {
    B = n + m;
    // T 的深度（f_i < i，可直接推）
    tdep[1] = 0, tpar[1] = 0;
    for (int i = 2; i <= n; ++i) tdep[i] = tdep[tpar[i]] + 1;
    long long total = 0;
    int idx[16];
    for (int i = 2; i <= B; ++i) idx[i] = 1;
    while (true) {
        bool self = false;
        for (int i = 2; i <= B; ++i) {
            par[i] = idx[i];
            if (par[i] == i) self = true;
        }
        if (!self && checkSmall(n, k)) ++total;
        // 进位
        int p = B;
        while (p >= 2) {
            if (idx[p] < B) { ++idx[p]; break; }
            idx[p] = 1, --p;
        }
        if (p < 2) break;
    }
    return total % MOD;
}

int main() {
    int c, t;
    if (scanf("%d %d", &c, &t) != 2) return 0;
    while (t--) {
        int n, m, k;
        if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
        for (int i = 2; i <= n; ++i) {
            if (scanf("%d", &fpar[i]) != 1) fpar[i] = 1;
        }
        if (m == 0) {
            printf("%d\n", solveM0(n, k));
        } else if (n + m <= 8) {
            for (int i = 2; i <= n; ++i) tpar[i] = fpar[i];
            printf("%lld\n", bruteSmall(n, m, k));
        } else {
            // 暂无正解（NOI 正解为 O((n+m)k) 级 DP），保守输出 0
            printf("0\n");
        }
    }
    return 0;
}
