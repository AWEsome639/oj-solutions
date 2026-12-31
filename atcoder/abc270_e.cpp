#include <bits/stdc++.h>
using namespace std;
int main() {
    int N; long long K; scanf("%d %lld", &N, &K);
    vector<long long> A(N);
    for (auto &x : A) scanf("%lld", &x);
    long long lo = 0, hi = 1000000000000LL + 1;
    auto total = [&](long long m) {
        __int128 s = 0;
        for (auto &x : A) s += min(x, m);
        return s;
    };
    while (hi - lo > 1) {
        long long mid = (lo + hi) / 2;
        if (total(mid) <= (__int128)K) lo = mid; else hi = mid;
    }
    long long eaten = (long long)total(lo);
    for (auto &x : A) x = max(0LL, x - lo);
    long long rem = K - eaten;
    for (int i = 0; i < N && rem > 0; i++) if (A[i] > 0) { A[i]--; rem--; }
    for (int i = 0; i < N; i++) printf("%lld%c", A[i], i + 1 == N ? '\n' : ' ');
    return 0;
}
