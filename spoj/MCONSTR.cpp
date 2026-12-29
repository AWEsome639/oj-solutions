#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;
        vector<string> e(n);
        for (int i = 0; i < n; i++) cin >> e[i];
        string text, line;
        for (int i = 0; i < m; i++) { cin >> line; text += line; }
        int T = (int)text.size();
        int totalLen = 0;
        for (int i = 0; i < n; i++) totalLen += (int)e[i].size();
        if (totalLen > T) { cout << "0\n"; continue; }
        int W = (T + 64) / 64; // ceil((T+1)/64)
        int masks = 1 << n;
        vector<ull> f((size_t)masks * W, 0);
        vector<ull> mat((size_t)n * W, 0);
        // match bitsets
        for (int i = 0; i < n; i++) {
            int len = (int)e[i].size();
            ull *mi = &mat[(size_t)i * W];
            for (int p = 0; p + len <= T; p++) {
                if (memcmp(text.data() + p, e[i].data(), len) == 0) {
                    mi[p >> 6] |= 1ULL << (p & 63);
                }
            }
        }
        // base f[0]: all positions 0..T
        ull *base = &f[0];
        for (int p = 0; p <= T; p++) base[p >> 6] |= 1ULL << (p & 63);
        vector<int> elen(n);
        for (int i = 0; i < n; i++) elen[i] = (int)e[i].size();
        for (int mask = 1; mask < masks; mask++) {
            ull *out = &f[(size_t)mask * W];
            int mm = mask;
            while (mm) {
                int i = __builtin_ctz((unsigned)mm);
                mm &= mm - 1;
                int pm = mask ^ (1 << i);
                const ull *prev = &f[(size_t)pm * W];
                const ull *mi = &mat[(size_t)i * W];
                int sh = elen[i];
                if (sh == 0) continue;
                for (int j = 0; j < W; j++) {
                    ull v = prev[j] >> sh;
                    if (j + 1 < W) v |= prev[j + 1] << (64 - sh);
                    out[j] |= v & mi[j];
                }
            }
        }
        const ull *full = &f[(size_t)(masks - 1) * W];
        long long ans = 0;
        for (int j = 0; j < W; j++) ans += __builtin_popcountll(full[j]);
        cout << ans << '\n';
    }
    return 0;
}
