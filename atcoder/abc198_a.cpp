#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    // Each boy must get at least 1 sweet
    // Number of ways: number of integer solutions to a + b = N, a >= 1, b >= 1
    // That is, (N-1) ways: a = 1..N-1, b = N-a
    if (N < 2) {
        cout << 0 << endl;
    } else {
        cout << N - 1 << endl;
    }
    return 0;
}
