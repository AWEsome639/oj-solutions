#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    cout << (S[0] - '0') * (S[2] - '0') << "\n";
    return 0;
}
