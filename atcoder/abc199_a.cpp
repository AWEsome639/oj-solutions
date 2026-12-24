#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C;
    cin >> A >> B >> C;
    // Compute squares
    int sum = A * A + B * B;
    int c2 = C * C;
    // Compare and output result
    if (sum < c2) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
