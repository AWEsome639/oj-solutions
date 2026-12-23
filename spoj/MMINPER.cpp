#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> bit;

    void init(int size) {
        n = size;
        bit.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) bit[i] = i & -i;
    }

    void add(int idx, int delta) {
        for (; idx <= n; idx += idx & -idx) bit[idx] += delta;
    }

    int kth(int k) {
        int idx = 0;
        int step = 1;
        while ((step << 1) <= n) step <<= 1;
        for (; step > 0; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n && bit[nxt] < k) {
                idx = nxt;
                k -= bit[nxt];
            }
        }
        return idx + 1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    while (cin >> n >> m) {
        if (n == -1 && m == -1) break;

        Fenwick fw;
        fw.init((int)n);

        long long remaining = m;

        for (long long k = n; k >= 1; --k) {
            long long maxRest = (k - 1) * (k - 2) / 2;
            long long need = remaining - maxRest;
            if (need < 0) need = 0;

            int x = fw.kth((int)need + 1);
            if (k == n) cout << x;
            else cout << ' ' << x;

            fw.add(x, -1);
            remaining -= need;
        }

        cout << '\n';
    }

    return 0;
}
