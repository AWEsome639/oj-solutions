#include <bits/stdc++.h>
using namespace std;

const long long INF = (long long)4e18;

int n, K;
long long a[3005], pre[3005];
long long dpPrev[3005], dpCur[3005];

inline long long cost(int l, int r) {
    if (l > r) return 0;
    int m = (l + r) >> 1;
    long long leftPart = a[m] * (long long)(m - l + 1) - (pre[m] - pre[l - 1]);
    long long rightPart = (pre[r] - pre[m]) - a[m] * (long long)(r - m);
    return leftPart + rightPart;
}

void compute(int l, int r, int optl, int optr) {
    if (l > r) return;

    int mid = (l + r) >> 1;
    long long best = INF;
    int bestOpt = -1;
    int upper = min(optr, mid - 1);

    for (int j = optl; j <= upper; ++j) {
        long long val = dpPrev[j] + cost(j + 1, mid);
        if (val < best) {
            best = val;
            bestOpt = j;
        }
    }

    dpCur[mid] = best;
    compute(l, mid - 1, optl, bestOpt);
    compute(mid + 1, r, bestOpt, optr);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> K;

    for (int i = 1; i <= n; ++i) cin >> a[i];
    sort(a + 1, a + n + 1);

    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + a[i];

    if (K >= n) {
        cout << 0 << '\n';
        return 0;
    }

    for (int i = 1; i <= n; ++i) dpPrev[i] = cost(1, i);
    dpPrev[0] = 0;

    for (int k = 2; k <= K; ++k) {
        for (int i = 0; i <= n; ++i) dpCur[i] = INF;
        compute(k, n, k - 1, n - 1);
        for (int i = 0; i <= n; ++i) dpPrev[i] = dpCur[i];
    }

    cout << dpPrev[n] << '\n';
    return 0;
}
