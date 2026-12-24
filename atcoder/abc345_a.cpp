#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int n = (int)S.size();
    bool ok = (n >= 3) && (S[0] == '<') && (S[n - 1] == '>');
    for (int i = 1; ok && i < n - 1; ++i) if (S[i] != '=') ok = false;
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
