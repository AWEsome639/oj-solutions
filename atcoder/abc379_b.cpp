#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    string S;
    cin >> S;
    int ans = 0, run = 0;
    for (char c : S) {
        if (c == 'O') ++run;
        else { ans += run / K; run = 0; }
    }
    ans += run / K;
    cout << ans << "\n";
    return 0;
}
