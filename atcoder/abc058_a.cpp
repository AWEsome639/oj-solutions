#include <bits/stdc++.h>
using namespace std;

// Check if the arrangement of poles is beautiful
int main() {
    int a, b, c;
    cin >> a >> b >> c;
    // The arrangement is beautiful if b - a == c - b
    if (b - a == c - b) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
