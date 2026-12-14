#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n, m, K;
vector<vector<int>> pos;
vector<ll> P;
struct Shower { int l, r; ll a; };
vector<Shower> sh;

struct BIT {
    int n;
    vector<ll> t;
    BIT(int n): n(n), t(n + 2, 0) {}
    void add(int x, ll v) {
        for (; x <= n; x += x & -x) t[x] += v;
    }
    ll query(int x) {
        ll s = 0;
        for (; x > 0; x -= x & -x) s += t[x];
        return s;
    }
    void rangeAdd(int l, int r, ll v) {
        add(l, v);
        add(r + 1, -v);
    }
};

int main() {
    scanf("%d %d", &n, &m);
    pos.assign(n + 1, {});
    for (int i = 1; i <= m; i++) {
        int o;
        scanf("%d", &o);
        pos[o].push_back(i);
    }
    P.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) scanf("%lld", &P[i]);
    scanf("%d", &K);
    sh.resize(K + 1);
    for (int i = 1; i <= K; i++) {
        scanf("%d %d %lld", &sh[i].l, &sh[i].r, &sh[i].a);
    }

    vector<int> lo(n + 1, 1), hi(n + 1, K), ans(n + 1, 0);
    vector<int> order;
    for (int i = 1; i <= n; i++) order.push_back(i);

    while (!order.empty()) {
        vector<int> nxt;
        for (int i : order) {
            if (lo[i] <= hi[i]) nxt.push_back(i);
        }
        order.swap(nxt);
        if (order.empty()) break;
        sort(order.begin(), order.end(), [&](int x, int y) {
            return (lo[x] + hi[x]) / 2 < (lo[y] + hi[y]) / 2;
        });
        BIT bit(m);
        int ptr = 0;
        for (int i : order) {
            int mid = (lo[i] + hi[i]) / 2;
            while (ptr < mid) {
                ptr++;
                int l = sh[ptr].l, r = sh[ptr].r;
                ll a = sh[ptr].a;
                if (l <= r) bit.rangeAdd(l, r, a);
                else {
                    bit.rangeAdd(l, m, a);
                    bit.rangeAdd(1, r, a);
                }
            }
            ll sum = 0;
            bool over = false;
            for (int p : pos[i]) {
                sum += bit.query(p);
                if (sum >= P[i]) { over = true; break; }
            }
            if (over) {
                ans[i] = mid;
                hi[i] = mid - 1;
            } else {
                lo[i] = mid + 1;
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (ans[i] == 0) printf("NIE\n");
        else printf("%d\n", ans[i]);
    }
    return 0;
}
// Time: O((n+m+K) log K log m), Memory: O(n+m+K)
