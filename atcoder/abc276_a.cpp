#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int ans = -1;
    for (int i = 0; i < (int)S.size(); ++i)
        if (S[i] == 'a') ans = i + 1;
    cout << ans << "\n";
    return 0;
}
