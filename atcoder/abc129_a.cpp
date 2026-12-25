#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int P, Q, R;
    cin >> P >> Q >> R;

    // There are 6 possible routes:
    // A->B->C: P + Q
    // A->C->B: R + Q
    // B->A->C: P + R
    // B->C->A: Q + R
    // C->A->B: R + P
    // C->B->A: Q + P
    // But actually, only three unique sums: P+Q, Q+R, R+P

    int ans = min({P + Q, Q + R, R + P});
    cout << ans << endl;

    return 0;
}
