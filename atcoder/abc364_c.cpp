#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC364 C: he stops as soon as total sweetness > X OR total saltiness > Y.
// Let kA = smallest k>=1 with sum of k largest A > X, or N if total A <= X.
// Let kB = smallest k>=1 with sum of k largest B > Y, or N if total B <= Y.
// Upper bound: eating in descending-A order stops after at most kA dishes, so
// answer <= kA; similarly answer <= kB, hence answer <= min(kA,kB).
// Lower bound: for any order, after k < min(kA,kB) dishes both the sweetness
// and saltiness are at most the sum of the k largest respective values, which
// are <= X and <= Y. So he cannot stop before min(kA,kB) dishes.
// Therefore answer = min(kA,kB).
static int firstExceed(vector<ll> v, ll limit) {
    sort(v.begin(), v.end(), greater<ll>());
    ll s = 0;
    int n = (int)v.size();
    for (int i = 0; i < n; ++i) {
        s += v[i];
        if (s > limit) return i + 1;
    }
    return n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll X, Y;
    if (!(cin >> N >> X >> Y)) return 0;
    vector<ll> A(N), B(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    for (int i = 0; i < N; ++i) cin >> B[i];
    int ka = firstExceed(A, X);
    int kb = firstExceed(B, Y);
    cout << min(ka, kb) << '\n';
    return 0;
}
