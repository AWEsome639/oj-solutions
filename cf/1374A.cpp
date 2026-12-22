#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x, y, n;
        cin >> x >> y >> n;
        long long k = n - (n - y) % x;
        if (k > n) k -= x;
        cout << k << '\n';
    }
    return 0;
}