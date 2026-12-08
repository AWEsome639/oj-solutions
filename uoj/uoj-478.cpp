// UOJ #478 【NOI2019】回家路线
// 标准 IO（附件只有 ex_route*.in/.ans，无 grader.cpp）=> 必须有 main
//
// 做法：按"最后乘坐的列车"做 DP + 斜率优化（凸壳）
//   dp[i] = 乘坐 i 号列车后的最小烦躁值（含首班前在 1 号站的等待）
//   dp[i] = A*p_i^2 + B*p_i + C + min_{j: y_j = x_i, q_j <= p_i} (dp[j] + A*q_j^2 - B*q_j - 2A*q_j*p_i)
//   即把每班已到达的列车 j 看成一条直线：斜率 k = -2A*q_j，截距 b = dp[j] + A*q_j^2 - B*q_j，
//   在 x = p_i 处求最小值。虚起点（1 号站、时刻 0、dp=0）等价于直线 (0,0)。
//   答案 = min_{i: y_i = n} (dp[i] + q_i)
// 时刻 q_j, p_i <= 1000 => 按时间 t 从 0 到 1000 扫描：先插入 q_j == t 的直线，再回答 p_i == t 的询问
//   （q_j <= p_i 含等号，故同一时刻先插入后询问）
// 每个站点一条直线集合：斜率随时间单调递减（A>0），A=0 时斜率全为 0，同斜率只保留最小截距。
// 插入均摊 O(1)（用 __int128 判无效直线），询问二分 O(log)，总 O(m log m)。

#include <cstdio>
#include <vector>
#include <algorithm>
#include <cstddef>

typedef long long ll;
typedef __int128 lll;

static const ll INF = (ll)4e18;

struct Line {
    ll k;  // 斜率
    ll b;  // 截距
};

static inline lll evalLine(const Line &l, ll x) {
    return (lll)l.k * (lll)x + (lll)l.b;
}

// 斜率严格递减前提下，l2 是否永远不会成为最优（叉积判，防溢出用 __int128）
static inline bool useless(const Line &l1, const Line &l2, const Line &l3) {
    return (lll)(l2.b - l1.b) * (lll)(l2.k - l3.k)
        >= (lll)(l3.b - l2.b) * (lll)(l1.k - l2.k);
}

static inline void addLine(std::vector<Line> &h, ll k, ll b) {
    if (!h.empty() && h.back().k == k) {  // 同斜率只留截距小的
        if (h.back().b <= b) return;
        h.pop_back();
    }
    while (h.size() >= 2 && useless(h[h.size() - 2], h.back(), Line{k, b})) h.pop_back();
    h.push_back(Line{k, b});
}

// 查询 min(k*x+b)：斜率递减 => 值关于下标是凸的，二分出谷底
static inline ll queryHull(const std::vector<Line> &h, ll x) {
    std::size_t lo = 0, hi = h.size() - 1;
    while (lo < hi) {
        std::size_t mid = lo + ((hi - lo) >> 1);
        if (evalLine(h[mid], x) <= evalLine(h[mid + 1], x)) hi = mid;
        else lo = mid + 1;
    }
    return (ll)evalLine(h[lo], x);
}

// fast input
static inline bool readInt(ll &out) {
    int c = getchar_unlocked();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return false;
        c = getchar_unlocked();
    }
    bool neg = false;
    if (c == '-') { neg = true; c = getchar_unlocked(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getchar_unlocked(); }
    out = neg ? -v : v;
    return true;
}

int main() {
    ll n = 0, m = 0, A = 0, B = 0, C = 0;
    if (!readInt(n)) return 0;
    readInt(m); readInt(A); readInt(B); readInt(C);

    int N = (int)n, M = (int)m;
    std::vector<int> X(M), Y(M), P(M), Q(M);
    int TMAX = 0;  // 时刻上界：取实际最大 q（题面保证 <= 10^3），不写死
    for (int i = 0; i < M; ++i) {
        ll x, y, p, q;
        readInt(x); readInt(y); readInt(p); readInt(q);
        X[i] = (int)x; Y[i] = (int)y; P[i] = (int)p; Q[i] = (int)q;
        if ((int)q > TMAX) TMAX = (int)q;
    }
    std::vector<std::vector<int> > byP(TMAX + 1), byQ(TMAX + 1);
    for (int i = 0; i < M; ++i) {
        byP[P[i]].push_back(i);
        byQ[Q[i]].push_back(i);
    }

    std::vector<ll> dp(M, INF);
    std::vector<std::vector<Line> > hull(N + 1);

    // 虚起点：1 号站、时刻 0、代价 0 => 直线 k = -2A*0 = 0, b = 0
    addLine(hull[1], 0, 0);

    for (int t = 0; t <= TMAX; ++t) {
        // 时刻 t 到达的列车可被时刻 t 出发的列车接续（q_j <= p_i）
        for (std::size_t id = 0; id < byQ[t].size(); ++id) {
            int j = byQ[t][id];
            if (dp[j] >= INF) continue;
            ll q = Q[j];
            ll k = -2LL * A * q;
            ll b = dp[j] + A * q * q - B * q;
            addLine(hull[Y[j]], k, b);
        }
        for (std::size_t id = 0; id < byP[t].size(); ++id) {
            int i = byP[t][id];
            std::vector<Line> &h = hull[X[i]];
            if (h.empty()) continue;  // 不可达
            ll best = queryHull(h, (ll)t);
            dp[i] = A * (ll)t * (ll)t + B * (ll)t + C + best;
        }
    }

    ll ans = INF;
    for (int i = 0; i < M; ++i) {
        if (Y[i] == N && dp[i] < INF && dp[i] + Q[i] < ans) ans = dp[i] + Q[i];
    }
    // 题目保证至少存在一条可行回家路线
    printf("%lld\n", ans);
    return 0;
}
