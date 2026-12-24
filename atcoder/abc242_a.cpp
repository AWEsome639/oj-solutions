#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // input variables
    int A, B, C, X;
    cin >> A >> B >> C >> X;

    double ans = 0.0;

    // If X <= A, always gets a T-shirt
    if (X <= A) {
        ans = 1.0;
    }
    // If X in (A, B], gets with probability C/(B-A)
    else if (X <= B) {
        ans = (double)C / (B - A);
    }
    // Otherwise, never gets a T-shirt
    else {
        ans = 0.0;
    }

    // print answer with sufficient precision
    cout << fixed << setprecision(12) << ans << endl;
    return 0;
}
