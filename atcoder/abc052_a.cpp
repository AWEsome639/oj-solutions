#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int A, B, C, D;
    // Read input values
    cin >> A >> B >> C >> D;
    // Calculate areas
    int area1 = A * B;
    int area2 = C * D;
    // Output the larger area
    cout << max(area1, area2) << endl;
    return 0;
}
