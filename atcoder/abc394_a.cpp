#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    string res;
    for (char c : S) if (c == '2') res += c;
    cout << res << "\n";
    return 0;
}
