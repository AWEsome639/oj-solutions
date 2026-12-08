// LOJ-2019 「AHOI / HNOI2017」影魔
// k 为 1..n 的排列。对点对 (i,j)：
//   p1 当且仅当 j=i+1 或 (i,j)=(L[t],R[t])（内部最大 k_t 小于两端）；
//   p2 当且仅当 (i,j)=(u,R[t]) u∈(L[t],t) 或 (i,j)=(L[t],v) v∈(t,R[t])。
// 于是只需统计落在询问区间内的这两类"阶梯型"点对数：
//   p1 点对 O(n)，离线按右端点 + 树状数组；
//   p2 的"固定右端点"一族用 按右端点激活 + 树状数组维护 (常数 + 系数*a)
//   的区间加/单点查；"固定左端点"一族把序列反转后变成同一形态。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct BIT {
    int n;
    vector<ll> t;
    void init(int n_) {
        n = n_;
        t.assign(n + 2, 0);
    }
    void add(int i, ll v) {
        if (i <= 0) i = 1;
        for (; i <= n + 1; i += i & -i) t[i] += v;
    }
    ll sum(int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

static int n;
static vector<int> K, Lg, Rg;

static void calc_LR(const vector<int> &k, vector<int> &L, vector<int> &R) {
    int N = (int)k.size() - 1;
    L.assign(N + 1, 0);
    R.assign(N + 1, N + 1);
    vector<int> st;
    for (int i = 1; i <= N; i++) {
        while (!st.empty() && k[st.back()] < k[i]) st.pop_back();
        L[i] = st.empty() ? 0 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = N; i >= 1; i--) {
        while (!st.empty() && k[st.back()] < k[i]) st.pop_back();
        R[i] = st.empty() ? N + 1 : st.back();
        st.push_back(i);
    }
}

// 返回每个询问区间 [a,b] 内属于点对集 {(i, R[t]) : L[t]<i<t, R[t]<=N} 的个数。
static vector<ll> countFamilyA(const vector<int> &k, const vector<pair<int, int>> &qs) {
    int N = (int)k.size() - 1;
    vector<int> L, R;
    calc_LR(k, L, R);
    vector<vector<int>> bucket(N + 1);
    for (int t = 1; t <= N; t++)
        if (R[t] <= N) bucket[R[t]].push_back(t);
    int m = (int)qs.size();
    vector<int> ord(m);
    for (int i = 0; i < m; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) { return qs[x].second < qs[y].second; });
    BIT bitC, bitK;
    bitC.init(N + 2);
    bitK.init(N + 2);
    auto rangeAdd = [&](int l, int r, ll c, ll kk) {
        if (l > r) return;
        bitC.add(l, c);
        bitC.add(r + 1, -c);
        bitK.add(l, kk);
        bitK.add(r + 1, -kk);
    };
    auto pointQ = [&](int a) -> ll { return bitC.sum(a) + (ll)a * bitK.sum(a); };
    vector<ll> res(m, 0);
    int curB = 0;
    for (int oi : ord) {
        int a = qs[oi].first, b = qs[oi].second;
        while (curB < b) {
            curB++;
            for (int t : bucket[curB]) {
                // t 激活: 对左端点 a 的贡献:
                // a<=L[t]: t-L[t]-1 ; L[t]<a<=t-1: t-a ; a>=t: 0
                rangeAdd(1, L[t], (ll)t - L[t] - 1, 0);
                rangeAdd(L[t] + 1, t - 1, t, -1);
            }
        }
        res[oi] = pointQ(a);
    }
    return res;
}

int main() {
    int m;
    ll p1, p2;
    if (scanf("%d %d %lld %lld", &n, &m, &p1, &p2) != 4) return 0;
    K.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) scanf("%d", &K[i]);
    vector<pair<int, int>> qs(m);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (a > b) swap(a, b);
        qs[i] = {a, b};
    }
    calc_LR(K, Lg, Rg);
    // p1 pairs
    vector<pair<int, int>> p1pairs;
    for (int i = 1; i < n; i++) p1pairs.push_back({i, i + 1});
    for (int t = 1; t <= n; t++)
        if (Lg[t] >= 1 && Rg[t] <= n) p1pairs.push_back({Lg[t], Rg[t]});
    sort(p1pairs.begin(), p1pairs.end(), [](const pair<int, int> &x, const pair<int, int> &y) {
        return x.second < y.second;
    });
    // cnt1: offline by right endpoint
    vector<int> ord(m);
    for (int i = 0; i < m; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) { return qs[x].second < qs[y].second; });
    BIT bit;
    bit.init(n + 2);
    vector<ll> cnt1(m, 0);
    size_t ptr = 0;
    ll added = 0;
    for (int oi : ord) {
        int b = qs[oi].second, a = qs[oi].first;
        while (ptr < p1pairs.size() && p1pairs[ptr].second <= b) {
            bit.add(p1pairs[ptr].first, 1);
            added++;
            ptr++;
        }
        cnt1[oi] = added - bit.sum(a - 1);
    }
    // p2 counts
    vector<ll> cntA = countFamilyA(K, qs);
    vector<int> revK(n + 1);
    for (int i = 1; i <= n; i++) revK[i] = K[n + 1 - i];
    vector<pair<int, int>> rq(m);
    for (int i = 0; i < m; i++) rq[i] = {n + 1 - qs[i].second, n + 1 - qs[i].first};
    vector<ll> cntB = countFamilyA(revK, rq);
    for (int i = 0; i < m; i++) {
        ll ans = p1 * cnt1[i] + p2 * (cntA[i] + cntB[i]);
        printf("%lld\n", ans);
    }
    return 0;
}
