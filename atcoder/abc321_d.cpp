#include <bits/stdc++.h>
// AtCoder Cafeteria Set Meal Problem
// Author: OpenAI's ChatGPT

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input
    int N, M;
    ll P;
    cin >> N >> M >> P;
    vector<ll> A(N), B(M);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int j = 0; j < M; ++j) cin >> B[j];

    // Sort B and compute prefix sums
    sort(B.begin(), B.end());
    vector<ll> prefix(M + 1, 0); // prefix[0]=0
    for (int j = 0; j < M; ++j) {
        prefix[j + 1] = prefix[j] + B[j];
    }

    ll total = 0;
    for (int i = 0; i < N; ++i) {
        ll a = A[i];
        // For each a, find how many b such that a + b > P
        // That is, b > P - a
        ll need = P - a;
        // upper_bound returns iterator to first B[j] > need
        auto it = upper_bound(B.begin(), B.end(), need);
        int idx = it - B.begin(); // number of B[j] <= need
        // For B[0..idx-1], a + B[j] <= P, so use a + B[j]
        // For B[idx..M-1], a + B[j] > P, so use P

        // Sum for B[0..idx-1]
        ll cnt1 = idx;
        ll sum1 = a * cnt1 + prefix[cnt1];
        // Sum for B[idx..M-1]
        ll cnt2 = M - idx;
        ll sum2 = P * cnt2;

        total += sum1 + sum2;
    }

    cout << total << '\n';
    return 0;
}
