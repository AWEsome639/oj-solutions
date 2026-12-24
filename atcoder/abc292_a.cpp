#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    for (char& c : S) c = (char)toupper((unsigned char)c);
    cout << S << "\n";
    return 0;
}
