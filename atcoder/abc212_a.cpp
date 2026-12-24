#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Check for pure gold
    if (A > 0 && B == 0) {
        cout << "Gold" << endl;
    }
    // Check for pure silver
    else if (A == 0 && B > 0) {
        cout << "Silver" << endl;
    }
    // Otherwise, it's an alloy
    else {
        cout << "Alloy" << endl;
    }
    return 0;
}
