// UOJ #619 【JOISC2021】活动参观 2  (Event Hopping 2)
// 选恰好 K 个两两不交的活动（区间 (L+0.1,R-0.1)），输出字典序最小的编号序列。
// 相容判据：R_i <= L_j（整数端点，0.1 的开区间退化为闭区间相接即可）。
// 贪心：编号从小到大，若“加入 i 后仍可凑满 K 个”就选；空闲段用 set 维护，
// 段内最大不交区间数用“每次取 L>=x 的最小 R”的倍增链。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    vector<ll> L(N), R(N), vals;
    vals.reserve(2 * N + 1);
    vals.push_back(0);
    for (int i = 0; i < N; i++) {
        if (scanf("%lld %lld", &L[i], &R[i]) != 2) return 0;
        vals.push_back(L[i]); vals.push_back(R[i]);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();

    // 按 L 排序后的后缀最小 R
    vector<int> ord(N);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b){ return L[a] < L[b]; });
    vector<ll> suf(N + 1, LLONG_MAX);
    for (int i = N - 1; i >= 0; i--) suf[i] = min(suf[i + 1], R[ord[i]]);

    // nxt[k] = 从时刻 vals[k] 出发、贪心选下一个区间的右端点所在坐标；m 表示没有
    vector<int> nxt(m, m);
    for (int k = 0; k < m; k++) {
        ll v = vals[k];
        int lo = 0, hi = N;
        while (lo < hi) { int mid = (lo + hi) >> 1; if (L[ord[mid]] >= v) hi = mid; else lo = mid + 1; }
        if (lo < N) {
            ll r = suf[lo];
            nxt[k] = (int)(lower_bound(vals.begin(), vals.end(), r) - vals.begin());
        }
    }
    const int LOG = 18;                 // 2^17 > 1e5
    vector<vector<int>> up(LOG, vector<int>(m + 1, m));
    for (int k = 0; k < m; k++) up[0][k] = nxt[k];
    up[0][m] = m;
    for (int j = 1; j < LOG; j++)
        for (int k = 0; k <= m; k++) up[j][k] = up[j - 1][up[j - 1][k]];

    // 从 l 时刻开始、只允许右端点 <= r，最多能选几个不交区间
    auto f = [&](ll l, ll r) -> int {
        int cur = (int)(lower_bound(vals.begin(), vals.end(), l) - vals.begin());
        int cnt = 0;
        for (int j = LOG - 1; j >= 0; j--) {
            int nx = up[j][cur];
            if (nx != m && vals[nx] <= r) { cnt += (1 << j); cur = nx; }
        }
        return cnt;
    };

    const ll INF = (ll)4e18;
    set<pair<ll, ll>> segs;             // 空闲段 [l, r]
    segs.insert({0, INF});
    long long total = f(0, INF);        // 当前空闲段能塞下的最大活动数
    if (total < K) { printf("-1\n"); return 0; }

    vector<int> ans;
    for (int i = 0; i < N && (int)ans.size() < K; i++) {
        ll l = L[i], r = R[i];
        auto it = segs.upper_bound({l, INF});
        if (it == segs.begin()) continue;
        --it;
        if (!(it->first <= l && r <= it->second)) continue;   // 与已选活动冲突
        ll sl = it->first, sr = it->second;
        long long curf = f(sl, sr);
        long long newtotal = total - curf + f(sl, l) + f(r, sr);
        if (newtotal >= (long long)K - (long long)ans.size() - 1) {
            segs.erase(it);
            if (sl < l) segs.insert({sl, l});
            if (r < sr) segs.insert({r, sr});
            total = newtotal;
            ans.push_back(i + 1);
        }
    }
    if ((int)ans.size() != K) { printf("-1\n"); return 0; }    // 理论上不可达
    for (int x : ans) printf("%d\n", x);
    return 0;
}
