#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

struct Event {
    ll x;
    int delta;
    ll y1, y2;
};

struct Node {
    int cnt;
    ll len;
};

vector<ll> ys;
vector<Node> tr;

void update(int node, int l, int r, int ql, int qr, int delta) {
    if (ql <= l && r <= qr) {
        tr[node].cnt += delta;
    } else {
        int mid = (l + r) >> 1;
        if (ql <= mid) update(node << 1, l, mid, ql, qr, delta);
        if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr, delta);
    }
    if (tr[node].cnt > 0) {
        tr[node].len = ys[r + 1] - ys[l];
    } else if (l == r) {
        tr[node].len = 0;
    } else {
        tr[node].len = tr[node << 1].len + tr[node << 1 | 1].len;
    }
}

int main() {
    int n;
    scanf("%d", &n);
    vector<Event> ev;
    ev.reserve(2 * n);
    ys.push_back(0);
    for (int i = 0; i < n; ++i) {
        ll a, b, h;
        scanf("%lld %lld %lld", &a, &b, &h);
        ev.push_back((Event){a, 1, 0, h});
        ev.push_back((Event){b, -1, 0, h});
        ys.push_back(h);
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = (int)ys.size();

    sort(ev.begin(), ev.end(), [](const Event &p, const Event &q) {
        return p.x < q.x;
    });

    tr.assign(4 * m, (Node){0, 0});
    ll area = 0;
    int i = 0;
    int E = (int)ev.size();
    while (i < E) {
        ll cur = ev[i].x;
        int j = i;
        while (j < E && ev[j].x == cur) {
            int l = (int)(lower_bound(ys.begin(), ys.end(), ev[j].y1) - ys.begin());
            int r = (int)(lower_bound(ys.begin(), ys.end(), ev[j].y2) - ys.begin()) - 1;
            if (l <= r) update(1, 0, m - 2, l, r, ev[j].delta);
            ++j;
        }
        if (j < E) {
            area += (ev[j].x - cur) * tr[1].len;
        }
        i = j;
    }
    printf("%lld\n", area);
    return 0;
}
