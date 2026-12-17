#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int MAXN = 200005;

int n, m;
ll p1, p2;
int k[MAXN];
int Lf[MAXN], Rg[MAXN];

vector<int> bucketR[MAXN];
vector<int> bucketL[MAXN];

struct Query {
    int a, b, id;
};

vector<Query> qAtR[MAXN], qAtL[MAXN];

ll ansArr[MAXN];

// Range add, point query.
struct Fenwick {
    int n;
    ll t[MAXN];
    void init(int n_) {
        n = n_;
        for (int i = 0; i <= n + 1; ++i) t[i] = 0;
    }
    void add(int i, ll v) {
        for (; i <= n; i += i & (-i)) t[i] += v;
    }
    void rangeAdd(int l, int r, ll v) {
        if (l > r) return;
        if (l < 1) l = 1;
        if (r > n) r = n;
        if (l > r) return;
        add(l, v);
        if (r + 1 <= n) add(r + 1, -v);
    }
    ll pointQuery(int i) const {
        ll s = 0;
        for (; i > 0; i -= i & (-i)) s += t[i];
        return s;
    }
};

int main() {
    scanf("%d %d %lld %lld", &n, &m, &p1, &p2);
    for (int i = 1; i <= n; ++i) scanf("%d", &k[i]);

    // Previous strictly greater element.
    {
        int st[MAXN], top = 0;
        for (int i = 1; i <= n; ++i) {
            while (top > 0 && k[st[top]] < k[i]) --top;
            Lf[i] = (top == 0 ? 0 : st[top]);
            st[++top] = i;
        }
    }
    // Next strictly greater element.
    {
        int st[MAXN], top = 0;
        for (int i = n; i >= 1; --i) {
            while (top > 0 && k[st[top]] < k[i]) --top;
            Rg[i] = (top == 0 ? n + 1 : st[top]);
            st[++top] = i;
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (Rg[i] <= n) bucketR[Rg[i]].push_back(i);
        if (Lf[i] >= 1) bucketL[Lf[i]].push_back(i);
    }

    for (int i = 1; i <= m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (a > b) swap(a, b);
        qAtR[b].push_back(Query{a, b, i});
        qAtL[a].push_back(Query{a, b, i});
    }

    // Pass 1: sweep the right endpoint.
    // Adjacent pairs and (L[p], R[p]) give p1,
    // while (i, R[p]) for i in (L[p], p) gives p2.
    {
        Fenwick coef, cons;
        coef.init(n);
        cons.init(n);
        for (int b = 1; b <= n; ++b) {
            if (b >= 2) cons.rangeAdd(1, b - 1, p1);

            for (size_t t = 0; t < bucketR[b].size(); ++t) {
                int p = bucketR[b][t];
                int l = Lf[p];
                if (l >= 1) cons.rangeAdd(1, l, p1);
                if (l + 1 <= p - 1) {
                    coef.rangeAdd(l + 1, p - 1, -p2);
                    cons.rangeAdd(l + 1, p - 1, p2 * (ll)p);
                }
                if (l >= 1 && p - 1 - l > 0) {
                    cons.rangeAdd(1, l, p2 * (ll)(p - 1 - l));
                }
            }

            for (size_t t = 0; t < qAtR[b].size(); ++t) {
                int a = qAtR[b][t].a;
                ansArr[qAtR[b][t].id] += coef.pointQuery(a) * (ll)a + cons.pointQuery(a);
            }
        }
    }

    // Pass 2: sweep the left endpoint.
    // Pairs (L[p], j) for j in (p, R[p]) give p2.
    {
        Fenwick coef, cons;
        coef.init(n);
        cons.init(n);
        for (int a = n; a >= 1; --a) {
            for (size_t t = 0; t < bucketL[a].size(); ++t) {
                int p = bucketL[a][t];
                int rr = Rg[p] - 1;
                if (rr > n) rr = n;
                if (p + 1 <= rr) {
                    coef.rangeAdd(p + 1, rr, p2);
                    cons.rangeAdd(p + 1, rr, -p2 * (ll)p);
                }
                if (rr + 1 <= n) {
                    cons.rangeAdd(rr + 1, n, p2 * (ll)(rr - p));
                }
            }
            for (size_t t = 0; t < qAtL[a].size(); ++t) {
                int b = qAtL[a][t].b;
                ansArr[qAtL[a][t].id] += coef.pointQuery(b) * (ll)b + cons.pointQuery(b);
            }
        }
    }

    for (int i = 1; i <= m; ++i) printf("%lld\n", ansArr[i]);
    return 0;
}
