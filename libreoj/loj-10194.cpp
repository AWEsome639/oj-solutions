#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, m;
    if (!(cin >> a >> b >> m)) return 0;
    long long r = 1 % m;
    a %= m;
    while (b > 0) {
        if (b & 1LL) r = r * a % m;
        a = a * a % m;
        b >>= 1;
    }
    cout << r % m << "\n";
    return 0;
}
