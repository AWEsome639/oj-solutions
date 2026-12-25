#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, T;
    cin >> A >> B >> T;

    // Calculate the number of times biscuits are produced within T + 0.5 seconds
    int times = (T * 2 + 1) / (2 * A);

    // Total biscuits produced
    int total = times * B;

    cout << total << endl;
    return 0;
}
