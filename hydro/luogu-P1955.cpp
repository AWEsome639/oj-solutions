#include <bits/stdc++.h>
using namespace std;

// Disjoint set union with path halving.
struct DSU {
    vector<int> p;
    void init(int n) {
        p.resize(n);
        for (int i = 0; i < n; ++i) p[i] = i;
    }
    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    void uni(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) p[a] = b;
    }
};

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n), b(n), e(n);
        vector<int> all;
        all.reserve(2 * n);
        for (int i = 0; i < n; ++i) {
            scanf("%d %d %d", &a[i], &b[i], &e[i]);
            all.push_back(a[i]);
            all.push_back(b[i]);
        }
        // Coordinate compression: map every index to a small dense id.
        sort(all.begin(), all.end());
        all.erase(unique(all.begin(), all.end()), all.end());
        int m = (int)all.size();
        DSU d;
        d.init(m);

        // Step 1: apply all equality constraints.
        for (int i = 0; i < n; ++i) {
            if (e[i] == 1) {
                int u = (int)(lower_bound(all.begin(), all.end(), a[i]) - all.begin());
                int v = (int)(lower_bound(all.begin(), all.end(), b[i]) - all.begin());
                d.uni(u, v);
            }
        }

        // Step 2: an inequality must connect two different components.
        bool ok = true;
        for (int i = 0; i < n && ok; ++i) {
            if (e[i] == 0) {
                int u = (int)(lower_bound(all.begin(), all.end(), a[i]) - all.begin());
                int v = (int)(lower_bound(all.begin(), all.end(), b[i]) - all.begin());
                if (d.find(u) == d.find(v)) ok = false;
            }
        }
        printf("%s\n", ok ? "YES" : "NO");
    }
    return 0;
}
