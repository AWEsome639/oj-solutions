#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    int t = 0, a = 0;
    for (char c : S) { if (c == 'T') ++t; else ++a; }
    if (t != a) { cout << (t > a ? 'T' : 'A') << "\n"; return 0; }
    int k = t, ct = 0, ca = 0;
    for (char c : S) {
        if (c == 'T') ++ct; else ++ca;
        if (ct == k) { cout << 'T' << "\n"; return 0; }
        if (ca == k) { cout << 'A' << "\n"; return 0; }
    }
    return 0;
}
