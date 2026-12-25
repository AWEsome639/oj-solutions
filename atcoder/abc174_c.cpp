#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int K;
    cin >> K;

    // rem stores the current remainder of the sequence number modulo K
    int rem = 0;
    // To avoid infinite loops, we can have at most K different remainders
    for (int i = 1; i <= K; ++i) {
        // Each next number is previous * 10 + 7
        rem = (rem * 10 + 7) % K;
        if (rem == 0) {
            cout << i << endl;
            return 0;
        }
    }
    // If no such number found in K steps, it will never be found
    cout << -1 << endl;
    return 0;
}
