#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<long long> a(N);
        long long sum = 0;
        for (int i = 0; i < N; ++i) { scanf("%lld", &a[i]); sum += a[i]; }
        long long lo = 0, hi = sum / K;
        while (lo < hi) {
            long long mid = lo + (hi - lo + 1) / 2;
            long long cap = 0;
            for (int i = 0; i < N; ++i) cap += min(a[i], mid);
            if (cap >= mid * (long long)K) lo = mid; else hi = mid - 1;
        }
        out += "Case " + to_string(tc) + ": " + to_string(lo) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
