#include <bits/stdc++.h>
using namespace std;
static bool isPal(const string& s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) { if (s[l] != s[r]) return false; ++l; --r; }
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            if (isPal(S[i] + S[j])) { cout << "Yes\n"; return 0; }
        }
    cout << "No\n";
    return 0;
}
