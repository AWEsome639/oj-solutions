#include <bits/stdc++.h>
using namespace std;

// Check if the grid remains the same after 180-degree rotation
int main() {
    // Read the two rows
    string a, b;
    cin >> a >> b;

    // The grid is:
    // a[0] a[1] a[2]
    // b[0] b[1] b[2]
    //
    // After 180-degree rotation, positions map as:
    // (0,0) <-> (1,2)
    // (0,1) <-> (1,1)
    // (0,2) <-> (1,0)

    bool ok = true;
    if (a[0] != b[2]) ok = false;
    if (a[1] != b[1]) ok = false;
    if (a[2] != b[0]) ok = false;

    cout << (ok ? "YES" : "NO") << endl;
    return 0;
}
