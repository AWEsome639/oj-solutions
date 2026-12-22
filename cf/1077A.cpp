#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long a, b, k;
        cin >> a >> b >> k;
        long long pos = (k / 2) * (a - b);
        if (k % 2 == 1) pos += a;
        cout << pos << endl;
    }
    return 0;
}