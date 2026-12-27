#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int t;
    cin >> t;
    while (t--) {
        int c, k, w;
        cin >> c >> k >> w;
        // Check if total weight c*w is within carrying capacity k
        if (c * w <= k) {
            cout << "yes" << endl;
        } else {
            cout << "no" << endl;
        }
    }
    return 0;
}
