#include <bits/stdc++.h>
using namespace std;

int n;
long long S, L;
vector<long long> H, A;

bool check(long long t) {
    __int128 sum = 0;
    for (int i = 0; i < n; ++i) {
        __int128 h = (__int128)H[i] + (__int128)A[i] * t;
        if (h >= L) {
            sum += h;
            if (sum >= S) return true;
        }
    }
    return sum >= S;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> S >> L;
    H.resize(n);
    A.resize(n);
    for (int i = 0; i < n; ++i) cin >> H[i];
    for (int i = 0; i < n; ++i) cin >> A[i];
    long long lo = 0, hi = (long long)2e18;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
// Time: O(n log 2e18), Memory: O(n)
