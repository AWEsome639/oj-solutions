#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int N, M, X, Y;
    cin >> N >> M >> X >> Y;

    vector<int> x(N), y(M);

    // Read x_i
    for (int i = 0; i < N; ++i) {
        cin >> x[i];
    }
    // Read y_i
    for (int i = 0; i < M; ++i) {
        cin >> y[i];
    }

    // Find the maximum of x_i
    int max_x = *max_element(x.begin(), x.end());
    // Find the minimum of y_i
    int min_y = *min_element(y.begin(), y.end());

    // The candidate Z must satisfy:
    // X < Z <= Y
    // max_x < Z <= min_y
    // So, Z in (max(X, max_x), min(Y, min_y)]
    int left = max(X, max_x);
    int right = min(Y, min_y);

    // Check if there exists an integer Z such that left < Z <= right
    if (left < right) {
        cout << "No War" << endl;
    } else {
        cout << "War" << endl;
    }

    return 0;
}
