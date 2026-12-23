#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long a, b;
        string c;
        cin >> a >> b >> c;
        // Roots x1,x2,x3: x1+x2+x3=-a, x1x2+x2x3+x3x1=b.
        // Answer = x1^2+x2^2+x3^2 = a^2 - 2b.  c can exceed 64-bit.
        cout << a * a - 2 * b << '\n';
    }
    return 0;
}
