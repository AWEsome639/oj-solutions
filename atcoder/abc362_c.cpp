#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int64_t> L(N), R(N), X(N);

    int64_t sumL = 0, sumR = 0;
    for (int i = 0; i < N; ++i) {
        cin >> L[i] >> R[i];
        sumL += L[i];
        sumR += R[i];
    }

    // If 0 is not in [sumL, sumR], impossible
    if (0 < sumL || 0 > sumR) {
        cout << "No\n";
        return 0;
    }

    // Greedy: start with L[i], increase as needed
    int64_t sum = sumL;
    for (int i = 0; i < N; ++i) {
        X[i] = L[i];
    }

    for (int i = 0; i < N && sum < 0; ++i) {
        int64_t can_add = R[i] - L[i];
        int64_t need = min(can_add, -sum);
        X[i] += need;
        sum += need;
    }

    // Now sum should be 0
    cout << "Yes\n";
    for (int i = 0; i < N; ++i) {
        cout << X[i] << (i + 1 == N ? '\n' : ' ');
    }
    return 0;
}
