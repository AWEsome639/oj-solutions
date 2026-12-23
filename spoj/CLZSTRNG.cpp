#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000009LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static long long C[105][105];
    C[0][0] = 1;
    for (int n = 1; n <= 100; ++n) {
        C[n][0] = C[n][n] = 1;
        for (int r = 1; r < n; ++r) C[n][r] = (C[n-1][r-1] + C[n-1][r]) % MOD;
    }
    string out;
    while (T--) {
        char b1[105], b2[105];
        scanf("%s %s", b1, b2);
        string s1 = b1, s2 = b2;
        int m, k;
        scanf("%d %d", &m, &k);
        int L = (int)s1.size();
        int d0 = 0;
        for (int i = 0; i < L; ++i) if (s1[i] != s2[i]) ++d0;
        vector<long long> cur(L + 1, 0), nxt(L + 1, 0);
        cur[d0] = 1;
        for (int step = 0; step < k; ++step) {
            fill(nxt.begin(), nxt.end(), 0);
            for (int d = 0; d <= L; ++d) {
                if (!cur[d]) continue;
                int lo = max(0, m - (L - d));
                int hi = min(d, m);
                for (int x = lo; x <= hi; ++x) {
                    int nd = d + m - 2 * x;
                    long long ways = C[d][x] * C[L - d][m - x] % MOD;
                    nxt[nd] = (nxt[nd] + cur[d] * ways) % MOD;
                }
            }
            cur.swap(nxt);
        }
        out += to_string(cur[0]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
