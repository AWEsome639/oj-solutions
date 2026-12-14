#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, c;
    cin >> a >> b >> c;
    long long need = 3 * a + b - c;
    long long x = 0;
    if (need > 0) x = (need + 2) / 3;
    cout << x << "\n";
    return 0;
}
// Time: O(1), Memory: O(1)
