#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Y;
    if (!(cin >> Y)) return 0;
    bool leap = (Y % 4 == 0) && (Y % 100 != 0 || Y % 400 == 0);
    cout << (leap ? 366 : 365) << "\n";
    return 0;
}
