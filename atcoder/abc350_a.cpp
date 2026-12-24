#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int num = stoi(S.substr(3, 3));
    bool ok = (num >= 1 && num <= 349 && num != 316);
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
