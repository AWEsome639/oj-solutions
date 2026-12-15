#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Event {
    ll x;
    int y1, y2, type;
    bool operator<(const Event &o) const { return x < o.x; }
};

int m;
vector<ll> ys;
vector<int> cnt;
vector<ll> len;

/* cnt[node] = how many rectangles fully cover this node's y range */
void update(int node, int l, int r, int ql, int qr, int val) {
    if (ql <= l && r <= qr) {
        cnt[node] += val;
    } else {
        int mid = (l + r) >> 1;
        if (ql <= mid) update(node << 1, l, mid, ql, qr, val);
        if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, val);
    }
    if (cnt[node] > 0) {
        len[node] = ys[r + 1] - ys[l];
    } else if (l == r) {
        len[node] = 0;
    } else {
        len[node] = len[node << 1] + len[node << 1 | 1];
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<ll> x1(n), y1(n), x2(n), y2(n);
    ys.reserve(2 * n);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld %lld %lld", &x1[i], &y1[i], &x2[i], &y2[i]);
        ys.push_back(y1[i]);
        ys.push_back(y2[i]);
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    m = (int)ys.size() - 1;   /* elementary intervals [ys[i], ys[i+1]] */

    vector<Event> ev;
    ev.reserve(2 * n);
    for (int i = 0; i < n; i++) {
        int l = (int)(lower_bound(ys.begin(), ys.end(), y1[i]) - ys.begin());
        int r = (int)(lower_bound(ys.begin(), ys.end(), y2[i]) - ys.begin()) - 1;
        ev.push_back(Event{x1[i], l, r, 1});
        ev.push_back(Event{x2[i], l, r, -1});
    }
    sort(ev.begin(), ev.end());

    cnt.assign(4 * m + 8, 0);
    len.assign(4 * m + 8, 0);

    ll area = 0;
    size_t i = 0;
    while (i < ev.size()) {
        ll cur = ev[i].x;
        while (i < ev.size() && ev[i].x == cur) {
            update(1, 0, m - 1, ev[i].y1, ev[i].y2, ev[i].type);
            i++;
        }
        if (i < ev.size()) area += len[1] * (ev[i].x - cur);
    }

    printf("%lld\n", area);
    return 0;
}
