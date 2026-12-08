// UOJ #992 【NOI2025】机器人
// 标准 IO（非交互、非 output-only、无 SPJ）：stdin 读入，stdout 输出 n 个最小费用。
//
// 状态 = (路口 x, 参数 p)。目标：dist(x,q) = min over 所有到达事件 (x,p,c) 的 c + D(p,q)，
// 其中 D(p,q) 是参数在链上从 p 调到 q 的最小费用 = min(向上和 A[q]-A[p], 向下和 C[p]-C[q])。
// 直接建 n*k 个点是 7.5e10，不可行。
//
// 关键观察：位置轴上 > d_x 的到达事件，对 q <= d_x 全部等价于「塌缩到 d_x 的一个虚拟值」：
//   对 p > d_x, q <= d_x 有 c + D(p,q) = (c + C[p] - C[d_x]) + (C[d_x] - C[q])，
//   因此只需记 Mmin = min(c + C[p])，在 d_x 上注入虚拟源 Mmin - C[d_x]。
//   而位置 < d_x 的源只需在本点 [1, d_x] 的链上做多源 Dijkstra（向上 cost v_q，向下 cost w_q）。
//   同时 > d_x 的位置再上去也只会更贵（权重非负），无需扩展。
// 于是每个点只需 d_x 个位置，全部点合计 sum d = m 个状态：
//   全局堆中每个状态出堆一次 → 松弛它唯一一条出边 → 在目标点注入一个事件。
//   总推入 O(m)，总复杂度 O((n+m) log m)，内存 O(n+m)。
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <queue>
#include <functional>

typedef long long ll;

static char *gBuf;
static size_t gLen, gPos;

static inline int readInt() {
    while (gPos < gLen) {
        char ch = gBuf[gPos];
        if ((ch >= '0' && ch <= '9') || ch == '-') break;
        ++gPos;
    }
    bool neg = false;
    if (gPos < gLen && gBuf[gPos] == '-') { neg = true; ++gPos; }
    ll v = 0;
    while (gPos < gLen) {
        char ch = gBuf[gPos];
        if (ch < '0' || ch > '9') break;
        v = v * 10 + (ch - '0');
        ++gPos;
    }
    return (int)(neg ? -v : v);
}

int main() {
    size_t cap = (size_t)1 << 26;
    gBuf = (char *)malloc(cap);
    gLen = fread(gBuf, 1, cap, stdin);
    gPos = 0;

    (void)readInt();                        // c: 测试点编号，样例为 0
    int n = readInt();
    int m = readInt();
    int k = readInt();

    std::vector<int> v(k + 1, 0), w(k + 1, 0);
    for (int i = 1; i <= k - 1; ++i) v[i] = readInt();   // p -> p+1 花 v[p]
    for (int i = 2; i <= k; ++i)     w[i] = readInt();   // p -> p-1 花 w[p]

    // A[t] = sum_{j<t} v[j]：从 1 升到 t 的费用；C[t] = sum_{2<=j<=t} w[j]：从 t 降到 1 的费用
    std::vector<ll> A(k + 1, 0), C(k + 1, 0);
    for (int i = 2; i <= k; ++i) A[i] = A[i - 1] + (ll)v[i - 1];
    for (int i = 2; i <= k; ++i) C[i] = C[i - 1] + (ll)w[i];

    std::vector<int> d(n + 1, 0), offset(n + 2, 0);
    std::vector<int> to;
    std::vector<int> len;
    to.reserve((size_t)m);
    len.reserve((size_t)m);
    for (int i = 1; i <= n; ++i) {
        d[i] = readInt();
        offset[i] = (int)to.size();          // 第 i 点第 1 条边（也即状态 (i,1)）的全局下标
        for (int j = 0; j < d[i]; ++j) {
            int y = readInt();
            int z = readInt();
            to.push_back(y);
            len.push_back(z);
        }
    }
    offset[n + 1] = (int)to.size();

    const ll INF = (ll)4e18;
    std::vector<ll> ans(n + 1, INF);
    std::vector<char> done((size_t)m, 0);        // 状态 (x,q) 的全局下标 = offset[x]+q-1，共 m 个
    std::vector<ll> mmin(n + 1, INF);            // min over 高位置事件 p>d_x 的 (c + C[p])
    ans[1] = 0;                                  // 起点就在 1 号路口

    typedef std::pair<ll, ll> P;                 // (dist, x*(k+1)+q)
    std::priority_queue<P, std::vector<P>, std::greater<P> > pq;
    if (d[1] >= 1) pq.push(P(0, (ll)1 * (k + 1) + 1));

    while (!pq.empty()) {
        P cur = pq.top();
        pq.pop();
        ll dv = cur.first;
        ll code = cur.second;
        int x = (int)(code / (k + 1));
        int q = (int)(code - (ll)x * (k + 1));
        int id = offset[x] + q - 1;
        if (done[id]) continue;                  // 惰性删除：旧值出堆直接丢
        done[id] = 1;
        if (dv < ans[x]) ans[x] = dv;            // Dijkstra 序：首次出堆即最小

        // 沿第 q 条出边移动
        int y = to[id];
        ll cst = dv + (ll)len[id];
        int dy = d[y];
        if (cst < ans[y]) ans[y] = cst;          // 到达事件本身：ans[y] = min 事件费用（D(p,p)=0）
        if (dy > 0) {
            if (q <= dy) {
                pq.push(P(cst, (ll)y * (k + 1) + q));
            } else {
                ll cand = cst + C[q];            // 高位置事件塌缩到 d_y
                if (cand < mmin[y]) {
                    mmin[y] = cand;
                    pq.push(P(cand - C[dy], (ll)y * (k + 1) + dy));
                }
            }
        }

        // 在 x 点内调整参数：q -> q+1 花 v[q]，q -> q-1 花 w[q]（只在 [1, d_x] 内）
        if (q + 1 <= d[x]) pq.push(P(dv + (ll)v[q], (ll)x * (k + 1) + q + 1));
        if (q - 1 >= 1)    pq.push(P(dv + (ll)w[q], (ll)x * (k + 1) + q - 1));
    }

    // 输出
    std::string out;
    out.reserve((size_t)n * 12);
    char tmp[32];
    for (int i = 1; i <= n; ++i) {
        if (i > 1) out.push_back(' ');
        if (ans[i] >= INF / 2) out.push_back('-'), out.push_back('1');
        else {
            int ln = snprintf(tmp, sizeof(tmp), "%lld", ans[i]);
            out.append(tmp, (size_t)ln);
        }
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
