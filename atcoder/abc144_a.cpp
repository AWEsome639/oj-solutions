#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Takahashi can only multiply if both A and B are between 1 and 9 inclusive
    if (1 <= A && A <= 9 && 1 <= B && B <= 9) {
        cout << A * B << endl;
    } else {
        cout << -1 << endl;
    }
    return 0;
}
