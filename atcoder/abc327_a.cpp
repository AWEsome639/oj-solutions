#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    bool ok = false;
    for (int i = 0; i + 1 < (int)S.size(); ++i) {
        if ((S[i] == 'a' && S[i + 1] == 'b') || (S[i] == 'b' && S[i + 1] == 'a')) { ok = true; break; }
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
