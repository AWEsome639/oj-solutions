#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<int> w(n);
        for (int i = 0; i < n; ++i) scanf("%d", &w[i]);
        vector<int> bit(n + 1, 0);
        for (int i = 1; i <= n; ++i) bit[i] = i & -i;
        int highMask = 1;
        while ((highMask << 1) <= n) highMask <<= 1;
        auto kth = [&](int k) {
            int idx = 0;
            for (int step = highMask; step > 0; step >>= 1) {
                int nxt = idx + step;
                if (nxt <= n && bit[nxt] < k) { idx = nxt; k -= bit[nxt]; }
            }
            return idx + 1;
        };
        auto removeAt = [&](int pos) {
            for (int i = pos; i <= n; i += i & -i) bit[i]--;
        };
        vector<int> ans(n);
        for (int i = n; i >= 1; --i) {
            int k = i - w[i - 1];
            int pos = kth(k);
            ans[i - 1] = pos;
            removeAt(pos);
        }
        for (int i = 0; i < n; ++i) {
            if (i) out.push_back(' ');
            out += to_string(ans[i]);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
