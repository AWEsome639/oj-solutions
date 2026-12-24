#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    string S, T;
    if (!(cin >> N >> M)) return 0;
    if (!(cin >> S >> T)) return 0;
    bool pre = (T.compare(0, N, S) == 0);
    bool suf = (T.compare(M - N, N, S) == 0);
    int ans;
    if (pre && suf) ans = 0;
    else if (pre) ans = 1;
    else if (suf) ans = 2;
    else ans = 3;
    cout << ans << "\n";
    return 0;
}
