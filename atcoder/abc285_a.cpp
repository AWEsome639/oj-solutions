#include <bits/stdc++.h>
using namespace std;
int main() {
    int a, b;
    if (!(cin >> a >> b)) return 0;
    // Perfect binary tree on 1..15: i is connected to 2*i and 2*i+1.
    bool ok = (b == 2 * a || b == 2 * a + 1);
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
