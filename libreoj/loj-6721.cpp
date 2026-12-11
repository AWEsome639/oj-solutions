#include <algorithm>
#include <cstdio>
#include <vector>

struct Event {
    long long t;
    int side; // 0 = east, 1 = west
    bool operator<(const Event &o) const { return t < o.t; }
};

int main() {
    int n;
    long long L;
    scanf("%d %lld", &n, &L);
    std::vector<long long> p(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &p[i]);
    std::vector<Event> ev;
    ev.reserve(n);
    for (int i = 0; i < n; ++i) {
        int d;
        scanf("%d", &d);
        Event e;
        if (d == 1) {
            e.t = L - p[i];
            e.side = 1;
        } else {
            e.t = p[i];
            e.side = 0;
        }
        ev.push_back(e);
    }
    std::sort(ev.begin(), ev.end());
    std::vector<long long> ans(n + 1, -1);
    int head = 1, tail = n;
    for (size_t i = 0; i < ev.size(); ++i) {
        if (ev[i].side == 0) {
            ans[head] = ev[i].t;
            ++head;
        } else {
            ans[tail] = ev[i].t;
            --tail;
        }
    }
    for (int i = 1; i <= n; ++i) printf("%lld%c", ans[i], i == n ? '\n' : ' ');
    return 0;
}
