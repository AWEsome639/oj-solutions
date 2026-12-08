// LOJ 3037 「JOISC 2019 Day3」开关游戏 (Lamps)
//
// 把每个操作看成一条"区间 + 类型"（ON=置 1，OFF=置 0，TOG=取反），按时间顺序施加。
// 关键：某个位置 i 的最终值只由"覆盖 i 的那些操作按时间顺序折叠"决定。
// 于是扫描线 DP：状态 = 当前仍然开着（覆盖当前位置）的操作在时间序上的有序表。
//
// 结论（对 n<=8 的全量对拍零误差）：
//   * 有序表长度只需 <= 2：任何更长的链在"值"上都等价于 <= 2 条的链
//     （最后一个置值操作之前的一切都被覆盖；其后的取反至多两条，且 T,T 相消）。
//   * 相邻的同值置值操作可合并、相邻的两个 TOG 可相消，所以状态只有
//       () (0) (1) (T) (0,1) (0,T) (1,0) (1,T) (T,0) (T,1)  共 10 个。
//   * 相邻位置之间：把上一个表里的若干条"关掉"（免费），再新开若干条（每条 1），
//     新开的可以插到时间序的任意位置 —— 所以转移代价 = |v| - LCS(u,v)。
//   * 每个位置要求 fold(s_i, 状态) == t_i。
// 复杂度 O(n * 10 * 5)，n <= 1e6。
#include <bits/stdc++.h>
using namespace std;

static const int INF = 1e9;

int main() {
    static char buf[1 << 23];
    size_t total = fread(buf, 1, sizeof(buf) - 1, stdin);
    buf[total] = 0;
    char *p = buf;

    auto nextInt = [&]() -> long long {
        while (*p && !isdigit((unsigned char)*p) && *p != '-') ++p;
        int sg = 1;
        if (*p == '-') { sg = -1; ++p; }
        long long v = 0;
        while (isdigit((unsigned char)*p)) v = v * 10 + (*p++ - '0');
        return v * sg;
    };

    long long n = nextInt();
    if (n <= 0) { puts("0"); return 0; }

    // 两条 01 串
    static char A[1 << 21], B[1 << 21];
    auto nextStr = [&](char *dst, long long expect) -> long long {
        while (*p && *p != '0' && *p != '1') ++p;
        long long k = 0;
        while (*p == '0' || *p == '1') { if (k < expect) dst[k] = (*p == '1'); ++k; ++p; }
        return min(k, expect);
    };
    nextStr(A, n);
    nextStr(B, n);

    // 10 个状态：标签 0=ON(置1), 1=OFF(置0), 2=TOG(取反)
    vector<vector<int>> sts;
    sts.push_back({});
    sts.push_back({0});
    sts.push_back({1});
    sts.push_back({2});
    int pairLabels[6][2] = {{0, 1}, {0, 2}, {1, 0}, {1, 2}, {2, 0}, {2, 1}};
    for (auto &pr : pairLabels) sts.push_back({pr[0], pr[1]});

    const int S = (int)sts.size();

    auto fold = [&](int idx, int sval) -> int {
        int v = sval;
        for (int lab : sts[idx]) {
            if (lab == 2) v ^= 1;
            else v = lab;
        }
        return v;
    };

    auto lcs = [&](const vector<int> &a, const vector<int> &b) -> int {
        int m = (int)a.size(), q = (int)b.size();
        int t[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
        for (int i = m - 1; i >= 0; --i)
            for (int j = q - 1; j >= 0; --j)
                t[i][j] = (a[i] == b[j]) ? 1 + t[i + 1][j + 1]
                                         : max(t[i + 1][j], t[i][j + 1]);
        return t[0][0];
    };

    vector<vector<int>> cost(S, vector<int>(S));
    for (int u = 0; u < S; ++u)
        for (int v = 0; v < S; ++v)
            cost[u][v] = (int)sts[v].size() - lcs(sts[u], sts[v]);

    // 对 4 种 (s,t) 组合，哪些状态合法

    int okList[2][2][S];
    int okCnt[2][2];
    for (int sv = 0; sv < 2; ++sv)
        for (int tv = 0; tv < 2; ++tv) {
            okCnt[sv][tv] = 0;
            for (int v = 0; v < S; ++v)
                if (fold(v, sv) == tv) okList[sv][tv][okCnt[sv][tv]++] = v;
        }

    vector<int> dp(S, INF), ndp(S, INF);
    dp[0] = 0;   // 还没开任何操作
    for (long long i = 0; i < n; ++i) {
        int sv = A[i] & 1, tv = B[i] & 1;
        for (int v = 0; v < S; ++v) ndp[v] = INF;
        int *lst = okList[sv][tv];
        int cnt = okCnt[sv][tv];
        for (int k = 0; k < cnt; ++k) {
            int v = lst[k];
            int best = INF;
            for (int u = 0; u < S; ++u) {
                int cur = dp[u] + cost[u][v];
                if (cur < best) best = cur;
            }
            ndp[v] = best;
        }
        dp.swap(ndp);
    }

    int ans = INF;
    for (int v = 0; v < S; ++v) ans = min(ans, dp[v]);
    printf("%d\n", ans);
    return 0;
}
