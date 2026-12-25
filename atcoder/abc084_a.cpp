#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int M;
    cin >> M;
    // There are 24 hours in a day, so from M o'clock on Dec 30 to 0 o'clock on Dec 31: (24 - M) hours
    // Then, from 0 o'clock on Dec 31 to 0 o'clock on Jan 1: 24 hours
    // Total = (24 - M) + 24 = 48 - M
    cout << 48 - M << endl;
    return 0;
}
