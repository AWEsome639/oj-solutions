#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Seg {
    int n;
    vector<int> mx, lz;
    void init(int sz) {
        n = 1;
        while (n < sz) n <<= 1;
        mx.assign(2 * n, 0);
        lz.assign(2 * n, 0);
    }
    void add(int l, int r, int v) { if (l < r) add(l, r, v, 1, 0, n); }
    void add(int l, int r, int v, int node, int nl, int nr) {
        if (r <= nl || nr <= l) return;
        if (l <= nl && nr <= r) { mx[node] += v; lz[node] += v; return; }
        int mid = (nl + nr) / 2;
        add(l, r, v, 2 * node, nl, mid);
        add(l, r, v, 2 * node + 1, mid, nr);
        mx[node] = lz[node] + max(mx[2 * node], mx[2 * node + 1]);
    }
};
int main(){
    int N;
    ll D, W;
    scanf("%d %lld %lld", &N, &D, &W);
    vector<ll> ts(N), xs(N);
    vector<ll> coords;
    for (int i = 0; i < N; i++) {
        scanf("%lld %lld", &ts[i], &xs[i]);
        coords.push_back(ts[i] - D);
        coords.push_back(ts[i]);
    }
    vector<int> ord(N);
    for (int i = 0; i < N; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int p, int q) { return xs[p] < xs[q]; });
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    Seg seg;
    seg.init((int)coords.size());
    auto idx = [&](ll v) { return (int)(lower_bound(coords.begin(), coords.end(), v) - coords.begin()); };
    int best = 0, r = 0;
    for (int l = 0; l < N; l++) {
        while (r < N && xs[ord[r]] < xs[ord[l]] + W) {
            int k = ord[r];
            seg.add(idx(ts[k] - D), idx(ts[k]), 1);
            r++;
        }
        best = max(best, seg.mx[1]);
        int k = ord[l];
        seg.add(idx(ts[k] - D), idx(ts[k]), -1);
    }
    printf("%d\n", best);
    return 0;
}
