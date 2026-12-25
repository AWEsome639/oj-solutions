#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long MOD = 1000000007LL;

    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    long long sum = 0;
    long long ans = 0;

    // sum holds sum of A[0..i-1]
    for (int i = 0; i < N; ++i) {
        ans = (ans + (sum % MOD) * (A[i] % MOD)) % MOD;
        sum = (sum + A[i]) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
