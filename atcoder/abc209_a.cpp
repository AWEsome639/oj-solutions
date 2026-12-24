#include <bits/stdc++.h>
using namespace std;

// Count the number of integers in [A, B]
int main() {
    int A, B;
    cin >> A >> B;
    // If A > B, there are no integers in the range
    if (A > B) {
        cout << 0 << endl;
    } else {
        cout << (B - A + 1) << endl;
    }
    return 0;
}
