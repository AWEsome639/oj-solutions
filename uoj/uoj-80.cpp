// UOJ #80 二分图最大权匹配
// 做法: KM（匈牙利算法，带势能的 O(n^3) 版）
//   把图补成 max(nl,nr) x max(nl,nr) 的方阵, 无边处权值 0（等价于"不匹配"）
//   求最大权完美匹配 => 原图的最大权匹配（w >= 1, 所以真实边优先, 0 权补位等价于空）
// 输入: nl nr m; 随后 m 行 v u w (1<=w<=1e9, 同一对不重复)
// 输出: 第一行最大幸福度之和; 第二行 nl 个整数(配偶编号, 无则 0)
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll INF = (ll)4e18;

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
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = (int)(neg ? -x : x);
    return true;
}
} // namespace io

int main() {
    int nl = 0, nr = 0, m = 0;
    if (!io::readInt(nl)) return 0;
    io::readInt(nr);
    io::readInt(m);
    if (nl < 0) nl = 0;
    if (nr < 0) nr = 0;
    if (m < 0) m = 0;
    int N = nl > nr ? nl : nr;
    if (N == 0) { std::printf("0\n\n"); return 0; }

    // w[i][j]: 权值(0 表示无边/补位)
    std::vector<int> w((size_t)(N + 1) * (size_t)(N + 1), 0);
    std::vector<char> real((size_t)(N + 1) * (size_t)(N + 1), 0);
    for (int i = 0; i < m; ++i) {
        int v = 0, u = 0, wt = 0;
        if (!io::readInt(v)) break;
        io::readInt(u);
        io::readInt(wt);
        if (v < 1 || v > nl || u < 1 || u > nr) continue;    // 题面保证合法
        size_t idx = (size_t)v * (size_t)(N + 1) + (size_t)u;
        if (wt > w[idx]) w[idx] = wt;
        if (!real[idx]) real[idx] = 1;
    }

    // KM: 求最小代价完美匹配, 代价 = -权
    std::vector<ll> u((size_t)N + 1, 0), v((size_t)N + 1, 0);
    std::vector<int> p((size_t)N + 1, 0), way((size_t)N + 1, 0);
    std::vector<ll> minv((size_t)N + 1);
    std::vector<char> used((size_t)N + 1);

    for (int i = 1; i <= N; ++i) {
        p[0] = i;
        int j0 = 0;
        for (int j = 0; j <= N; ++j) { minv[j] = INF; used[j] = 0; }
        do {
            used[j0] = 1;
            int i0 = p[j0], j1 = 0;
            ll delta = INF;
            const int *wrow = &w[(size_t)i0 * (size_t)(N + 1)];
            for (int j = 1; j <= N; ++j) {
                if (used[j]) continue;
                ll cur = (ll)(-wrow[j]) - u[i0] - v[j];      // 代价 = -权
                if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                if (minv[j] < delta) { delta = minv[j]; j1 = j; }
            }
            for (int j = 0; j <= N; ++j) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }

    // 统计答案并输出方案
    std::vector<int> matchL((size_t)nl + 1, 0);
    ll total = 0;
    for (int j = 1; j <= nr; ++j) {
        int i = p[j];
        if (i >= 1 && i <= nl && real[(size_t)i * (size_t)(N + 1) + (size_t)j]) {
            matchL[i] = j;
            total += w[(size_t)i * (size_t)(N + 1) + (size_t)j];
        }
    }

    std::vector<char> out;
    out.reserve((size_t)nl * 12 + 32);
    {
        char tmp[24]; int tl = 0; ll t = total;
        if (t == 0) tmp[tl++] = '0';
        while (t > 0) { tmp[tl++] = (char)('0' + (int)(t % 10)); t /= 10; }
        while (tl > 0) out.push_back(tmp[--tl]);
        out.push_back('\n');
    }
    for (int i = 1; i <= nl; ++i) {
        int x = matchL[i];
        char tmp[12]; int tl = 0;
        if (x == 0) tmp[tl++] = '0';
        while (x > 0) { tmp[tl++] = (char)('0' + x % 10); x /= 10; }
        while (tl > 0) out.push_back(tmp[--tl]);
        out.push_back(i == nl ? '\n' : ' ');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
