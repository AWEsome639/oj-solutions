#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    for (char c = 'a'; c <= 'z'; ++c) {
        int cnt = 0;
        for (char ch : S) if (ch == c) ++cnt;
        if (cnt == 1) { cout << c << "\n"; return 0; }
    }
    cout << -1 << "\n";
    return 0;
}
