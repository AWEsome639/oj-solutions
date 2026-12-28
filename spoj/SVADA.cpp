#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    long long T;
    if (!(cin >> T)) return 0;
    int N; cin >> N;
    vector<long long> A(N), B(N);
    for (int i = 0; i < N; i++) cin >> A[i] >> B[i];
    int M; cin >> M;
    vector<long long> C(M), D(M);
    for (int i = 0; i < M; i++) cin >> C[i] >> D[i];
    auto countFirst = [&](long long t) -> long long {
        long long tot = 0;
        for (int i = 0; i < N; i++) {
            if (t >= A[i]) tot += 1 + (t - A[i]) / B[i];
            if (tot > (long long)4e18) return tot;
        }
        return tot;
    };
    auto countSecond = [&](long long t) -> long long {
        long long tot = 0;
        for (int i = 0; i < M; i++) {
            if (t >= C[i]) tot += 1 + (t - C[i]) / D[i];
            if (tot > (long long)4e18) return tot;
        }
        return tot;
    };
    auto minTime = [&](long long x, bool first) -> long long {
        long long lo = 0, hi = T;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            long long c = first ? countFirst(mid) : countSecond(mid);
            if (c >= x) hi = mid; else lo = mid + 1;
        }
        return lo;
    };
    long long lo = 1, hi = 1;
    while (minTime(hi, true) + minTime(hi, false) < T) hi *= 2;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (minTime(mid, true) + minTime(mid, false) >= T) hi = mid;
        else lo = mid + 1;
    }
    long long x = lo;
    cout << minTime(x, true) << '\n';
    return 0;
}
