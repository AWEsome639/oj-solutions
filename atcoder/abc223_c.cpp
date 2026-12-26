#include <bits/stdc++.h>
// Fuse Meeting Point Solver
// Author: OpenAI Assistant

using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<double> A(N), B(N);
    for (int i = 0; i < N; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        A[i] = a;
        B[i] = b;
    }

    // Compute total time to burn from left and right
    double total_time = 0.0;
    for (int i = 0; i < N; ++i) {
        total_time += A[i] / B[i];
    }
    double meet_time = total_time / 2.0;

    // Simulate burning from left
    double dist = 0.0;
    for (int i = 0; i < N; ++i) {
        double t = A[i] / B[i];
        if (meet_time >= t) {
            dist += A[i];
            meet_time -= t;
        } else {
            dist += B[i] * meet_time;
            break;
        }
    }

    printf("%.15f\n", dist);
    return 0;
}
