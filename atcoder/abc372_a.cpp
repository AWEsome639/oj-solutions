#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    string R;
    for (char c : S) if (c != '.') R += c;
    cout << R << "\n";
    return 0;
}
