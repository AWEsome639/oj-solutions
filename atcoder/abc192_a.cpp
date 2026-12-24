#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int X;
    cin >> X;
    // Calculate remainder when X is divided by 100
    int rem = X % 100;
    // If rem is 0, need 100 more coins; else, need (100 - rem) coins
    int ans = (rem == 0) ? 100 : (100 - rem);
    cout << ans << endl;
    return 0;
}
