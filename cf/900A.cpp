#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    int pos = 0, neg = 0;
    for (int i = 0; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        if (x > 0) ++pos;
        else ++neg;
    }
    if (pos == 1 || neg == 1 || pos == 0 || neg == 0)
        cout << "YES" << endl;
    else
        cout << "NO" << endl;
    return 0;
}