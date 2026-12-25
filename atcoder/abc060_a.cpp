#include <bits/stdc++.h>
using namespace std;

// Check if three words form a word chain
int main() {
    string A, B, C;
    cin >> A >> B >> C;
    // Check last of A == first of B, and last of B == first of C
    if (A.back() == B.front() && B.back() == C.front()) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
