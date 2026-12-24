#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, X, Y, Z;
    if (!(cin >> N >> X >> Y >> Z)) return 0;
    int lo = min(X, Y), hi = max(X, Y);
    cout << ((lo <= Z && Z <= hi) ? "Yes" : "No") << "\n";
    return 0;
}
