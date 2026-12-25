#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> V(N), C(N);
    for (int i = 0; i < N; ++i) cin >> V[i];
    for (int i = 0; i < N; ++i) cin >> C[i];

    int ans = 0;
    // Enumerate all subsets
    for (int mask = 0; mask < (1 << N); ++mask) {
        int sumV = 0, sumC = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                sumV += V[i];
                sumC += C[i];
            }
        }
        ans = max(ans, sumV - sumC);
    }
    cout << ans << endl;
    return 0;
}
