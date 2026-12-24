#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    bool ok = (S.size() == 8);
    if (ok) {
        ok = (S[0] >= 'A' && S[0] <= 'Z') && (S[7] >= 'A' && S[7] <= 'Z');
        ok = ok && (S[1] >= '1' && S[1] <= '9');
        for (int i = 2; i <= 6 && ok; ++i)
            if (!(S[i] >= '0' && S[i] <= '9')) ok = false;
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
