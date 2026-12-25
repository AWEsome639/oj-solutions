#include <bits/stdc++.h>
using namespace std;

// Count numbers in [a, b] divisible by x
int main() {
    // Read input
    long long a, b, x;
    cin >> a >> b >> x;

    // Count of numbers <= b divisible by x: b // x + 1 if 0 is included
    // Count of numbers < a divisible by x: (a-1) // x + 1 if 0 is included
    // So, answer = (b // x) - ((a-1) // x)
    long long ans = b / x - (a == 0 ? -1 : (a - 1) / x);
    cout << ans << endl;
    return 0;
}
