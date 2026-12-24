#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    string S;
    cin >> S;
    int ans = 0;
    for (int i = 0; i + 2 < N; ++i)
        if (S[i] == '#' && S[i + 1] == '.' && S[i + 2] == '#') ++ans;
    cout << ans << "\n";
    return 0;
}
