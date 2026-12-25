#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int T, X;
    cin >> T >> X;
    // Calculate the hours passed in World A
    double ans = (double)T / X;
    // Output with 10 decimal places
    cout << fixed << setprecision(10) << ans << endl;
    return 0;
}
