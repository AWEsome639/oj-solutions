#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int X, Y;
    cin >> X >> Y;
    // If X >= Y, no need to add stamps
    if (X >= Y) {
        cout << 0 << endl;
    } else {
        // Calculate the minimal number of 10-yen stamps needed
        int need = Y - X;
        // Ceiling division: (need + 9) / 10
        int ans = (need + 9) / 10;
        cout << ans << endl;
    }
    return 0;
}
