// UOJ #763 树哈希
// 题意: 以 1 为根, 问这棵树的 n 棵子树(每个点一棵, 以该点为根) 中最多能选出多少棵互不同构
//       => 等价于统计 n 棵子树里"不同构类"的个数
// 做法: 自底向上的多重集哈希. 对点 u:
//         h(u) = 1 + Σ_{v ∈ son(u)} f(h(v))     (64 位无符号回绕加法)
//       多重集用"随机值求和"表示 -> 与儿子顺序无关, 无需排序, 整体 O(n)
//       用两条独立随机种子的 64 位链组成 128 位指纹, 碰撞概率可忽略
//       种子取 mt19937_64(steady_clock + random_device), 满足题面"不要固定模数"的提示
// 规模 n <= 1e6 -> 全程迭代, 不递归
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>

namespace io {
static const int BUFS = 1 << 16;
static char buf[BUFS];
static int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFS, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = neg ? -x : x;
    return true;
}
} // namespace io

typedef unsigned long long u64;

static u64 seedA, seedB;

static inline u64 splitmix(u64 x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
static inline u64 mixA(u64 x) { return splitmix(x ^ seedA); }
static inline u64 mixB(u64 x) { return splitmix(x ^ seedB); }

int main() {
    {
        std::random_device rd;
        u64 a = ((u64)rd() << 32) ^ (u64)rd();
        u64 b = (u64)std::chrono::steady_clock::now().time_since_epoch().count();
        std::mt19937_64 rng(a ^ b ^ 0x5DEECE66DULL);
        seedA = rng();
        seedB = rng() | 1ULL;
    }

    int n;
    if (!io::readInt(n)) return 0;
    if (n <= 0) { std::printf("0\n"); return 0; }
    if (n == 1) { std::printf("1\n"); return 0; }

    int m = n - 1;
    // CSR 建图
    std::vector<int> deg((size_t)n + 2, 0);
    std::vector<int> eu((size_t)m), ev((size_t)m);
    for (int i = 0; i < m; ++i) {
        int a, b;
        if (!io::readInt(a)) { m = i; break; }
        io::readInt(b);
        eu[i] = a; ev[i] = b;
        if (a >= 1 && a <= n) ++deg[a];
        if (b >= 1 && b <= n) ++deg[b];
    }
    std::vector<int> start((size_t)n + 2, 0);
    for (int v = 1; v <= n; ++v) start[v + 1] = start[v] + deg[v];
    std::vector<int> adj((size_t)start[n + 1], 0);
    {
        std::vector<int> cur(start.begin(), start.end());
        for (int i = 0; i < m; ++i) {
            adj[cur[eu[i]]++] = ev[i];
            adj[cur[ev[i]]++] = eu[i];
        }
    }
    std::vector<int>().swap(deg);
    std::vector<int>().swap(eu);
    std::vector<int>().swap(ev);

    // 迭代 DFS 求 parent 与 BFS/DFS 序
    std::vector<int> parent((size_t)n + 1, -1), order((size_t)n);
    int tail = 0;
    order[tail++] = 1;
    parent[1] = 0;
    for (int i = 0; i < tail; ++i) {
        int u = order[i];
        for (int k = start[u]; k < start[u + 1]; ++k) {
            int v = adj[k];
            if (parent[v] == -1) { parent[v] = u; order[tail++] = v; }
        }
    }

    // 逆序自底向上算哈希
    std::vector<u64> h1((size_t)n + 1, 0), h2((size_t)n + 1, 0);
    for (int i = tail - 1; i >= 0; --i) {
        int u = order[i];
        u64 s1 = 1ULL, s2 = 1ULL;
        for (int k = start[u]; k < start[u + 1]; ++k) {
            int v = adj[k];
            if (parent[v] == u) {
                s1 += mixA(h1[v]);
                s2 += mixB(h2[v]);
            }
        }
        h1[u] = s1;
        h2[u] = s2;
    }

    // 统计不同 (h1,h2) 的个数
    std::vector<std::pair<u64, u64> > keys((size_t)tail);
    for (int i = 0; i < tail; ++i) keys[(size_t)i] = std::make_pair(h1[order[i]], h2[order[i]]);
    std::sort(keys.begin(), keys.end());
    long long ans = 0;
    for (size_t i = 0; i < keys.size(); ++i)
        if (i == 0 || keys[i] != keys[i - 1]) ++ans;

    std::printf("%lld\n", ans);
    return 0;
}
