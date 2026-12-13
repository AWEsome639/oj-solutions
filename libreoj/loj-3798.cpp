#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> pre, suf;

void addItem(vector<int>& dp, int a, int b, int c) {
    for (int k = 1; c > 0; k <<= 1) {
        int take = min(k, c);
        c -= take;
        int wa = a * take, wb = b * take;
        for (int j = m; j >= wa; --j)
            dp[j] = max(dp[j], dp[j - wa] + wb);
    }
}

int main() {
    scanf("%d", &n);
    vector<int> A(n), B(n), C(n);
    int maxE = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d%d%d", &A[i], &B[i], &C[i]);
    }
    m = 1000;
    pre.assign(n + 1, vector<int>(m + 1, 0));
    suf.assign(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i) {
        pre[i] = pre[i - 1];
        addItem(pre[i], A[i - 1], B[i - 1], C[i - 1]);
    }
    for (int i = n - 1; i >= 0; --i) {
        suf[i] = suf[i + 1];
        addItem(suf[i], A[i], B[i], C[i]);
    }
    int q;
    scanf("%d", &q);
    while (q--) {
        int d, e;
        scanf("%d%d", &d, &e);
        int ans = 0;
        const vector<int>& L = pre[d];
        const vector<int>& R = suf[d + 1];
        for (int j = 0; j <= e; ++j)
            ans = max(ans, L[j] + R[e - j]);
        printf("%d\n", ans);
    }
    return 0;
}
// Time: O(n*m*log c + q*m), Memory: O(n*m)
