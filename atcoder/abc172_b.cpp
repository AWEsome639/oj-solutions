#include <bits/stdc++.h>
using namespace std;

// Compare S and T character by character
// Count positions where S[i] != T[i]

int main() {
    string S, T;
    cin >> S >> T;
    int n = S.size();
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (S[i] != T[i]) ++ans;
    }
    cout << ans << endl;
    return 0;
}
