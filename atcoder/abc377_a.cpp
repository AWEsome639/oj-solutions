#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    sort(S.begin(), S.end());
    cout << (S == "ABC" ? "Yes" : "No") << "\n";
    return 0;
}
