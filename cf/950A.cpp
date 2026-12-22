#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, r, a;
    cin >> l >> r >> a;
    int diff = abs(l - r);
    int use = min(a, diff);
    if (l < r) l += use;
    else r += use;
    a -= use;
    int pairs = min(l, r) + a / 2;
    cout << pairs * 2 << endl;
    return 0;
}