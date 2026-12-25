#include <bits/stdc++.h>
using namespace std;

// Find the unique integer among three, where two are equal and one is different
int main() {
    int A, B, C;
    cin >> A >> B >> C;
    // Compare pairs to find the unique one
    if (A == B) {
        cout << C << endl;
    } else if (A == C) {
        cout << B << endl;
    } else {
        cout << A << endl;
    }
    return 0;
}
