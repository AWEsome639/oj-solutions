#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int X, Y, Z;
    cin >> X >> Y >> Z;

    // The first person must have at least Z gap from the left,
    // and the last person must have at least Z gap from the right.
    // Each person occupies Y, and between people there must be at least Z gap.

    // Place the first person at position Z (from the left end)
    // The next person can be placed after Y + Z from the previous person's start

    // The total available length for placing people is X - Z (since rightmost person must have Z gap at the end)
    // The first person's left edge is at Z, so the last possible left edge is at X - Z - Y

    // Number of people = floor((X - Z - Y) / (Y + Z)) + 1

    int max_people = (X - Z) / (Y + Z);
    cout << max_people << endl;

    return 0;
}
