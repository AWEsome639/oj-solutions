#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];

    // The maximum value of f(m) is achieved when m = lcm(a_i) - 1
    // because for each a_i, (m mod a_i) is maximized when m = k*a_i - 1.
    // Since lcm can be huge, we can compute the sum of (a_i - 1) directly.
    // Actually, for any m, m mod a_i <= a_i - 1, and equality holds when m is a multiple of a_i minus 1.
    // The maximum possible sum is sum(a_i - 1) if there exists m such that m ≡ -1 mod a_i for all i.
    // By Chinese Remainder Theorem, such m exists modulo lcm(a_i), so the maximum is sum(a_i - 1).
    long long ans = 0;
    for (int x : a) ans += x - 1;
    cout << ans << '\n';
    return 0;
}
