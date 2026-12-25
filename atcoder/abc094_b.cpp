#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M, X;
    cin >> N >> M >> X;
    vector<int> A(M);
    for (int i = 0; i < M; ++i) {
        cin >> A[i];
    }

    // Count tolls between X and 0 (exclusive)
    int left_cost = 0;
    for (int i = 0; i < M; ++i) {
        if (A[i] < X) ++left_cost;
    }

    // Count tolls between X and N (exclusive)
    int right_cost = 0;
    for (int i = 0; i < M; ++i) {
        if (A[i] > X) ++right_cost;
    }

    // Output the minimum cost
    cout << min(left_cost, right_cost) << endl;
    return 0;
}
