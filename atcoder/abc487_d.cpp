#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<ll, ll> pll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<pll> S(N), T(M);
    for (int i = 0; i < N; i++) cin >> S[i].first >> S[i].second;
    for (int i = 0; i < M; i++) cin >> T[i].first >> T[i].second;
    sort(S.begin(), S.end());
    sort(T.begin(), T.end());

    if (N == M) {
        ll dr = T[0].first - S[0].first;
        ll dc = T[0].second - S[0].second;
        bool ok = true;
        for (int i = 0; i < N; i++) {
            if (S[i].first + dr != T[i].first || S[i].second + dc != T[i].second) {
                ok = false;
                break;
            }
        }
        if (ok) {
            cout << 1 << "\n";
            cout << dr << " " << dc << "\n";
        } else {
            cout << -1 << "\n";
        }
        return 0;
    }

    if (M < N || M > 2 * N) {
        cout << -1 << "\n";
        return 0;
    }

    ll ar = T[0].first - S[0].first;
    ll ac = T[0].second - S[0].second;
    for (int i = 0; i < N; i++) {
        pll p = {S[i].first + ar, S[i].second + ac};
        if (!binary_search(T.begin(), T.end(), p)) {
            cout << -1 << "\n";
            return 0;
        }
    }

    ll br = T[M - 1].first - S[N - 1].first;
    ll bc = T[M - 1].second - S[N - 1].second;

    for (int i = 0; i < N; i++) {
        pll p = {S[i].first + br, S[i].second + bc};
        if (!binary_search(T.begin(), T.end(), p)) {
            cout << -1 << "\n";
            return 0;
        }
    }

    for (int i = 0; i < M; i++) {
        pll inFirst = {T[i].first - ar, T[i].second - ac};
        if (binary_search(S.begin(), S.end(), inFirst)) continue;
        pll inSecond = {T[i].first - br, T[i].second - bc};
        if (!binary_search(S.begin(), S.end(), inSecond)) {
            cout << -1 << "\n";
            return 0;
        }
    }

    cout << 2 << "\n";
    cout << ar << " " << ac << "\n";
    cout << br << " " << bc << "\n";
    return 0;
}
