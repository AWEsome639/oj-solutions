#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    const int M = 400000;
    const int INF = 1e9;
    vector<int> bucket(M, INF);
    int globalMinF = INF;
    for (int i = 0; i < N; ++i) {
        int s, f;
        scanf("%d %d", &s, &f);
        if (f < bucket[s]) bucket[s] = f;
        if (f < globalMinF) globalMinF = f;
    }
    vector<int> nxt(M, INF), g(M, 0);
    int cur = INF;
    for (int p = M - 1; p >= 0; --p) {
        if (p + 1 < M) cur = min(cur, bucket[p + 1]);
        nxt[p] = cur;
    }
    for (int p = M - 1; p >= 0; --p) {
        if (nxt[p] != INF) g[p] = 1 + g[nxt[p]];
        else g[p] = 0;
    }
    // find leftmost t in [lo, hi] with g[t] <= target (g nonincreasing)
    auto findLeftmost = [&](int lo, int hi, int target) -> int {
        int l = lo, r = hi, ans = hi;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (g[mid] <= target) { ans = mid; r = mid - 1; }
            else l = mid + 1;
        }
        return ans;
    };
    int k = 1 + g[globalMinF];
    vector<int> points;
    points.reserve(k);
    int p = findLeftmost(0, globalMinF, k - 1);
    points.push_back(p);
    while (g[p] > 0) {
        int q = nxt[p];
        int target = g[q];
        int t = findLeftmost(p + 1, q, target);
        points.push_back(t);
        p = t;
    }
    string out;
    out += to_string(points.size());
    out.push_back('\n');
    for (int t : points) {
        out += to_string(t);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
