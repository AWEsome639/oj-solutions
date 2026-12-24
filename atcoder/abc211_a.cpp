#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B;
    cin >> A >> B;
    // Compute mean arterial pressure
    double C = (A - B) / 3.0 + B;
    // Output with sufficient precision
    cout << fixed << setprecision(10) << C << endl;
    return 0;
}
