#include <bits/stdc++.h>
using namespace std;

// Check if there exists C in {1,2,3} such that A*B*C is odd
int main() {
    int A, B;
    cin >> A >> B;
    // A*B*C is odd iff A, B, C are all odd
    // A and B are odd iff both %2==1
    if (A % 2 == 1 && B % 2 == 1) {
        // There exists C=1 or 3 (odd) in [1,3]
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
