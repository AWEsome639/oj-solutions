#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    bool ok = true;
    for (int i = 1; i < N; ++i) if (S[i] == S[i - 1]) { ok = false; break; }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
