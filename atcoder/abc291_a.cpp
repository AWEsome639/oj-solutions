#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    for (int i = 0; i < (int)S.size(); ++i) {
        if (isupper((unsigned char)S[i])) { cout << i + 1 << "\n"; return 0; }
    }
    return 0;
}
