#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C;
    // Read input values
    cin >> A >> B >> C;
    // Check if the sum of A and B is at least C
    if (A + B >= C) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
