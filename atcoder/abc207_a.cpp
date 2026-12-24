#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C;
    // Read three integers from input
    cin >> A >> B >> C;
    // Compute the sum of the two largest numbers
    int ans = A + B + C - min({A, B, C});
    // Output the result
    cout << ans << endl;
    return 0;
}
