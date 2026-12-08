// UOJ #76 【UR #6】懒癌  —— 标准 IO（无 .h / grader，必须写 main）
//
// 模型（题解结论，已用三个样例校验）：
//   在原可见性图的“补图” C 上：i -> j 当且仅当 i 看不出 j（i != j）。
//   一个村庄 = 把 S 中的点染黑（得病）。一次“推理步” = 取一个黑点 i，把它变白，
//   并把它的后继（i 看不见的点）任意染黑；终止 = 全白。
//   f(S) = 1 + min_{i in S} max_{T} f(T)，且 S ⊆ T => f(S) <= f(T)，
//   所以每次对后继全染黑即最优，f(S) = S 在 C 上能到达的点数。
//   能到达环的黑点永远无法结束 => 这样的点不可能得病；反复剥掉出度为 0 的点，
//   剩下的即“能到达环”的点，剥掉的那些构成一张 DAG。
//
// 统计（G = 好点集，cnt[v] = #{u in G : u 可达 v}）：
//   开枪时间之和 = sum_{nonempty S} |reach(S)|
//                = sum_v ( 2^|G| - 2^{|G|-cnt[v]} )
//   死亡狗数     = sum_v 2^{|G|-cnt[v]}    （v 得病且没有别的病狗能到达 v）
//   故 时间 = |G| * 2^|G| - 死亡数。
//
// 复杂度 O(n^2/64 + E)，n <= 3000。

#include <cstdio>
#include <cstring>
#include <cstdint>
#include <vector>
#include <queue>
#include <algorithm>

typedef long long ll;
typedef unsigned long long ull;

static const ll MOD = 998244353;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // 读入可见性矩阵（按行读成一块连续内存，避免 n 次小读取）
    std::vector<char> buf((size_t)n * (size_t)(n + 1) + 16, 0);
    {
        size_t pos = 0;
        int c;
        // 跳过空白
        while ((c = getchar()) != EOF && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) {}
        if (c != EOF) buf[pos++] = (char)c;
        while (pos < (size_t)n * (size_t)n + (size_t)n) {
            c = getchar();
            if (c == EOF) break;
            if (c == '\n' || c == '\r' || c == ' ' || c == '\t') continue;
            buf[pos++] = (char)c;
            if (pos >= (size_t)n * (size_t)n) break;
        }
    }

    // 补图 C：i -> j 当 i 看不出 j 且 i != j
    std::vector<std::vector<int> > adj(n), radj(n);
    for (int i = 0; i < n; ++i) {
        const char *row = &buf[(size_t)i * (size_t)n];
        for (int j = 0; j < n; ++j) {
            if (j != i && row[j] == '0') {
                adj[i].push_back(j);
                radj[j].push_back(i);
            }
        }
    }

    // 剥掉出度为 0 的点：剩下的是“能到达环”的点（坏点）
    std::vector<int> outdeg(n);
    std::vector<char> alive(n, 1);
    std::queue<int> q;
    for (int i = 0; i < n; ++i) {
        outdeg[i] = (int)adj[i].size();
        if (outdeg[i] == 0) q.push(i);
    }
    std::vector<int> order;   // 剥除顺序 = 好点 DAG 的逆拓扑序
    order.reserve(n);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        alive[u] = 0;
        order.push_back(u);
        for (size_t k = 0; k < radj[u].size(); ++k) {
            int p = radj[u][k];
            if (alive[p] && --outdeg[p] == 0) q.push(p);
        }
    }
    // 剩下的 alive 点 = 坏点（能到达环）

    int G = (int)order.size();   // 好点个数

    // 好点 DAG 上的可达性（bitset）。按剥除顺序处理：处理 u 时它的所有后继都已处理完
    int W = (n + 63) >> 6;
    std::vector<ull> reach((size_t)G * (size_t)W, 0ULL);
    std::vector<int> gid(n, -1);
    for (int k = 0; k < G; ++k) gid[order[k]] = k;

    for (int k = 0; k < G; ++k) {
        int u = order[k];
        ull *ru = &reach[(size_t)k * (size_t)W];
        ru[u >> 6] |= (1ULL << (u & 63));
        const std::vector<int> &su = adj[u];
        for (size_t t = 0; t < su.size(); ++t) {
            int v = su[t];
            int gv = gid[v];               // 好点的后继一定是好点
            const ull *rv = &reach[(size_t)gv * (size_t)W];
            for (int w = 0; w < W; ++w) ru[w] |= rv[w];
        }
    }

    // cnt[v] = 有多少个好点可达 v
    std::vector<int> cnt(n, 0);
    for (int k = 0; k < G; ++k) {
        const ull *ru = &reach[(size_t)k * (size_t)W];
        for (int w = 0; w < W; ++w) {
            ull x = ru[w];
            while (x) {
                int b = __builtin_ctzll(x);
                x &= x - 1;
                cnt[(w << 6) + b]++;
            }
        }
    }

    // 2 的幂
    std::vector<ll> pw(n + 1);
    pw[0] = 1;
    for (int i = 1; i <= n; ++i) pw[i] = pw[i - 1] * 2 % MOD;

    ll dead = 0;
    for (int k = 0; k < G; ++k) {
        int v = order[k];
        dead = (dead + pw[G - cnt[v]]) % MOD;
    }
    ll tim = ((ll)G % MOD) * pw[G] % MOD;
    tim = ((tim - dead) % MOD + MOD) % MOD;

    printf("%lld %lld\n", tim, dead);
    return 0;
}
