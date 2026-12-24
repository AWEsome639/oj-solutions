#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int r = -1, m = -1;
    for (int i = 0; i < (int)S.size(); ++i) {
        if (S[i] == 'R') r = i;
        if (S[i] == 'M') m = i;
    }
    cout << (r < m ? "Yes" : "No") << "\n";
    return 0;
}
