#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    set<string> T;
    for (int i = 0; i < M; ++i) { string t; cin >> t; T.insert(t); }
    int ans = 0;
    for (int i = 0; i < N; ++i) if (T.count(S[i].substr(3, 3))) ++ans;
    cout << ans << "\n";
    return 0;
}
