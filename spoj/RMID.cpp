#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int x;
    vector<int> toks;
    while (cin >> x) {
        if (x != 0) {
            toks.push_back(x);
            continue;
        }
        if (toks.empty()) continue;
        vector<int> vals;
        for (int t : toks) if (t > 0) vals.push_back(t);
        int n = (int)vals.size();
        vector<int> bit(n + 1, 0);
        auto add = [&](int idx, int v) {
            for (; idx <= n; idx += idx & -idx) bit[idx] += v;
        };
        auto kth = [&](int k) {
            int idx = 0;
            int step = 1;
            while ((step << 1) <= n) step <<= 1;
            for (; step; step >>= 1) {
                int ni = idx + step;
                if (ni <= n && bit[ni] < k) {
                    idx = ni;
                    k -= bit[ni];
                }
            }
            return idx + 1;
        };
        int alive = 0, nextIdx = 0;
        for (int t : toks) {
            if (t > 0) {
                ++nextIdx;
                ++alive;
                add(nextIdx, 1);
            } else if (t == -1) {
                int k = (alive + 1) / 2;
                int pos = kth(k);
                cout << vals[pos - 1] << '\n';
                add(pos, -1);
                --alive;
            }
        }
        // empty line after each test case
        cout << '\n';
        toks.clear();
    }
    return 0;
}
