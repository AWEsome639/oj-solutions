#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC313 C: one operation moves 1 unit from one element to another, so the
// minimum number of operations equals the minimum total positive surplus over
// the final targets. Final values must be q=floor(S/N) or q+1, with exactly
// r=S%N elements equal to q+1 (S=sum A). Assigning the larger targets to the
// largest current values minimizes the surplus (exchange argument). Sort A
// descending; first r positions target q+1, the rest target q; sum
// max(0, A[i]-target). Sum of surpluses equals sum of deficits since sums match.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<ll> A(N);
    ll S = 0;
    for (int i = 0; i < N; ++i) { cin >> A[i]; S += A[i]; }
    ll q = S / N;
    int r = (int)(S % N);
    sort(A.begin(), A.end(), greater<ll>());
    ll ans = 0;
    for (int i = 0; i < N; ++i) {
        ll target = q + (i < r ? 1 : 0);
        if (A[i] > target) ans += A[i] - target;
    }
    cout << ans << '\n';
    return 0;
}
