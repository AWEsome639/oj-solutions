#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    bool ok = (bool)isupper((unsigned char)S[0]);
    for (int i = 1; ok && i < (int)S.size(); ++i) if (!islower((unsigned char)S[i])) ok = false;
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
