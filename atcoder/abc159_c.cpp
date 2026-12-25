#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input L
    double L;
    cin >> L;

    // To maximize the volume x*y*z with x+y+z=L and x,y,z>0,
    // by AM-GM, the maximum is when x=y=z=L/3
    double x = L / 3.0;
    double volume = x * x * x;

    // Output with 12 decimal places
    cout << fixed << setprecision(12) << volume << endl;
    return 0;
}
