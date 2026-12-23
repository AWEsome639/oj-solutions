#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> t(n + 1);
    for (int i = 1; i <= n; ++i) cin >> t[i];

    // f[l][r]: minimum worst-case time when the boundary lies in [l, r].
    vector<vector<int>> f(n + 2, vector<int>(n + 2, 0));

    int W = n + 2;

    // Monotone deques for the A values of each row l.
    vector<unsigned short> aq((n + 2) * W);
    vector<int> headA(n + 2, 0), tailA(n + 2, 0);
    vector<int> pA(n + 2);
    for (int l = 0; l <= n; ++l) pA[l] = l;

    // Monotone deque for the B values of the current column r.
    vector<int> bq(n + 2);

    for (int r = 1; r <= n; ++r) {
        int pB = r;
        int bh = 0, bt = 0;

        for (int l = r - 1; l >= 0; --l) {
            // Largest i with f[l][i-1] <= f[i][r].
            while (pB > l + 1 && f[l][pB - 1] > f[pB][r]) {
                --pB;
            }

            int i = l + 1;
            int vB = t[i] + f[i][r];

            // Add B[i] to the back; indices are kept in decreasing order.
            while (bt > bh) {
                int j = bq[bt - 1];
                int old = t[j] + f[j][r];
                if (old >= vB) --bt;
                else break;
            }
            bq[bt++] = i;

            while (bh < bt && bq[bh] > pB) ++bh;
            int bmin = t[bq[bh]] + f[bq[bh]][r];

            while (pA[l] < r && f[l][pA[l]] <= f[pA[l] + 1][r]) {
                ++pA[l];
            }
            int p = pA[l];

            int base = l * W;
            int vA = t[r] + f[l][r - 1];

            // Add A[r] to the back; indices are kept in increasing order.
            while (tailA[l] > headA[l]) {
                int idx = aq[base + tailA[l] - 1];
                int old = t[idx] + f[l][idx - 1];
                if (old >= vA) --tailA[l];
                else break;
            }
            aq[base + tailA[l]++] = (unsigned short)r;

            while (headA[l] < tailA[l] && aq[base + headA[l]] < p + 1) {
                ++headA[l];
            }

            int ans = bmin;
            if (p < r) {
                int idx = aq[base + headA[l]];
                int amin = t[idx] + f[l][idx - 1];
                if (amin < ans) ans = amin;
            }

            f[l][r] = ans;
        }
    }

    cout << f[0][n] << '\n';
    return 0;
}
