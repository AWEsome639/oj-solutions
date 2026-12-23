#include <bits/stdc++.h>
using namespace std;
struct Event { int x, y1, y2, type; };
struct SegTree {
    int n;
    vector<int> cnt;
    vector<long long> len;
    const vector<int> *ys;
    SegTree(const vector<int> &y) : ys(&y) {
        n = (int)y.size() - 1;
        cnt.assign(4 * max(1, n) + 4, 0);
        len.assign(4 * max(1, n) + 4, 0);
    }
    void update(int l, int r, int val, int node, int nl, int nr) {
        if (r <= nl || nr <= l) return;
        if (l <= nl && nr <= r) cnt[node] += val;
        else {
            int mid = (nl + nr) >> 1;
            update(l, r, val, node << 1, nl, mid);
            update(l, r, val, node << 1 | 1, mid, nr);
        }
        if (cnt[node] > 0) len[node] = (long long)(*ys)[nr] - (*ys)[nl];
        else if (nr - nl == 1) len[node] = 0;
        else len[node] = len[node << 1] + len[node << 1 | 1];
    }
    void update(int l, int r, int val) { update(l, r, val, 1, 0, n); }
    long long covered() const { return len[1]; }
};
int main() {
    int N; long long R;
    if (scanf("%d %lld", &N, &R) != 2) return 0;
    vector<Event> events;
    vector<int> yvals;
    events.reserve(2 * N);
    yvals.reserve(2 * N);
    for (int i = 0; i < N; ++i) {
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
        if (x1 == x2 || y1 == y2) continue;
        events.push_back({x1, y1, y2, +1});
        events.push_back({x2, y1, y2, -1});
        yvals.push_back(y1);
        yvals.push_back(y2);
    }
    if (events.empty()) { printf("0\n"); return 0; }
    sort(yvals.begin(), yvals.end());
    yvals.erase(unique(yvals.begin(), yvals.end()), yvals.end());
    auto getY = [&](int y) { return (int)(lower_bound(yvals.begin(), yvals.end(), y) - yvals.begin()); };
    for (auto &e : events) { e.y1 = getY(e.y1); e.y2 = getY(e.y2); }
    sort(events.begin(), events.end(), [](const Event &a, const Event &b) { return a.x < b.x; });
    SegTree st(yvals);
    long long area = 0;
    int prevX = events[0].x;
    size_t i = 0;
    while (i < events.size()) {
        int x = events[i].x;
        area += (long long)(x - prevX) * st.covered();
        while (i < events.size() && events[i].x == x) {
            st.update(events[i].y1, events[i].y2, events[i].type);
            ++i;
        }
        prevX = x;
    }
    long long ans = area * R;
    printf("%lld\n", ans);
    return 0;
}
