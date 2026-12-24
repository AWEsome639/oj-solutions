#include <bits/stdc++.h>
using namespace std;

// Check if three numbers can form an arithmetic sequence
int main() {
    int a[3];
    // Read input
    cin >> a[0] >> a[1] >> a[2];
    // Sort the array to check if it forms an arithmetic sequence
    sort(a, a + 3);
    // If the difference between consecutive elements is equal, it's arithmetic
    if (a[2] - a[1] == a[1] - a[0]) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}
