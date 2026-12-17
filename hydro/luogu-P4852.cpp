#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, m, c, d;
    if (scanf("%d %d %d %d", &n, &m, &c, &d) != 4) return 0;
    int L = c * n + m;
    vector<int> a(L + 1, 0);
    for (int i = 1; i <= L; i++) scanf("%d", &a[i]);

    vector<ll> pre(L + 1, 0);
    for (int i = 1; i <= L; i++) pre[i] = pre[i - 1] + a[i];

    const ll NEG = -(ll)4e18;

    // dp[s] = best total after placing i blocks and s singles (i*c+s cards used)
    vector<ll> dp(m + 1, NEG), ndp(m + 1, NEG);
    dp[0] = 0; // each transition adds one whole gap of singles then one block

    vector<vector<int>> par(n + 1, vector<int>(m + 1, -1));
    vector<int> dq(m + 2, 0);

    for (int i = 0; i < n; i++) {
        fill(ndp.begin(), ndp.end(), NEG);
        int head = 0, tail = 0, ptr = 0;
        for (int s2 = 0; s2 <= m; s2++) {
            while (ptr <= s2) {
                if (dp[ptr] != NEG) {
                    ll val = dp[ptr] - pre[ptr + i * c];
                    while (head < tail) {
                        int b = dq[tail - 1];
                        if (dp[b] - pre[b + i * c] <= val) tail--;
                        else break;
                    }
                    dq[tail++] = ptr;
                }
                ptr++;
            }
            while (head < tail && dq[head] < s2 - d) head++;
            int q = s2 + 1 + i * c; // start position of block i+1
            if (q > L) continue;
            if (head < tail) {
                int b = dq[head];
                ndp[s2] = dp[b] - pre[b + i * c] + pre[q - 1] + a[q];
                par[i + 1][s2] = b;
            }
        }
        dp.swap(ndp);
    }

    ll best = NEG;
    int bests = -1;
    for (int s = 0; s <= m; s++) {
        if (dp[s] == NEG) continue;
        if (m - s > d) continue; // trailing gap must be at most d
        ll val = dp[s] + pre[L] - pre[n * c + s];
        if (val > best) { best = val; bests = s; }
    }

    vector<int> starts(n, 0);
    int s = bests;
    for (int i = n; i >= 1; i--) {
        int q = s + 1 + (i - 1) * c;
        starts[i - 1] = q;
        s = par[i][s];
    }

    printf("%lld\n", best);
    for (int i = 0; i < n; i++) printf("%d ", starts[i]);
    printf("\n");
    return 0;
}
