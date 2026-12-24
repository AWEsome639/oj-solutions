#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B, C;
    if (!(cin >> A >> B >> C)) return 0;
    bool ok = (A == B && B == C) || (A + B == C) || (A + C == B) || (B + C == A);
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
