#include <bits/stdc++.h>
using namespace std;

// ABC369 C: count arithmetic-progression subarrays.
// Every single-element subarray is an AP (N of them).
// For length >= 2, a subarray is an AP iff all adjacent differences inside it
// are equal. Let run be the number of consecutive equal differences ending at
// difference i = A[i]-A[i-1]. Then exactly run AP subarrays of length >= 2 end
// at position i, so add run for each i.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    long long ans = N;
    long long run = 0;
    long long prevDiff = 0;
    for (int i = 1; i < N; ++i) {
        long long d = A[i] - A[i - 1];
        if (i == 1 || d != prevDiff) run = 1;
        else ++run;
        ans += run;
        prevDiff = d;
    }
    cout << ans << '\n';
    return 0;
}
