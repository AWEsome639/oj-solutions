#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int B, G;
    if (!(cin >> B >> G)) return 0;
    cout << (B > G ? "Bat" : "Glove") << "\n";
    return 0;
}
