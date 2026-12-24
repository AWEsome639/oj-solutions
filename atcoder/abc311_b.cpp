#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, D;
    if (!(cin >> N >> D)) return 0;
    vector<char> allFree(D, 1);
    for (int i = 0; i < N; ++i) {
        string s; cin >> s;
        for (int d = 0; d < D; ++d) if (s[d] != 'o') allFree[d] = 0;
    }
    int best = 0, cur = 0;
    for (int d = 0; d < D; ++d) {
        if (allFree[d]) { ++cur; best = max(best, cur); }
        else cur = 0;
    }
    cout << best << "\n";
    return 0;
}
