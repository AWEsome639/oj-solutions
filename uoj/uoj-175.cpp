// UOJ #175. 新年的网警
//
// 模型（先写模型再写码）：
//   真实时间向量 = T + d(s,·)，只有源头 s 自己的口供可以任意（可撒谎 x），其他人必须真话。
//   给定口供后，"可能的源头" 集合 = { s' : 存在 T' 使对所有 v != s' 有 t_v = T' + d(s',v) }。
//   s 永远是候选（T'=T 且 x 自由）；x 只影响 s 自己的那条等式，故可自由取来"配合"某个 s'。
//   ⇒ s 安全 ⟺ 存在 s' != s，使得 d(s,v)-d(s',v) 在 V\{s,s'} 上为常数 D。
//   取 s--s' 最短路 s'=w0..wk=s：内部点 wa(0<a<k) 给出 D=k-2a 必须全部相等 ⇒ k<=2；
//   k=2 ⇒ D=0 ⇒ N(s)=N(s')（false twins）；k=1 ⇒ D∈{1,0,-1}：
//     D= 1 ⇒ s 是叶子；D=-1 ⇒ s' 是叶子（s 邻接叶子）；D=0 ⇒ N(s)\{s'}=N(s')\{s}（true twins）。
//   于是：safe(s) ⟺ deg(s)=1 ∨ 存在邻居 deg=1 ∨ 存在 s' 使闭邻域相同 ∨ 存在 s' 使开邻域相同。
//   （闭邻域相同 ⟹ 必相邻，即 true twins；开邻域相同 ⟹ 必不相邻，即 false twins。）
//   实现用两路 64 位多重集哈希把邻域分组，O((n+m) log n)。
//
// 硬约束：只读 stdin；超限 abort()；不使用任何本地计时做判断。

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <vector>

static const int MAXN = 100000;   // 官方限制 n <= 100000
static const int MAXM = 200000;   // 官方限制 m <= 2*10^5

// ---------- 快速读入 ----------
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return -1;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return sgn * x;
}

// ---------- 64 位混合（无随机源，纯确定性；两路不同盐） ----------
static inline uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

struct Key2 {
    int d;
    uint64_t a, b;
    int id;
};
static inline bool cmpKey2(const Key2 &x, const Key2 &y) {
    if (x.d != y.d) return x.d < y.d;
    if (x.a != y.a) return x.a < y.a;
    if (x.b != y.b) return x.b < y.b;
    return x.id < y.id;
}

