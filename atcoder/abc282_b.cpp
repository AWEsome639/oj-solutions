#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<long long> mask(N, 0);
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        for (int j = 0; j < M; ++j)
            if (s[j] == 'o') mask[i] |= (1LL << j);
    }
    long long full = (1LL << M) - 1;
    int ans = 0;
    for (int x = 0; x < N; ++x)
        for (int y = x + 1; y < N; ++y)
            if ((mask[x] | mask[y]) == full) ++ans;
    cout << ans << "\n";
    return 0;
}
