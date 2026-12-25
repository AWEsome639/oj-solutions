#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, X;
    cin >> A >> B >> X;
    // The minimum possible number of cats is A (all unknowns are dogs)
    // The maximum possible number of cats is A+B (all unknowns are cats)
    // So X must satisfy: A <= X <= A+B
    if (X >= A && X <= A + B) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
