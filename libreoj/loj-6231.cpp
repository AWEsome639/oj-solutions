#include <cstdio>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <climits>
using namespace std;

typedef unsigned long long u64;
typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<u64> a(n), px(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        scanf("%llu", &a[i]);
        px[i + 1] = px[i] ^ a[i];
    }
    u64 k;
    scanf("%llu", &k);

    unordered_map<u64, vector<int> > pos;
    pos.reserve((size_t)n * 2 + 10);
    for (int i = 0; i <= n; ++i) pos[px[i]].push_back(i);

    vector<pair<u64, int> > blocks, nxt;
    int bestL = INT_MAX, bestR = INT_MAX;

    for (int r = 1; r <= n; ++r) {
        nxt.clear();
        for (size_t i = 0; i < blocks.size(); ++i) {
            u64 x = blocks[i].first, y = a[r - 1];
            while (y) { u64 t = x % y; x = y; y = t; }
            u64 g = x;
            if (!nxt.empty() && nxt.back().first == g) continue;
            nxt.push_back(make_pair(g, blocks[i].second));
        }
        if (!nxt.empty() && nxt.back().first == a[r - 1]) {
            // covered by a block that starts earlier
        } else {
            nxt.push_back(make_pair(a[r - 1], r));
        }
        blocks.swap(nxt);

        for (size_t i = 0; i < blocks.size(); ++i) {
            u64 g = blocks[i].first;
            if (k % g != 0) continue;
            u64 need = k / g;
            if (need >> 40) continue;
            u64 target = px[r] ^ need;
            int lo = blocks[i].second - 1;
            int hi = (i + 1 < blocks.size() ? blocks[i + 1].second - 1 : r) - 1;
            unordered_map<u64, vector<int> >::iterator it = pos.find(target);
            if (it == pos.end()) continue;
            vector<int> &vec = it->second;
            vector<int>::iterator p = lower_bound(vec.begin(), vec.end(), lo);
            if (p == vec.end() || *p > hi) continue;
            int l = *p + 1;
            if (l < bestL) { bestL = l; bestR = r; }
        }
    }
    if (bestL == INT_MAX) printf("no solution\n");
    else printf("%d %d\n", bestL, bestR);
    return 0;
}
