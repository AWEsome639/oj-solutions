#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
struct Item { int len; long long ways; };
Item combine(const Item& a, const Item& b) {
    if (a.len != b.len) return a.len > b.len ? a : b;
    if (a.len == 0) return Item{0, 0};
    long long w = (a.ways + b.ways) % MOD;
    return Item{a.len, w};
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    if (!(cin >> N)) return 0;
    vector<pair<long long,long long> > pts(N);
    vector<long long> ys;
    ys.reserve(N);
    for (int i = 0; i < N; i++) {
        cin >> pts[i].first >> pts[i].second;
        ys.push_back(pts[i].second);
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int M = (int)ys.size();
    sort(pts.begin(), pts.end());
    vector<Item> bit(M + 1, Item{0, 0});
    auto query = [&](int idx) {
        Item res{0, 0};
        for (; idx > 0; idx -= idx & -idx) res = combine(res, bit[idx]);
        return res;
    };
    auto update = [&](int idx, Item val) {
        for (; idx <= M; idx += idx & -idx) bit[idx] = combine(bit[idx], val);
    };
    int i = 0;
    while (i < N) {
        int j = i;
        while (j < N && pts[j].first == pts[i].first) j++;
        vector<pair<int, Item> > pending;
        pending.reserve(j - i);
        for (int k = i; k < j; k++) {
            int yidx = (int)(lower_bound(ys.begin(), ys.end(), pts[k].second) - ys.begin()) + 1;
            Item prev = query(yidx - 1);
            Item cur;
            if (prev.len == 0) cur = Item{1, 1};
            else cur = Item{prev.len + 1, prev.ways};
            pending.push_back(make_pair(yidx, cur));
        }
        for (size_t t = 0; t < pending.size(); t++) update(pending[t].first, pending[t].second);
        i = j;
    }
    Item ans = query(M);
    cout << ans.len << "\n" << ans.ways % MOD << "\n";
    return 0;
}
