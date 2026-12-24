#include <bits/stdc++.h>
using namespace std;

// Check if there exists an integer x in [A, B] such that x is a multiple of K
int main() {
    int K, A, B;
    cin >> K >> A >> B;

    // Find the smallest multiple of K greater than or equal to A
    int first = ((A + K - 1) / K) * K;

    // If this multiple is within [A, B], print OK; else, print NG
    if (first <= B) {
        cout << "OK" << endl;
    } else {
        cout << "NG" << endl;
    }

    return 0;
}
