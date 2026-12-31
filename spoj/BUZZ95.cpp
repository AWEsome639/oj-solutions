#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
using namespace std;

struct Pt { long long x, y, v; };
struct Ev { long long x, y; int id; int sgn; };

int main() {
    long long N, M;
    if (scanf("%lld %lld", &N, &M) != 2) return 0;
    int K;
    if (scanf("%d", &K) != 1) return 0;
    vector<Pt> pts(K);
    vector<long long> ys;
    ys.reserve(K + 2);
    for (int i = 0; i < K; i++) {
        scanf("%lld %lld %lld", &pts[i].x, &pts[i].y, &pts[i].v);
        ys.push_back(pts[i].y);
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    vector<Ev> evs;
    evs.reserve(4 * Q + 4);
    for (int i = 0; i < Q; i++) {
        long long sx, sy, fx, fy;
        scanf("%lld %lld %lld %lld", &sx, &sy, &fx, &fy);
        evs.push_back({fx, fy, i, 1});
        evs.push_back({sx - 1, fy, i, -1});
        evs.push_back({fx, sy - 1, i, -1});
        evs.push_back({sx - 1, sy - 1, i, 1});
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int ny = (int)ys.size();
    sort(pts.begin(), pts.end(), [](const Pt &a, const Pt &b) { return a.x < b.x; });
    sort(evs.begin(), evs.end(), [](const Ev &a, const Ev &b) { return a.x < b.x; });

    vector<long long> bit(ny + 2, 0);
    vector<long long> ans(Q, 0);
    int pi = 0;
    for (int e = 0; e < (int)evs.size(); e++) {
        long long qx = evs[e].x;
        while (pi < K && pts[pi].x <= qx) {
            int idx = (int)(lower_bound(ys.begin(), ys.end(), pts[pi].y) - ys.begin()) + 1;
            long long val = pts[pi].v;
            for (int i = idx; i <= ny; i += i & (-i)) bit[i] += val;
            pi++;
        }
        long long acc = 0;
        int idx = (int)(upper_bound(ys.begin(), ys.end(), evs[e].y) - ys.begin());
        for (int i = idx; i > 0; i -= i & (-i)) acc += bit[i];
        ans[evs[e].id] += (long long)evs[e].sgn * acc;
    }
    for (int i = 0; i < Q; i++) printf("%lld\n", ans[i]);
    return 0;
}
