#include <bits/stdc++.h>
using namespace std;

// This function constructs the sequence of spells to reach N balls
int main() {
    // Read input
    long long N;
    cin >> N;

    // We will build the sequence in reverse
    string res;

    // Start from N, work backwards to 0
    while (N > 0) {
        if (N % 2 == 1) {
            // If N is odd, the last operation must have been 'A' (add 1)
            res += 'A';
            N -= 1;
        } else {
            // If N is even, the last operation must have been 'B' (double)
            res += 'B';
            N /= 2;
        }
    }

    // The sequence is built backwards, so reverse it
    reverse(res.begin(), res.end());

    // Output the result
    cout << res << endl;

    return 0;
}
