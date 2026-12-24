#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int S[8];
    for (int i = 0; i < 8; ++i) if (!(cin >> S[i])) return 0;
    bool ok = true;
    for (int i = 0; i < 8; ++i) {
        if (S[i] < 100 || S[i] > 675 || S[i] % 25 != 0) ok = false;
        if (i && S[i - 1] > S[i]) ok = false;
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
