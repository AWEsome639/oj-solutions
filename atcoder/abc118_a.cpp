#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Check if A is a divisor of B
    if (B % A == 0) {
        cout << (A + B) << endl;
    } else {
        cout << (B - A) << endl;
    }
    return 0;
}
