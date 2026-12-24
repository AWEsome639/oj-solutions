#include <bits/stdc++.h>
using namespace std;

// Find and print a number between A and B (inclusive) that is a multiple of C.
// If none exists, print -1.

int main() {
    int A, B, C;
    cin >> A >> B >> C;
    // Find the smallest multiple of C >= A
    int rem = A % C;
    int first;
    if (rem == 0) {
        first = A;
    } else {
        first = A + (C - rem);
    }
    if (first <= B) {
        cout << first << endl;
    } else {
        cout << -1 << endl;
    }
    return 0;
}
