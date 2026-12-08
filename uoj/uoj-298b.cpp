// UOJ #298 【CTSC2017】网络   —— 精确式版（b）
// 标准 IO（无 grader/头文件，必须有 main）；输入多组，遇 "0 0" 结束；N=1 输出 0。
// 模型（沿用上一版，已用手算样例2-1核对）：
//   最优新边两端点取在原直径路径上 A=pos[A], B=pos[B] (A<=B)，d=pos[B]-pos[A]，圆周长 C=d+L。
//   加边后 = 一个环（A..B 的路径 + 长度 L 的捷径）+ 两条尾巴（A 左侧、B 右侧）。
//   瓶颈项：
//     (0) Dh        挂载分量内部直径（与新边无关）
//     (1) LD[A]     左树（前缀 0..A 及其挂载）内部直径
//     (2) RD[B]     右树（后缀 B..k-1 及其挂载）内部直径
//     (3) DL[A]+DR[B]+min(d,L)                       左树 x 右树
//     (4) DL[A]+h[t]+min(c_t, L+d-c_t)              左树 x 环上中间点 t
//     (5) DR[B]+h[t]+min(d-c_t, L+c_t)              中间点 t x 右树
//     (6) h[s]+h[t]+min(c_t-c_s, C-(c_t-c_s))       环上两点 s<t（c_x=pos[x]-pos[A]）
//   注意 (4)(5)(6) 全是【逐点精确】式；上一版用的 DL+hm+C/2 / 2hm+C/2 那种上界式已删除。
//   (6) 的 min 用 2(c_t-c_s) 与 C 比较精确分界，不做任何单调性假设。
//   答案 = min over A<=B of max{(0)..(6)}。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;
typedef long long ll;

static const int MAXN = 100005;
static const ll BIG = (ll)4e18;

static vector<pair<int, ll> > g[MAXN];
static ll dbuf[MAXN];
static int par[MAXN];
static bool onPath[MAXN];
static int stamp[MAXN];
static int dqIdx[MAXN];
static ll dqVal[MAXN];

