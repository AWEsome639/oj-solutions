#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input values
    int A, B, C, X;
    cin >> A >> B >> C >> X;

    int ans = 0;
    // Try all possible numbers of 500-yen coins
    for (int a = 0; a <= A; ++a) {
        // Try all possible numbers of 100-yen coins
        for (int b = 0; b <= B; ++b) {
            // Calculate the remaining amount after using a 500-yen and b 100-yen coins
            int rest = X - (a * 500 + b * 100);
            // The rest must be non-negative and divisible by 50
            if (rest < 0) continue;
            if (rest % 50 != 0) continue;
            int c = rest / 50;
            // Check if c is within the available number of 50-yen coins
            if (0 <= c && c <= C) {
                ++ans;
            }
        }
    }
    // Output the answer
    cout << ans << endl;
    return 0;
}
