#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,int> pli;

struct SnakeGame {
    deque<pli> q[2];
    int size() const { return (int)(q[0].size() + q[1].size()); }

    bool stronger(const pli &a, const pli &b) const {
        return a.first > b.first || (a.first == b.first && a.second > b.second);
    }
    bool weaker(const pli &a, const pli &b) const {
        return a.first < b.first || (a.first == b.first && a.second < b.second);
    }

    pli getMax(int &type) {
        if (q[0].empty()) { type = 1; pli x = q[1].back(); q[1].pop_back(); return x; }
        if (q[1].empty()) { type = 0; pli x = q[0].back(); q[0].pop_back(); return x; }
        if (stronger(q[1].back(), q[0].back())) { type = 1; pli x = q[1].back(); q[1].pop_back(); return x; }
        type = 0; pli x = q[0].back(); q[0].pop_back(); return x;
    }
    pli getMin(int &type) {
        if (q[0].empty()) { type = 1; pli x = q[1].front(); q[1].pop_front(); return x; }
        if (q[1].empty()) { type = 0; pli x = q[0].front(); q[0].pop_front(); return x; }
        if (weaker(q[1].front(), q[0].front())) { type = 1; pli x = q[1].front(); q[1].pop_front(); return x; }
        type = 0; pli x = q[0].front(); q[0].pop_front(); return x;
    }

    bool strongAfter(ll nv, const pli &sm, const pli &mx) const {
        return nv > sm.first || (nv == sm.first && mx.second > sm.second);
    }

    bool game() {
        int depth = 0;
        while (true) {
            int left = size();
            if (left <= 1) return false;
            if (left == 2) return (depth % 2 == 0);
            int mt, it, st;
            pli mx = getMax(mt);
            pli mn = getMin(it);
            pli sm = getMin(st);
            ll nv = mx.first - mn.first;
            if (strongAfter(nv, sm, mx)) return (depth % 2 == 0);
            q[st].push_front(sm);
            q[1].push_front({nv, mx.second});
            depth++;
        }
    }

    int solve(int n) {
        int eaten = 0;
        while (size() >= 3) {
            int mt, it, st;
            pli mx = getMax(mt);
            pli mn = getMin(it);
            pli sm = getMin(st);
            ll nv = mx.first - mn.first;
            if (strongAfter(nv, sm, mx)) {
                q[st].push_front(sm);
                q[1].push_front({nv, mx.second});
                eaten++;
            } else {
                q[st].push_front(sm);
                q[it].push_front(mn);
                q[mt].push_back(mx);
                break;
            }
        }
        if (size() == 2) eaten++;
        else if (size() >= 3) {
            if (game()) eaten++;
        }
        return n - eaten;
    }
};

int main() {
    freopen("snakes.in", "r", stdin);
    freopen("snakes.out", "w", stdout);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    int n = 0;
    vector<ll> a;
    for (int t = 0; t < T; t++) {
        if (t == 0) {
            scanf("%d", &n);
            a.assign(n + 1, 0);
            for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
        } else {
            int k;
            scanf("%d", &k);
            for (int i = 0; i < k; i++) {
                int x; ll y;
                scanf("%d %lld", &x, &y);
                a[x] = y;
            }
        }
        SnakeGame g;
        for (int i = 1; i <= n; i++) g.q[0].push_back({a[i], i});
        printf("%d\n", g.solve(n));
    }
    return 0;
}
// Time: O(T n), Memory: O(n)
