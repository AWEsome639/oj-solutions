#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // X: tolerance days, A: days before best-by when bought, B: days after bought when eaten
    long long X, A, B;
    cin >> X >> A >> B;
    // days after best-by when eaten
    long long days_after_best_by = B - A;
    if (days_after_best_by <= 0) {
        // eaten on or before best-by date
        cout << "delicious" << endl;
    } else if (days_after_best_by <= X) {
        // within tolerance
        cout << "safe" << endl;
    } else {
        // too late
        cout << "dangerous" << endl;
    }
    return 0;
}
