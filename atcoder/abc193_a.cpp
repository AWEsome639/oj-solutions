#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // declare variables for regular price (A) and sale price (B)
    int A, B;
    // read input
    cin >> A >> B;
    // calculate discount percentage
    double discount = (double)(A - B) / A * 100.0;
    // output with sufficient precision
    cout << fixed << setprecision(20) << discount << endl;
    return 0;
}
