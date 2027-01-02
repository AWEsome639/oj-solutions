#include <bits/stdc++.h>
using namespace std;

// Choose max number of segments (a_i,0)-(b_i,1) with pairwise disjoint endpoints and
// no crossings.  Sort by a ascending, b descending, then take LIS (strict) of b.

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<pair<int, int> > seg(M);
    for (int i = 0; i < M; i++) scanf("%d %d", &seg[i].first, &seg[i].second);
    sort(seg.begin(), seg.end(), [](const pair<int, int> &x, const pair<int, int> &y) {
        if (x.first != y.first) return x.first < y.first;
        return x.second > y.second;
    });
    vector<int> lis;              // strictly increasing
    for (int i = 0; i < M; i++) {
        int b = seg[i].second;
        vector<int>::iterator it = lower_bound(lis.begin(), lis.end(), b);
        if (it == lis.end()) lis.push_back(b);
        else *it = b;
    }
    printf("%d\n", (int)lis.size());
    return 0;
}
