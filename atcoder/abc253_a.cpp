#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b, c;
    if (!(cin >> a >> b >> c)) return 0;
    bool ok = (a <= b && b <= c) || (c <= b && b <= a);
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
