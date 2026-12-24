#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    int ans = 0;
    for (int i = 0; i < N; ++i) { string s; cin >> s; if (s == "Takahashi") ++ans; }
    cout << ans << "\n";
    return 0;
}
