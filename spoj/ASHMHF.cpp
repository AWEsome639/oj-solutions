#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    for (int cas = 1; cas <= T; ++cas) {
        int N;
        scanf("%d", &N);
        vector<pair<long long, int>> a(N);
        for (int i = 0; i < N; ++i) {
            scanf("%lld", &a[i].first);
            a[i].second = i + 1;
        }
        sort(a.begin(), a.end());
        vector<long long> pre(N + 1, 0);
        for (int i = 0; i < N; ++i) pre[i + 1] = pre[i] + a[i].first;
        long long best = LLONG_MAX;
        int bestIdx = -1;
        for (int k = 0; k < N; ++k) {
            long long p = a[k].first;
            long long left = p * k - pre[k];
            long long right = (pre[N] - pre[k + 1]) - p * (N - 1 - k);
            long long s = left + right;
            if (s < best || (s == best && a[k].second < bestIdx)) {
                best = s;
                bestIdx = a[k].second;
            }
        }
        printf("Case %d: %d\n", cas, bestIdx);
    }
    return 0;
}
