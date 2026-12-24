#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    long long a, b, c, d;
    cin >> a >> b >> c >> d;

    // Compute all possible products at the four corners
    long long res = a * c;
    res = max(res, a * d);
    res = max(res, b * c);
    res = max(res, b * d);

    // Output the result
    cout << res << endl;
    return 0;
}
