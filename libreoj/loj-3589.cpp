#include <bits/stdc++.h>
using namespace std;

const long long INF = (long long)4e18;

struct Slingshot { long long x, y, t; };
struct Query { long long a, b; int id; };

int N, M;
vector<Slingshot> S;
vector<Query> Q;
vector<long long> ys;

struct BITmin {
    int n;
    vector<long long> tr;
    BITmin(int n) : n(n), tr(n + 2, INF) {}
    void upd(int i, long long v) {
        for (; i <= n; i += i & -i) tr[i] = min(tr[i], v);
    }
    long long ask(int i) {
        long long r = INF;
        for (; i > 0; i -= i & -i) r = min(r, tr[i]);
        return r;
    }
};

int comp(long long v) {
    return lower_bound(ys.begin(), ys.end(), v) - ys.begin() + 1;
}

int main() {
    scanf("%d %d", &N, &M);
    S.resize(N);
    for (int i = 0; i < N; ++i) scanf("%lld %lld %lld", &S[i].x, &S[i].y, &S[i].t);
    Q.resize(M);
    for (int i = 0; i < M; ++i) { scanf("%lld %lld", &Q[i].a, &Q[i].b); Q[i].id = i; }

    for (auto &s : S) ys.push_back(s.y);
    for (auto &q : Q) ys.push_back(q.b);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int Y = ys.size();

    vector<long long> ans(M, INF);
    for (int i = 0; i < M; ++i) ans[i] = Q[i].a >= Q[i].b ? Q[i].a - Q[i].b : Q[i].b - Q[i].a;

    // Case 1: x<=a, y<=b, val = t - x - y
    {
        vector<int> si(N), qi(M);
        for (int i = 0; i < N; ++i) si[i] = i;
        for (int i = 0; i < M; ++i) qi[i] = i;
        sort(si.begin(), si.end(), [&](int a, int b) { return S[a].x < S[b].x; });
        sort(qi.begin(), qi.end(), [&](int a, int b) { return Q[a].a < Q[b].a; });
        BITmin bit(Y);
        int p = 0;
        for (int q : qi) {
            while (p < N && S[si[p]].x <= Q[q].a) {
                Slingshot &s = S[si[p]];
                bit.upd(comp(s.y), s.t - s.x - s.y);
                ++p;
            }
            int yb = comp(Q[q].b);
            long long v = bit.ask(yb);
            if (v < INF) ans[q] = min(ans[q], Q[q].a + Q[q].b + v);
        }
    }
    // Case 2: x<=a, y>=b, val = t - x + y
    {
        vector<int> si(N), qi(M);
        for (int i = 0; i < N; ++i) si[i] = i;
        for (int i = 0; i < M; ++i) qi[i] = i;
        sort(si.begin(), si.end(), [&](int a, int b) { return S[a].x < S[b].x; });
        sort(qi.begin(), qi.end(), [&](int a, int b) { return Q[a].a < Q[b].a; });
        BITmin bit(Y);
        int p = 0;
        for (int q : qi) {
            while (p < N && S[si[p]].x <= Q[q].a) {
                Slingshot &s = S[si[p]];
                int idx = Y - comp(s.y) + 1;
                bit.upd(idx, s.t - s.x + s.y);
                ++p;
            }
            int yb = Y - comp(Q[q].b) + 1;
            long long v = bit.ask(yb);
            if (v < INF) ans[q] = min(ans[q], Q[q].a - Q[q].b + v);
        }
    }
    // Case 3: x>=a, y<=b, val = t + x - y
    {
        vector<int> si(N), qi(M);
        for (int i = 0; i < N; ++i) si[i] = i;
        for (int i = 0; i < M; ++i) qi[i] = i;
        sort(si.begin(), si.end(), [&](int a, int b) { return S[a].x > S[b].x; });
        sort(qi.begin(), qi.end(), [&](int a, int b) { return Q[a].a > Q[b].a; });
        BITmin bit(Y);
        int p = 0;
        for (int q : qi) {
            while (p < N && S[si[p]].x >= Q[q].a) {
                Slingshot &s = S[si[p]];
                bit.upd(comp(s.y), s.t + s.x - s.y);
                ++p;
            }
            int yb = comp(Q[q].b);
            long long v = bit.ask(yb);
            if (v < INF) ans[q] = min(ans[q], -Q[q].a + Q[q].b + v);
        }
    }
    // Case 4: x>=a, y>=b, val = t + x + y
    {
        vector<int> si(N), qi(M);
        for (int i = 0; i < N; ++i) si[i] = i;
        for (int i = 0; i < M; ++i) qi[i] = i;
        sort(si.begin(), si.end(), [&](int a, int b) { return S[a].x > S[b].x; });
        sort(qi.begin(), qi.end(), [&](int a, int b) { return Q[a].a > Q[b].a; });
        BITmin bit(Y);
        int p = 0;
        for (int q : qi) {
            while (p < N && S[si[p]].x >= Q[q].a) {
                Slingshot &s = S[si[p]];
                int idx = Y - comp(s.y) + 1;
                bit.upd(idx, s.t + s.x + s.y);
                ++p;
            }
            int yb = Y - comp(Q[q].b) + 1;
            long long v = bit.ask(yb);
            if (v < INF) ans[q] = min(ans[q], -Q[q].a - Q[q].b + v);
        }
    }

    for (int i = 0; i < M; ++i) printf("%lld\n", ans[i]);
    return 0;
}

// Time: O((N+M) log(N+M)), Memory: O(N+M)
