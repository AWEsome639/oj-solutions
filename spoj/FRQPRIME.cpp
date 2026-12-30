#include <cstdio>
#include <vector>

int main() {
    int maxN = 100000;
    std::vector<char> isp(maxN + 1, 1);
    isp[0] = isp[1] = 0;
    for (int i = 2; i * i <= maxN; i++)
        if (isp[i])
            for (int j = i * i; j <= maxN; j += i) isp[j] = 0;
    std::vector<int> pre(maxN + 1, 0);
    for (int i = 1; i <= maxN; i++) pre[i] = pre[i - 1] + isp[i];

    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N, K;
        scanf("%d %d", &N, &K);
        long long ans = 0;
        for (int L = 2; L <= N; L++) {
            int need = pre[L - 1] + K;          /* smallest count of primes needed in [1..R] */
            if (need > pre[N]) continue;
            int lo = L, hi = N, first = -1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                if (pre[mid] >= need) { first = mid; hi = mid - 1; }
                else lo = mid + 1;
            }
            if (first >= 0) ans += (long long)N - first + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
