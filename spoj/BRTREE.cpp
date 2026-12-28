#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    long long N, K;
    const long long LIMIT = 1234567890LL;
    while (cin >> N >> K) {
        if (N == 0) break;
        if (K == 0) {
            __int128 ans = (__int128)N - 1;
            if (ans > LIMIT) ans = (__int128)LIMIT + 1;
            cout << (long long)ans << '\n';
            continue;
        }
        if (K == 1) {
            long long lo = 2, hi = 100000;
            while (lo < hi) {
                long long mid = (lo + hi) / 2;
                __int128 t = (__int128)mid * (mid - 1) / 2;
                if (t > LIMIT) hi = mid; else lo = mid + 1;
            }
            long long Y = lo;
            long long nUse = min(N, Y);
            __int128 ans = (__int128)nUse * (nUse - 1) / 2;
            cout << (long long)ans << '\n';
            continue;
        }
        // K >= 2: simulate birth counts until year N or first total > LIMIT
        vector<long long> birth(2000, 0);
        birth[1] = 1;
        long long nodes = 1;          // nodes alive before year 2 (cumulative births)
        long long window = 1;         // sum of births[max(1,t-K)..t-1] for next t
        __int128 total = 0;
        long long year = 1;
        long long result = 0;
        if (N == 1) {
            cout << 0 << '\n';
            continue;
        }
        while (year < N) {
            long long t = year + 1;
            total += nodes;           // all existing nodes gain weight 1
            long long born = window;
            birth[t] = born;
            if (t - K >= 1) window -= birth[(size_t)(t - K)];
            window += born;
            nodes += born;
            year = t;
            if (total > LIMIT) { result = (long long)total; break; }
        }
        if (result == 0) result = (long long)total;
        cout << result << '\n';
    }
    return 0;
}
