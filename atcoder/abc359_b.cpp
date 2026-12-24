#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> first(N + 1, -1), second(N + 1, -1);
    for (int i = 0; i < 2 * N; ++i) {
        int x; cin >> x;
        if (first[x] == -1) first[x] = i; else second[x] = i;
    }
    int ans = 0;
    for (int c = 1; c <= N; ++c) if (second[c] - first[c] == 2) ++ans;
    cout << ans << "\n";
    return 0;
}
