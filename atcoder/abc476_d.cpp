#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    ll K, X, Y;
    cin >> N >> M >> K >> X >> Y;

    vector<ll> A(N), B(M);
    for (int i = 0; i < N; i++) cin >> A[i];
    for (int j = 0; j < M; j++) cin >> B[j];

    sort(A.begin(), A.end());

    vector<pair<ll, ll>> drinks;
    drinks.reserve(M);
    for (int j = 0; j < M; j++) {
        ll c = (B[j] + K - 1) / K;
        drinks.push_back({c, B[j]});
    }
    sort(drinks.begin(), drinks.end());

    vector<ll> prefA(N + 1, 0), prefC(M + 1, 0), prefB(M + 1, 0);
    for (int i = 0; i < N; i++) prefA[i + 1] = prefA[i] + A[i];
    for (int j = 0; j < M; j++) {
        prefC[j + 1] = prefC[j] + drinks[j].first;
        prefB[j + 1] = prefB[j] + drinks[j].second;
    }

    ll totalValue = X + K * Y;
    ll ans = 0;
    int mid = N;

    for (int d = 0; d <= M; d++) {
        if (prefC[d] > Y) break;
        ll moneyLeft = totalValue - prefB[d];
        while (mid > 0 && prefA[mid] > moneyLeft) mid--;
        ans = max(ans, (ll)d + mid);
    }

    cout << ans << "\n";
    return 0;
}
