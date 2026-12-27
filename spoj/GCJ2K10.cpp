#include <bits/stdc++.h>
using namespace std;

// Fenwick (binary indexed) tree for prefix sums, 1-indexed
struct Fenwick {
    int n;
    vector<int> tree;
    Fenwick() : n(0) {}
    explicit Fenwick(int size) : n(size), tree(size + 1, 0) {}
    void add(int pos, int val) {
        for (int i = pos; i <= n; i += i & (-i)) tree[i] += val;
    }
    // number of inserted elements with index <= pos
    int query(int pos) const {
        int s = 0;
        for (int i = pos; i > 0; i -= i & (-i)) s += tree[i];
        return s;
    }
};

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    const int MAXB = 10000;
    for (int tc = 1; tc <= T; ++tc) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        vector<pair<int, int> > wires(n);
        for (int i = 0; i < n; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            wires[i] = make_pair(a, b);
        }
        // sort by left endpoint height ascending
        sort(wires.begin(), wires.end());

        Fenwick bit(MAXB);
        long long cnt = 0;
        for (int i = 0; i < n; ++i) {
            int b = wires[i].second;
            // elements already inserted with value <= b
            int le = bit.query(b);
            // remaining inserted elements have value > b -> inversions
            cnt += (long long)i - (long long)le;
            bit.add(b, 1);
        }
        printf("Case #%d: %lld\n", tc, cnt);
    }
    return 0;
}
