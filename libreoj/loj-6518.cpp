#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<int,4> Con;
static const ll INF = (1LL << 55);

struct Sgt {
    static const int MAXS = 20010;
    ll mn[MAXS];
    ll tag[MAXS];
    int pos[MAXS];

    void init(int n) {
        int sz = 4 * (n + 2) + 5;
        for (int i = 1; i < sz; ++i) {
            mn[i] = INF;
            tag[i] = 0;
            pos[i] = 1 << 30;
        }
    }
    inline void apply(int u, ll x) {
        mn[u] += x;
        tag[u] += x;
    }
    inline void pushdown(int u) {
        if (tag[u] != 0) {
            apply(u << 1, tag[u]);
            apply(u << 1 | 1, tag[u]);
            tag[u] = 0;
        }
    }
    inline void pull(int u) {
        int l = u << 1, r = l | 1;
        if (mn[l] < mn[r] || (mn[l] == mn[r] && pos[l] < pos[r])) {
            mn[u] = mn[l]; pos[u] = pos[l];
        } else {
            mn[u] = mn[r]; pos[u] = pos[r];
        }
    }
    void update_id(int u, int L, int R, int x, ll y) {
        if (L == R) {
            mn[u] = y; pos[u] = x;
            return;
        }
        int M = (L + R) >> 1;
        pushdown(u);
        if (x <= M) update_id(u << 1, L, M, x, y);
        else update_id(u << 1 | 1, M + 1, R, x, y);
        pull(u);
    }
    void update(int u, int L, int R, int l, int r, ll x) {
        if (l <= L && R <= r) {
            apply(u, x);
            return;
        }
        int M = (L + R) >> 1;
        pushdown(u);
        if (l <= M) update(u << 1, L, M, l, r, x);
        if (r > M) update(u << 1 | 1, M + 1, R, l, r, x);
        pull(u);
    }
    void query(int u, int L, int R, int l, int r, ll &bestVal, int &bestPos) {
        if (l <= L && R <= r) {
            if (mn[u] < bestVal || (mn[u] == bestVal && pos[u] < bestPos)) {
                bestVal = mn[u];
                bestPos = pos[u];
            }
            return;
        }
        int M = (L + R) >> 1;
        pushdown(u);
        if (l <= M) query(u << 1, L, M, l, r, bestVal, bestPos);
        if (r > M) query(u << 1 | 1, M + 1, R, l, r, bestVal, bestPos);
    }
};

static Sgt T[2];
static int Ncur;
static int Lb[5010][2], Rb[5010][2], posDP[5010][2], sideArr[5010];
static ll dp[5010][2];
static int prefCnt[5010][2];
static ll answer = 0;

static void solve(int l, int r, const vector<int> &a, const vector<Con> &v) {
    if (a.empty()) return;
    if (l == r) {
        for (size_t i = 0; i < a.size(); ++i) answer += llabs((ll)a[i] - l);
        return;
    }
    int mid = (l + r) >> 1;
    int n = (int)a.size();
    Ncur = n;
    for (int i = 1; i <= n; ++i) {
        Lb[i][0] = Lb[i][1] = Rb[i][0] = Rb[i][1] = i;
    }
    for (size_t idx = 0; idx < v.size(); ++idx) {
        int op = v[idx][0], L = v[idx][1], R = v[idx][2], k = v[idx][3];
        if (L < Lb[k][op]) Lb[k][op] = L;
        if (R > Rb[k][op]) Rb[k][op] = R;
    }
    T[0].init(n);
    T[1].init(n);
    T[0].update_id(1, 0, n, 0, 0);
    T[1].update_id(1, 0, n, 0, 0);
    static int stk[2][5010];
    int top[2] = {0, 0};
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < 2; ++j) {
            ll cost = llabs((ll)a[i - 1] - mid - j);
            T[j].update(1, 0, n, 0, i - 1, cost);
            T[j].update(1, 0, n, Lb[i][j ^ 1], i - 1, 1000000000LL);
            while (top[j] > 0 && Rb[stk[j][top[j] - 1]][j ^ 1] <= Rb[i][j ^ 1]) --top[j];
            if (Rb[i][j ^ 1] == i) {
                int p = (top[j] == 0) ? 0 : stk[j][top[j] - 1];
                ll bestVal = INF;
                int bestPos = 1 << 30;
                T[j].query(1, 0, n, p, i - 1, bestVal, bestPos);
                dp[i][j] = bestVal;
                posDP[i][j] = bestPos;
            } else {
                dp[i][j] = INF;
                posDP[i][j] = 0;
            }
            stk[j][top[j]++] = i;
        }
        for (int j = 0; j < 2; ++j) {
            T[j ^ 1].update_id(1, 0, n, i, dp[i][j]);
        }
    }
    int x = (dp[n][0] < dp[n][1]) ? 0 : 1;
    int p = n;
    while (p > 0) {
        int pp = posDP[p][x];
        for (int i = pp + 1; i <= p; ++i) sideArr[i] = x;
        p = pp;
        x ^= 1;
    }
    vector<int> al, ar;
    al.reserve(n); ar.reserve(n);
    prefCnt[0][0] = prefCnt[0][1] = 0;
    for (int i = 1; i <= n; ++i) {
        prefCnt[i][0] = prefCnt[i - 1][0];
        prefCnt[i][1] = prefCnt[i - 1][1];
        prefCnt[i][sideArr[i]]++;
        if (sideArr[i] == 0) al.push_back(a[i - 1]);
        else ar.push_back(a[i - 1]);
    }
    vector<Con> vl, vr;
    vl.reserve(v.size()); vr.reserve(v.size());
    for (size_t idx = 0; idx < v.size(); ++idx) {
        int op = v[idx][0], L = v[idx][1], R = v[idx][2], k = v[idx][3];
        if (sideArr[k] == 0) {
            Con c; c[0] = op; c[1] = prefCnt[L - 1][0] + 1; c[2] = prefCnt[R][0]; c[3] = prefCnt[k][0];
            vl.push_back(c);
        } else {
            Con c; c[0] = op; c[1] = prefCnt[L - 1][1] + 1; c[2] = prefCnt[R][1]; c[3] = prefCnt[k][1];
            vr.push_back(c);
        }
    }
    solve(l, mid, al, vl);
    solve(mid + 1, r, ar, vr);
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
    vector<Con> v;
    v.reserve(m);
    for (int i = 0; i < m; ++i) {
        int op, l, r, k;
        scanf("%d %d %d %d", &op, &l, &r, &k);
        Con c; c[0] = op; c[1] = l; c[2] = r; c[3] = k;
        v.push_back(c);
    }
    int lo = a[0], hi = a[0];
    for (int i = 1; i < n; ++i) { if (a[i] < lo) lo = a[i]; if (a[i] > hi) hi = a[i]; }
    solve(lo, hi, a, v);
    printf("%lld\n", answer);
    return 0;
}
