#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T; // Read number of test cases
    while (T--) {
        int N;
        cin >> N; // Read the integer N
        if (N % 3 == 0) {
            // If N is divisible by 3
            cout << N << " is a multiple of 3" << endl;
        } else {
            // If N is not divisible by 3
            cout << N << " is not a multiple of 3" << endl;
        }
    }
    return 0;
}
