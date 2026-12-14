#include <bits/stdc++.h>
using namespace std;

int N, M;
struct Cust { int l, r; long long c; };
vector<Cust> cust;
struct Qry { int s, t, id; };
vector<Qry> qry;

struct Fenwick {
    int n;
    vector<long long> bit;
    Fenwick(int n) : n(n), bit(n + 2, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) bit[i] += v;
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
};

int main() {
    scanf("%d", &N);
    cust.resize(N);
    for (int i = 0; i < N; i++) {
        scanf("%d %d %lld", &cust[i].l, &cust[i].r, &cust[i].c);
    }
    scanf("%d", &M);
    qry.resize(M);
    for (int i = 0; i < M; i++) {
        scanf("%d %d", &qry[i].s, &qry[i].t);
        qry[i].id = i;
    }
    const int MAXC = 1000000;
    Fenwick bit(MAXC);
    sort(cust.begin(), cust.end(), [](const Cust &a, const Cust &b) {
        return a.l < b.l;
    });
    sort(qry.begin(), qry.end(), [](const Qry &a, const Qry &b) {
        return a.t < b.t;
    });
    vector<long long> ans(M, 0);
    long long total = 0;
    int ptr = 0;
    for (const auto &q : qry) {
        while (ptr < N && cust[ptr].l <= q.t) {
            bit.add(cust[ptr].r, cust[ptr].c);
            total += cust[ptr].c;
            ptr++;
        }
        long long bad = bit.sum(q.s - 1);
        ans[q.id] = total - bad;
    }
    for (int i = 0; i < M; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O((N+M) log MAXC), Memory: O(MAXC+N+M)
