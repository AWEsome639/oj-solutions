#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int X, Y;
    if (!(cin >> X >> Y)) return 0;
    int diff = Y - X;
    bool stairs = (diff > 0 && diff <= 2) || (diff < 0 && diff >= -3);
    cout << (stairs ? "Yes" : "No") << "\n";
    return 0;
}
