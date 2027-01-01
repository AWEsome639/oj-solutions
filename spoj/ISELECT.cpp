#include <bits/stdc++.h>
using namespace std;

// ISELECT - Interesting Selection
// Circular N segments. Each segment: cold drink (+A[i]) or poison (-B[i]).
// No two adjacent segments may both choose cold drink (segment N-1 and 0 are adjacent).
// Every segment must pick one. Maximize total energy (may be negative).
//
// Reduce: baseline = sum(-B[i]); choosing cold drink at i adds w[i] = A[i]+B[i].
// Then pick an independent set (no neighbours) on a cycle maximizing added weight,
// empty set allowed. Answer = -sum(B) + max cycle-independent-set weight.

typedef long long ll;

// Max independent-set weight on linear interval [l,r], empty allowed.
ll linearMax(const vector<ll>& w, int l, int r) {
    if (l > r) return 0;
    ll prev2 = 0, prev1 = 0;
    for (int i = l; i <= r; ++i) {
        ll cur = max(prev1, prev2 + w[i]);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<ll> A(N), B(N), w(N);
        ll sumB = 0;
        for (int i = 0; i < N; ++i) cin >> A[i];
        for (int i = 0; i < N; ++i) {
            cin >> B[i];
            sumB += B[i];
            w[i] = A[i] + B[i];
        }

        ll best;
        if (N == 1) {
            best = max(-B[0], A[0]);
        } else {
            // Case 1: segment 0 takes poison -> segments 1..N-1 linear.
            ll incA = linearMax(w, 1, N - 1);
            // Case 2: segment 0 takes cold drink -> 1 and N-1 take poison, 2..N-2 linear.
            ll incB = w[0] + linearMax(w, 2, N - 2);
            ll inc = max(incA, incB);
            best = -sumB + inc;
        }
        cout << best << '\n';
    }
    return 0;
}
