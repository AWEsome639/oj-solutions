#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    bool ok = true;
    for (int i = 0; i + 1 < N - 1; ++i) {
        if (S[i] == "sweet" && S[i + 1] == "sweet") { ok = false; break; }
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
