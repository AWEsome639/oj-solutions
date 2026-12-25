#include <bits/stdc++.h>
using namespace std;

// Try all possible arrangements of the three digits and the '+' operator
// The operator must not be at either end, so it must be at position 1 or 2
// For each arrangement, form X+Y and compute the value

int main() {
    int a[3];
    cin >> a[0] >> a[1] >> a[2];
    int ans = 0;
    sort(a, a + 3);
    do {
        // Place '+' between first and second digit: (a[0]) + (a[1]a[2])
        int x1 = a[0];
        int y1 = a[1] * 10 + a[2];
        ans = max(ans, x1 + y1);

        // Place '+' between second and third digit: (a[0]a[1]) + (a[2])
        int x2 = a[0] * 10 + a[1];
        int y2 = a[2];
        ans = max(ans, x2 + y2);
    } while (next_permutation(a, a + 3));
    cout << ans << endl;
    return 0;
}
