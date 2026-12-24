#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long X, Y, Z;
    if (!(cin >> X >> Y >> Z)) return 0;
    bool blocked = ((X > 0 && Y > 0) || (X < 0 && Y < 0)) && llabs(X) > llabs(Y);
    if (!blocked) { cout << llabs(X) << "\n"; return 0; }
    bool reachZ = ((Z > 0 && Y < 0) || (Z < 0 && Y > 0)) || llabs(Z) < llabs(Y);
    if (!reachZ) { cout << -1 << "\n"; return 0; }
    cout << llabs(Z) + llabs(X - Z) << "\n";
    return 0;
}
