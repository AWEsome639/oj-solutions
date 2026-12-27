#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T;
    for (int k = 1; k <= T; ++k) {
        int x, y, z;
        cin >> x >> y >> z;
        int s = x + y + z;
        // Output in required format
        cout << "Case " << k << ": Sum of " << x << ", " << y << " and " << z << " is " << s << endl;
    }
    return 0;
}
