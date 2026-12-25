#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    int a, b, c, d, e, k;
    cin >> a >> b >> c >> d >> e >> k;

    // Store antenna positions in an array
    int pos[5] = {a, b, c, d, e};

    // Check all pairs
    for (int i = 0; i < 5; ++i) {
        for (int j = i + 1; j < 5; ++j) {
            // If distance is greater than k, output :( and exit
            if (pos[j] - pos[i] > k) {
                cout << ":(" << endl;
                return 0;
            }
        }
    }

    // If all pairs are within distance k, output Yay!
    cout << "Yay!" << endl;
    return 0;
}
