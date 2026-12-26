#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Find the largest i such that i*(i+1)/2 <= x
ll findRow(ll x) {
    ll lo = 0, hi = 2000000000LL;
    while (lo < hi) {
        ll mid = (lo + hi + 1) / 2;
        if (mid * (mid + 1) / 2 <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    vector<ll> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];

    // prefix sums of A
    vector<ll> P(N + 1, 0);
    for (int i = 1; i <= N; i++) P[i] = P[i - 1] + A[i];

    // prefix sums of P: S[i] = P[1] + P[2] + ... + P[i]
    vector<ll> S(N + 1, 0);
    for (int i = 1; i <= N; i++) S[i] = S[i - 1] + P[i];

    // sum of B[1..x] where x >= 0
    // B is built by appending (A_1..A_i) for i = 1..N
    // Position x falls in row r = findRow(x), meaning rows 1..r are complete
    // and we have taken the first (x - r*(r+1)/2) elements of row (r+1).
    // Sum of complete rows 1..r = S[r]
    // Partial row (r+1): first k elements sum to P[k]
    auto sumB = [&](ll x) -> ll {
        if (x <= 0) return 0;
        ll r = findRow(x);
        if (r > N) r = N;
        ll k = x - r * (r + 1) / 2;
        if (k > N) k = N;
        return S[r] + P[k];
    };

    while (Q--) {
        ll L, R;
        cin >> L >> R;
        cout << sumB(R) - sumB(L - 1) << "\n";
    }

    return 0;
}
