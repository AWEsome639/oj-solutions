#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int D, T, S;
    cin >> D >> T >> S;
    // If Takahashi can reach in T minutes or less, print Yes
    if (D <= T * S) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
