#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<ll> X(N);
    for (int i = 0; i < N; i++) cin >> X[i];

    const ll INF = (1LL << 62);
    for (int k = 0; k < N; k++) {
        if (N == 1) {
            cout << 0 << "\n";
            continue;
        }
        ll ans = INF;
        if (k + 1 < N) {
            ll rightmost = (X[N - 1] - X[k]) / 2;
            ll leftmostAfterRight = (X[k + 1] - X[0]) / 2;
            ans = min(ans, max(rightmost, leftmostAfterRight));
        }
        if (k > 0) {
            ll leftmost = (X[k] - X[0]) / 2;
            ll rightmostAfterLeft = (X[N - 1] - X[k - 1]) / 2;
            ans = min(ans, max(leftmost, rightmostAfterLeft));
        }
        cout << ans << "\n";
    }
    return 0;
}
