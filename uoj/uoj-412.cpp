// UOJ #412 【ZJOI2018】胖
// 标准 IO + main。无线程。
//
// 题目本质：统计"同步 Bellman-Ford 每一轮被改动的点数"之和。
// 关键模型（已由字面模拟 3000 随机 + 官方 5 样例验证）：
//   d^{(r)}_i = min_{a 为宫殿且 |a-i| <= r-1} ( l_a + |P_a - P_i| )
//   校验值 = sum_i ( 第 i 号点在 r 递增过程中严格下降的次数 )
// 又观察到：对每个宫殿 a，"a 成为某点记录" 的点集恰是一个连续区间 [l_a, r_a]，
//   答案 = sum_a (r_a - l_a + 1)。
// 右半段 a<=i: 条件 i<第一处 u_b<=u_a 且对 b in (i,2i-a) 有 val_a<val_b（边界 b=2i-a 取等）
// 左半段 i<=a: 条件 i>最后一处 v_b<=v_a 且对 b in (2i-a,i) 有 val_a<val_b（边界取严格）
// 两个谓词对 i 单调，故二分；区间 min 用宫殿压缩坐标 + 稀疏表 O(1)。
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;

int n, m;
vector<ll> P;  // P[i] = 前缀长度, P[1]=0

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    P.assign(n + 2, 0);
    for (int i = 2; i <= n; i++) {
        ll w;
        if (scanf("%lld", &w) != 1) return 0;
        P[i] = P[i - 1] + w;
    }
    vector<int> LOG;
    while (m--) {
        int K;
        if (scanf("%d", &K) != 1) return 0;
        if (K == 0) { puts("0"); continue; }  // 无宫殿：一轮即 t=0
        vector<int> p(K), ord(K);
        vector<ll> l(K);
        for (int j = 0; j < K; j++) {
            if (scanf("%d %lld", &p[j], &l[j]) != 2) return 0;
            if (p[j] < 1 || p[j] > n) abort();  // 越界保护
        }
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int x, int y) { return p[x] < p[y]; });
        vector<int> pp(K);
        vector<ll> ll2(K);
        for (int j = 0; j < K; j++) { pp[j] = p[ord[j]]; ll2[j] = l[ord[j]]; }
        p.swap(pp); l.swap(ll2);

        vector<ll> U(K), V(K);  // u = l - P, v = l + P
        for (int j = 0; j < K; j++) { U[j] = l[j] - P[p[j]]; V[j] = l[j] + P[p[j]]; }

        if ((int)LOG.size() < K + 1) {
            int old = (int)LOG.size();
            LOG.resize(K + 1);
            for (int i = max(2, old); i <= K; i++) LOG[i] = LOG[i / 2] + 1;
        }
        int lg = 1;
        while ((1 << lg) <= K) lg++;
        vector<vector<ll>> spU(lg, vector<ll>(K)), spV(lg, vector<ll>(K));
        spU[0] = U; spV[0] = V;
        for (int t = 1; t < lg; t++) {
            int half = 1 << (t - 1);
            for (int j = 0; j < K; j++) {
                int k = j + half;
                spU[t][j] = (k < K) ? min(spU[t - 1][j], spU[t - 1][k]) : spU[t - 1][j];
                spV[t][j] = (k < K) ? min(spV[t - 1][j], spV[t - 1][k]) : spV[t - 1][j];
            }
        }
        auto rmqU = [&](int lo, int hi) -> ll {
            if (lo > hi) return INF;
            int t = LOG[hi - lo + 1];
            return min(spU[t][lo], spU[t][hi - (1 << t) + 1]);
        };
        auto rmqV = [&](int lo, int hi) -> ll {
            if (lo > hi) return INF;
            int t = LOG[hi - lo + 1];
            return min(spV[t][lo], spV[t][hi - (1 << t) + 1]);
        };
        // nxt[j] = 第一个 jj>j 且 U[jj] <= U[j]
        vector<int> nxt(K);
        {
            vector<int> st;
            st.reserve(K);
            for (int j = K - 1; j >= 0; j--) {
                while (!st.empty() && U[st.back()] > U[j]) st.pop_back();
                nxt[j] = st.empty() ? K : st.back();
                st.push_back(j);
            }
        }
        // prv[j] = 最后一个 jj<j 且 V[jj] <= V[j]
        vector<int> prv(K);
        {
            vector<int> st;
            st.reserve(K);
            for (int j = 0; j < K; j++) {
                while (!st.empty() && V[st.back()] > V[j]) st.pop_back();
                prv[j] = st.empty() ? -1 : st.back();
                st.push_back(j);
            }
        }
        ll total = 0;
        for (int j = 0; j < K; j++) {
            int a = p[j];
            // ---- 右半段：i in [a, min(n, nxt_pos-1)]，谓词随 i 递减 => 真值是前缀
            int lo = a, hi = (nxt[j] < K ? p[nxt[j]] - 1 : n);
            if (hi > n) hi = n;
            int best = a;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                bool ok = true;
                ll c = 2 * P[mid] + U[j];  // 需 c < V[b] (内部)
                int lo2 = (int)(upper_bound(p.begin(), p.end(), mid) - p.begin());
                int hi2 = (int)(upper_bound(p.begin(), p.end(), 2 * mid - a - 1) - p.begin()) - 1;
                if (lo2 <= hi2 && rmqV(lo2, hi2) <= c) ok = false;
                if (ok) {
                    int bb = 2 * mid - a;
                    if (bb >= 1 && bb <= n) {
                        int jb = (int)(lower_bound(p.begin(), p.end(), bb) - p.begin());
                        if (jb < K && p[jb] == bb && V[jb] < c) ok = false;  // 边界：c <= V
                    }
                }
                if (ok) { best = mid; lo = mid + 1; } else hi = mid - 1;
            }
            ll r = best;
            // ---- 左半段：i in [prv_pos+1, a]，谓词随 i 递增 => 真值是后缀
            int lol = (prv[j] >= 0 ? p[prv[j]] + 1 : 1), hil = a;
            int bestl = a;
            while (lol <= hil) {
                int mid = (lol + hil) >> 1;
                bool ok = true;
                ll c = 2 * P[mid] - V[j];  // 需 U[b] + c > 0
                int lo2 = (int)(upper_bound(p.begin(), p.end(), 2 * mid - a) - p.begin());
                int hi2 = (int)(lower_bound(p.begin(), p.end(), mid) - p.begin()) - 1;
                if (lo2 <= hi2 && rmqU(lo2, hi2) + c <= 0) ok = false;
                if (ok) {
                    int bb = 2 * mid - a;
                    if (bb >= 1 && bb <= n && bb != a) {
                        int jb = (int)(lower_bound(p.begin(), p.end(), bb) - p.begin());
                        if (jb < K && p[jb] == bb && U[jb] + c <= 0) ok = false;
                    }
                }
                if (ok) { bestl = mid; hil = mid - 1; } else lol = mid + 1;
            }
            total += r - bestl + 1;
        }
        printf("%lld\n", total);
    }
    return 0;
}
