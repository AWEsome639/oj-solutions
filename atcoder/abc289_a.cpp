#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    for (char& c : s) c = (c == '0' ? '1' : '0');
    cout << s << "\n";
    return 0;
}
