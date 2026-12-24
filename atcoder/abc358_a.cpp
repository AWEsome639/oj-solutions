#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S, T;
    if (!(cin >> S >> T)) return 0;
    cout << ((S == "AtCoder" && T == "Land") ? "Yes" : "No") << "\n";
    return 0;
}
