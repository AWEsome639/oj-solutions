#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long X;
    if (!(cin >> X)) return 0;
    long long res;
    if (X >= 0) res = (X + 9) / 10;
    else res = X / 10;
    cout << res << "\n";
    return 0;
}