int main() {
    int N; ll L;
    static vector<int> q;
    static vector<int> cn;
    static vector<ll> cd;
    while (true) {
        if (scanf("%d %lld", &N, &L) != 2) break;
        if (N == 0 && L == 0) break;
        for (int i = 0; i <= N; ++i) { g[i].clear(); onPath[i] = false; stamp[i] = 0; }
        for (int i = 1; i < N; ++i) {
            int a, b; ll w;
            if (scanf("%d %d %lld", &a, &b, &w) != 3) return 0;
            g[a].push_back(make_pair(b, w));
            g[b].push_back(make_pair(a, w));
        }
        if (N == 1) { printf("0\n"); continue; }

        // ---------- 两次 BFS 求直径路径 ----------
        int u = 1, v = 1;
        for (int pass = 0; pass < 2; ++pass) {
            int s = (pass == 0) ? 1 : u;
            for (int i = 0; i <= N; ++i) dbuf[i] = -1;
            q.clear(); q.push_back(s); dbuf[s] = 0; par[s] = 0;
            size_t hd = 0; ll best = -1; int bn = s;
            while (hd < q.size()) {
                int x = q[hd++];
                if (dbuf[x] > best) { best = dbuf[x]; bn = x; }
                for (size_t e = 0; e < g[x].size(); ++e) {
                    int y = g[x][e].first;
                    if (dbuf[y] < 0) { dbuf[y] = dbuf[x] + g[x][e].second; par[y] = x; q.push_back(y); }
                }
            }
            if (pass == 0) u = bn; else v = bn;
        }
        vector<int> path;
        { int x = v; path.push_back(x); while (x != u) { x = par[x]; path.push_back(x); } }
        reverse(path.begin(), path.end());
        int k = (int)path.size();
        for (int i = 0; i < k; ++i) onPath[path[i]] = true;

        vector<ll> pos(k, 0);
        for (int i = 1; i < k; ++i) {
            int a = path[i - 1], b = path[i]; ll w = 0;
            for (size_t e = 0; e < g[a].size(); ++e)
                if (g[a][e].first == b) { w = g[a][e].second; break; }
            pos[i] = pos[i - 1] + w;
        }

        // ---------- 挂载分支：高度 h[]，分量内部直径 Dh ----------
        // 修复上一版的 O(N^2)：不再逐分支清 inBr[]/vis[]；
        // 各挂载分量互不相交，用单调递增的 stamp 打标，整体 O(N)。
        vector<ll> h(k, 0);
        ll Dh = 0;
        int compId = 0;
        for (int i = 0; i < k; ++i) {
            int p = path[i];
            ll h1 = 0, h2 = 0;
            for (size_t e = 0; e < g[p].size(); ++e) {
                int nb = g[p][e].first;
                if (onPath[nb]) continue;
                ll w0 = g[p][e].second;
                ++compId;
                cn.clear(); cd.clear();
                cn.push_back(nb); cd.push_back(w0); stamp[nb] = compId;
                size_t hd = 0; ll bh = 0;
                while (hd < cn.size()) {
                    int x = cn[hd]; ll dx = cd[hd]; ++hd;
                    if (dx > bh) bh = dx;
                    for (size_t f = 0; f < g[x].size(); ++f) {
                        int y = g[x][f].first;
                        if (onPath[y] || stamp[y] == compId) continue;
                        stamp[y] = compId; cn.push_back(y); cd.push_back(dx + g[x][f].second);
                    }
                }
                // 分量内部直径：从最远点再走一遍（第二遍用 compId+0x40000000 之外的 id）
                ll bdiam = 0;
                if (cn.size() > 1) {
                    int a2 = nb; ll bd = -1;
                    for (size_t t = 0; t < cn.size(); ++t) if (cd[t] > bd) { bd = cd[t]; a2 = cn[t]; }
                    ++compId;
                    cn.clear(); cd.clear();
                    cn.push_back(a2); cd.push_back(0); stamp[a2] = compId;
                    size_t hd2 = 0; ll far = 0;
                    while (hd2 < cn.size()) {
                        int x = cn[hd2]; ll dx = cd[hd2]; ++hd2;
                        if (dx > far) far = dx;
                        for (size_t f = 0; f < g[x].size(); ++f) {
                            int y = g[x][f].first;
                            if (onPath[y] || stamp[y] == compId) continue;
                            stamp[y] = compId; cn.push_back(y); cd.push_back(dx + g[x][f].second);
                        }
                    }
                    bdiam = far;
                }
                if (bdiam > Dh) Dh = bdiam;
                if (bh > h1) { h2 = h1; h1 = bh; } else if (bh > h2) h2 = bh;
            }
            h[i] = h1;
            if (h1 + h2 > Dh) Dh = h1 + h2;
        }

        // ---------- 前缀/后缀量 ----------
        vector<ll> DL(k), DR(k), LD(k), RD(k);
        {
            ll bm = 0;
            for (int i = 0; i < k; ++i) {
                ll cur = h[i] - pos[i];
                bm = (i == 0) ? cur : max(bm, cur);
                DL[i] = pos[i] + bm;
            }
            ll bp = 0;
            for (int i = k - 1; i >= 0; --i) {
                ll cur = h[i] + pos[i];
                bp = (i == k - 1) ? cur : max(bp, cur);
                DR[i] = bp - pos[i];
            }
            LD[0] = Dh;
            for (int i = 1; i < k; ++i)
                LD[i] = max(LD[i - 1], DL[i - 1] + (pos[i] - pos[i - 1]) + h[i]);
            RD[k - 1] = Dh;
            for (int i = k - 2; i >= 0; --i)
                RD[i] = max(RD[i + 1], DR[i + 1] + (pos[i + 1] - pos[i]) + h[i]);
        }

        // ---------- 枚举 (A,B)，逐点精确求 max{(0)..(6)} ----------
        ll ans = BIG;
        for (int A = 0; A < k; ++A) {
            for (int B = A; B < k; ++B) {
                ll d = pos[B] - pos[A];
                ll C = d + L;
                ll cur = Dh;
                if (LD[A] > cur) cur = LD[A];
                if (RD[B] > cur) cur = RD[B];
                { ll t2 = DL[A] + DR[B] + min(d, L); if (t2 > cur) cur = t2; }

                // (4)(5)：左树 x 中间点 / 中间点 x 右树
                for (int t = A + 1; t <= B; ++t) {
                    ll ct = pos[t] - pos[A];
                    ll f1 = DL[A] + h[t] + min(ct, C - ct);
                    if (f1 > cur) cur = f1;
                    ll f2 = DR[B] + h[t] + min(d - ct, L + ct);
                    if (f2 > cur) cur = f2;
                }

                // (6)：环上两点 s<t，min 按 2*Δ 与 C 精确分界
                //  2Δ<=C: h_s+h_t+Δ            = (h_t+pos_t) + (h_s-pos_s)
                //  2Δ> C: h_s+h_t+C-Δ          = C + (h_t-pos_t) + (h_s+pos_s)
                {
                    ll premax = -BIG;          // max (h_s+pos_s) for s in [A, p2-1]
                    int p2 = A;                // 第一个满足 2(pos_t-pos_s)>C 的 s 上界
                    int qh = 0, qt = 0;        // 单调队列：s in [p2, t-1]，存 h_s-pos_s 递减
                    for (int t = A + 1; t <= B; ++t) {
                        ll thr2 = 2 * pos[t] - C;   // 条件 2pos_s < thr2 => part2
                        while (p2 < t && 2 * pos[p2] < thr2) {
                            ll v = h[p2] + pos[p2];
                            if (v > premax) premax = v;
                            ++p2;
                        }
                        // 把 s = t-1 放入（若它在 part1 区间内）
                        if (t - 1 >= p2) {
                            ll v = h[t - 1] - pos[t - 1];
                            while (qt > qh && dqVal[qt - 1] <= v) --qt;
                            dqIdx[qt] = t - 1; dqVal[qt] = v; ++qt;
                        }
                        while (qh < qt && dqIdx[qh] < p2) ++qh;
                        if (qh < qt) {
                            ll v = (h[t] + pos[t]) + dqVal[qh];
                            if (v > cur) cur = v;
                        }
                        if (p2 > A) {
                            ll v = C + (h[t] - pos[t]) + premax;
                            if (v > cur) cur = v;
                        }
                    }
                }
                if (cur < ans) ans = cur;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
