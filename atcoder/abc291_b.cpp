#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> X(5 * N);
    for (int i = 0; i < 5 * N; ++i) {
        cin >> X[i];
    }
    // Sort the grades
    sort(X.begin(), X.end());
    // Remove N smallest and N largest
    double sum = 0.0;
    for (int i = N; i < 4 * N; ++i) {
        sum += X[i];
    }
    // Output average with sufficient precision
    cout << fixed << setprecision(15) << sum / (3 * N) << endl;
    return 0;
}
