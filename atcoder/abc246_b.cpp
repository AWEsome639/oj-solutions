#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // read input
    int A, B;
    cin >> A >> B;

    // compute the length from (0,0) to (A,B)
    double len = sqrt(1.0 * A * A + 1.0 * B * B);

    // move distance 1 along the direction (A,B)
    double x = A / len;
    double y = B / len;

    // print with sufficient precision
    cout << fixed << setprecision(12) << x << " " << y << endl;

    return 0;
}