// ---------- 主体 ----------
int main() {
    setvbuf(stdout, NULL, _IOFBF, 1 << 20);
    long long T = readInt();
    if (T < 0) return 0;

    std::vector<int> eu, ev;      // 边（0-indexed）
    std::vector<uint64_t> eu64;
    std::vector<int> deg, start, adj;
    std::vector<uint64_t> w1, w2, ho1, ho2;
    std::vector<char> safe;
    std::vector<Key2> keys;
    std::vector<int> ans;

    for (long long tc = 0; tc < T; ++tc) {
        long long n = readInt();
        long long m = readInt();
        // 超限即 abort（题目保证不触发；一旦触发说明我的边界理解错了，宁可硬失败）
        if (n < 1 || n > MAXN || m < 0 || m > MAXM) abort();

        const int N = (int)n, M = (int)m;
        eu.resize(M);
        ev.resize(M);
        eu64.resize(M);
        for (int i = 0; i < M; ++i) {
            long long u = readInt(), v = readInt();
            if (u < 1 || u > n || v < 1 || v > n) abort();
            if (u == v) abort();                       // 题面无自环
            int a = (int)(u - 1), b = (int)(v - 1);
            eu[i] = a; ev[i] = b;
            // 去重键：小的在前
            eu64[i] = (uint64_t)std::min(a, b) * (uint64_t)(n + 1) + (uint64_t)std::max(a, b);
        }
        // 防御性去重（题面保证无重边；若有重边，度数与哈希都会错）
        std::sort(eu64.begin(), eu64.end());
        int M2 = 0;
        for (int i = 0; i < M; ++i) {
            if (i == 0 || eu64[i] != eu64[i - 1]) eu64[M2++] = eu64[i];
        }
        eu.resize(M2); ev.resize(M2);
        for (int i = 0; i < M2; ++i) {
            long long lo = (long long)(eu64[i] / (uint64_t)(n + 1));
            long long hi = (long long)(eu64[i] % (uint64_t)(n + 1));
            eu[i] = (int)lo; ev[i] = (int)hi;
        }
        const int MM = M2;

        // 建 CSR
        deg.assign(N, 0);
        for (int i = 0; i < MM; ++i) { deg[eu[i]]++; deg[ev[i]]++; }
        start.assign(N + 1, 0);
        for (int i = 0; i < N; ++i) start[i + 1] = start[i] + deg[i];
        adj.assign(2 * (size_t)MM, 0);
        {
            std::vector<int> pos(start.begin(), start.end() - 1);
            for (int i = 0; i < MM; ++i) {
                adj[pos[eu[i]]++] = ev[i];
                adj[pos[ev[i]]++] = eu[i];
            }
        }

        // 权重（与顶点编号绑定，确定性）
        w1.resize(N); w2.resize(N);
        for (int i = 0; i < N; ++i) {
            w1[i] = splitmix64((uint64_t)i * 2 + 1);
            w2[i] = splitmix64((uint64_t)i * 2 + 2 + 0x1234567ULL);
        }
        ho1.assign(N, 0); ho2.assign(N, 0);
        for (int i = 0; i < N; ++i) {
            uint64_t a = 0, b = 0;
            for (int j = start[i]; j < start[i + 1]; ++j) { a += w1[adj[j]]; b += w2[adj[j]]; }
            ho1[i] = a; ho2[i] = b;
        }

        safe.assign(N, 0);
        // 规则 1/2：叶子本身 + 邻接叶子的点
        for (int i = 0; i < MM; ++i) {
            if (deg[eu[i]] == 1) safe[ev[i]] = 1;
            if (deg[ev[i]] == 1) safe[eu[i]] = 1;
        }
        for (int i = 0; i < N; ++i) if (deg[i] == 1) safe[i] = 1;

        // 规则 3/4：用开邻域/闭邻域哈希分组
        keys.resize(N);
        for (int i = 0; i < N; ++i) { keys[i].d = deg[i]; keys[i].a = ho1[i]; keys[i].b = ho2[i]; keys[i].id = i; }
        std::sort(keys.begin(), keys.end(), cmpKey2);
        for (int i = 0; i + 1 < N; ++i) {
            if (keys[i].d == keys[i + 1].d && keys[i].a == keys[i + 1].a && keys[i].b == keys[i + 1].b) {
                safe[keys[i].id] = 1; safe[keys[i + 1].id] = 1;
            }
        }
        for (int i = 0; i < N; ++i) {
            keys[i].d = deg[i] + 1;
            keys[i].a = ho1[i] + w1[i];
            keys[i].b = ho2[i] + w2[i];
            keys[i].id = i;
        }
        std::sort(keys.begin(), keys.end(), cmpKey2);
        for (int i = 0; i + 1 < N; ++i) {
            if (keys[i].d == keys[i + 1].d && keys[i].a == keys[i + 1].a && keys[i].b == keys[i + 1].b) {
                safe[keys[i].id] = 1; safe[keys[i + 1].id] = 1;
            }
        }

        ans.clear();
        for (int i = 0; i < N; ++i) if (safe[i]) ans.push_back(i + 1);

#ifdef OJCHECK
        // 满规模自检：不改变输出，只在本地启用
        long long dsum = 0;
        for (int i = 0; i < N; ++i) dsum += deg[i];
        if (dsum != 2LL * MM) abort();
        if ((long long)ans.size() > N) abort();
        for (size_t i = 1; i < ans.size(); ++i) if (ans[i] <= ans[i - 1]) abort();
        for (size_t i = 0; i < ans.size(); ++i) if (ans[i] < 1 || ans[i] > N) abort();
#endif

        printf("%d\n", (int)ans.size());
        for (size_t i = 0; i < ans.size(); ++i) printf("%d%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
        if (ans.empty()) printf("\n");
    }
    return 0;
}
