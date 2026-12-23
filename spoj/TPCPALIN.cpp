#include <bits/stdc++.h>
using namespace std;
static const int MOD = 3210121;
int main() {
    char b1[505], b2[505];
    if (scanf("%s %s", b1, b2) != 2) return 0;
    string s1 = b1, s2 = b2;
    int n1 = (int)s1.size(), n2 = (int)s2.size();
    int total = n1 + n2;
    int P = total / 2;
    int W = n1 + 1;
    vector<int> cur(W * W, 0), nxt(W * W, 0);
    cur[0] = 1;
    for (int t = 0; t < P; ++t) {
        fill(nxt.begin(), nxt.end(), 0);
        int llo = max(0, t - n2), lhi = min(n1, t);
        for (int l1 = llo; l1 <= lhi; ++l1) {
            int l2 = t - l1;
            for (int r1 = llo; r1 <= lhi; ++r1) {
                int val = cur[l1 * W + r1];
                if (!val) continue;
                int r2 = t - r1;
                int rem1 = n1 - l1 - r1;
                int rem2 = n2 - l2 - r2;
                if (rem1 < 0 || rem2 < 0) continue;
                // left s1, right s1
                if (rem1 >= 2 && s1[l1] == s1[n1 - 1 - r1]) {
                    int &z = nxt[(l1 + 1) * W + (r1 + 1)];
                    z += val; if (z >= MOD) z -= MOD;
                }
                // left s2, right s2
                if (rem2 >= 2 && s2[l2] == s2[n2 - 1 - r2]) {
                    int &z = nxt[l1 * W + r1];
                    z += val; if (z >= MOD) z -= MOD;
                }
                if (rem1 >= 1 && rem2 >= 1) {
                    // left s1, right s2
                    if (s1[l1] == s2[n2 - 1 - r2]) {
                        int &z = nxt[(l1 + 1) * W + r1];
                        z += val; if (z >= MOD) z -= MOD;
                    }
                    // left s2, right s1
                    if (s2[l2] == s1[n1 - 1 - r1]) {
                        int &z = nxt[l1 * W + (r1 + 1)];
                        z += val; if (z >= MOD) z -= MOD;
                    }
                }
            }
        }
        cur.swap(nxt);
    }
    long long ans = 0;
    if (total % 2 == 0) {
        for (int l1 = 0; l1 <= n1; ++l1) {
            int r1 = n1 - l1;
            if (r1 < 0 || r1 > n1) continue;
            int l2 = P - l1, r2 = P - r1;
            if (l2 < 0 || l2 > n2 || r2 < 0 || r2 > n2) continue;
            ans += cur[l1 * W + r1];
        }
    } else {
        for (int l1 = 0; l1 <= n1; ++l1) {
            int l2 = P - l1;
            if (l2 < 0 || l2 > n2) continue;
            for (int r1 = 0; r1 <= n1; ++r1) {
                int r2 = P - r1;
                if (r2 < 0 || r2 > n2) continue;
                ans += cur[l1 * W + r1];
            }
        }
    }
    ans %= MOD;
    printf("%lld\n", ans);
    return 0;
}
