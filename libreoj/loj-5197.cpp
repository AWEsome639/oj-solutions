#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll inf = 0x3f3f3f3f3f3f3f3fll;

struct Item { ll a, b; };

static int n;
static int rt, cnt;
static vector<ll> num, tag, pri;
static vector<int> siz, ls, rs;

static inline void apply(int p, ll y) {
    num[p] += y;
    tag[p] += y;
}

static inline void push_down(int p) {
    if (ls[p]) apply(ls[p], tag[p]);
    if (rs[p]) apply(rs[p], tag[p]);
    tag[p] = 0;
}

static inline void push_up(int p) {
    siz[p] = siz[ls[p]] + siz[rs[p]] + 1;
}

static int merge(int u, int v) {
    if (!u || !v) return u | v;
    push_down(u); push_down(v);
    if (pri[u] > pri[v]) {
        rs[u] = merge(rs[u], v);
        push_up(u);
        return u;
    } else {
        ls[v] = merge(u, ls[v]);
        push_up(v);
        return v;
    }
}

static void split(int p, int &x, int &y, ll a, ll b, int bef) {
    if (!p) { x = y = 0; return; }
    push_down(p);
    if (num[p] <= (ll)(bef + siz[ls[p]]) * a + b) {
        y = p;
        split(ls[p], x, ls[y], a, b, bef);
        push_up(y);
    } else {
        x = p;
        split(rs[p], rs[x], y, a, b, bef + siz[ls[p]] + 1);
        push_up(x);
    }
}

static inline int New(ll v) {
    ++cnt;
    num[cnt] = v; tag[cnt] = 0;
    ls[cnt] = rs[cnt] = 0;
    siz[cnt] = 1;
    pri[cnt] = rand();
    return cnt;
}

static ll ans;
static void output(int p) {
    if (!p) return;
    push_down(p);
    output(ls[p]);
    ans += num[p];
    printf("%lld\n", ans);
    output(rs[p]);
}

int main() {
    scanf("%d", &n);
    vector<Item> v(n + 1);
    for (int i = 1; i <= n; ++i) {
        scanf("%lld %lld", &v[i].a, &v[i].b);
    }
    sort(v.begin() + 1, v.end(), [](const Item &x, const Item &y) {
        return x.a < y.a;
    });

    num.assign(n + 2, 0);
    tag.assign(n + 2, 0);
    pri.assign(n + 2, 0);
    siz.assign(n + 2, 0);
    ls.assign(n + 2, 0);
    rs.assign(n + 2, 0);
    srand(123456789);

    for (int i = 1; i <= n; ++i) {
        int x, y;
        split(rt, x, y, v[i].a, v[i].b, 0);
        apply(y, v[i].a);
        rt = merge(x, merge(New((ll)siz[x] * v[i].a + v[i].b), y));
    }
    ans = 0;
    output(rt);
    return 0;
}
// Time: O(n log n), Memory: O(n)
