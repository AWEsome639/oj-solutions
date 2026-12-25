#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C;
    // Read input values
    cin >> A >> B >> C;
    // Check if C is not less than A and not greater than B
    if (C >= A && C <= B) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
