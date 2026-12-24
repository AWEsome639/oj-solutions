#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int A, B;
    if (!(cin >> A >> B)) return 0;
    int ra = (A - 1) / 3, rb = (B - 1) / 3;
    bool ok = (ra == rb) && (B == A + 1);
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
