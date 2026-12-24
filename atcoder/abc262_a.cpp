#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Y;
    if (!(cin >> Y)) return 0;
    int add = ((2 - Y) % 4 + 4) % 4;
    cout << Y + add << "\n";
    return 0;
}
