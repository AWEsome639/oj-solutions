#include <bits/stdc++.h>
using namespace std;

// Function to calculate the radius of the small circle
double calculateSmallCircleRadius(double R1, double R2, double R3) {
    // Using Descartes' Circle Theorem
    double k1 = 1.0 / R1;
    double k2 = 1.0 / R2;
    double k3 = 1.0 / R3;
    double k4 = k1 + k2 + k3 + 2 * sqrt(k1 * k2 + k2 * k3 + k3 * k1);
    return 1.0 / k4;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        double R1, R2, R3;
        cin >> R1 >> R2 >> R3;
        double result = calculateSmallCircleRadius(R1, R2, R3);
        cout << fixed << setprecision(6) << result << endl;
    }
    return 0;
}
