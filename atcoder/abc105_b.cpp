#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    // Try all possible numbers of cakes (from 0 up to N/4)
    for (int cakes = 0; cakes <= N / 4; ++cakes) {
        int rem = N - 4 * cakes;
        // If the remainder is negative, break (no need to check further)
        if (rem < 0) break;
        // If the remainder can be made up by doughnuts (7 dollars each)
        if (rem % 7 == 0) {
            cout << "Yes" << endl;
            return 0;
        }
    }
    // If no combination found
    cout << "No" << endl;
    return 0;
}
