#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // N: number of codes, M: number of characteristics, C: constant
    int N, M, C;
    cin >> N >> M >> C;

    // Read B_1 ... B_M
    vector<int> B(M);
    for (int i = 0; i < M; ++i) {
        cin >> B[i];
    }

    int ans = 0;
    // For each code
    for (int i = 0; i < N; ++i) {
        int sum = 0;
        // Read A_{i1} ... A_{iM}
        for (int j = 0; j < M; ++j) {
            int a;
            cin >> a;
            sum += a * B[j];
        }
        sum += C;
        if (sum > 0) {
            ++ans;
        }
    }

    cout << ans << endl;
    return 0;
}
