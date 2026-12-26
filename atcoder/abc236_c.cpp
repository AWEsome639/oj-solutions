#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<string> S(N), T(M);
    for (int i = 0; i < N; ++i) cin >> S[i];
    for (int i = 0; i < M; ++i) cin >> T[i];

    // Use unordered_set for fast lookup
    unordered_set<string> express_stops(T.begin(), T.end());

    for (int i = 0; i < N; ++i) {
        if (express_stops.count(S[i])) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
