#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int D;
    cin >> D;
    // Calculate pressure as D / 100.0
    double pressure = D / 100.0;
    // Print with sufficient precision
    cout << fixed << setprecision(10) << pressure << endl;
    return 0;
}
