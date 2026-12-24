#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int n = (int)S.size();
    long long ans = 0;
    for (int j = 1; j < n - 1; ++j) {
        if (S[j] != 'B') continue;
        int maxd = min(j, n - 1 - j);
        for (int d = 1; d <= maxd; ++d) {
            if (S[j - d] == 'A' && S[j + d] == 'C') ++ans;
        }
    }
    cout << ans << "\n";
    return 0;
}
