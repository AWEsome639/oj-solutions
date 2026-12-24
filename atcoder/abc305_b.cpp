#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    char p, q;
    if (!(cin >> p >> q)) return 0;
    int pos[7] = {0, 3, 4, 8, 9, 14, 23};
    cout << abs(pos[p - 'A'] - pos[q - 'A']) << "\n";
    return 0;
}
