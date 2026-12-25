#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    // For each problem, store if AC has been achieved
    vector<bool> ac(N + 1, false);
    // For each problem, count WA before first AC
    vector<int> wa(N + 1, 0);

    for (int i = 0; i < M; ++i) {
        int p;
        string s;
        cin >> p >> s;
        if (ac[p]) continue; // Already AC, ignore further submissions
        if (s == "AC") {
            ac[p] = true;
        } else if (s == "WA") {
            wa[p]++;
        }
    }

    int correct = 0, penalty = 0;
    for (int i = 1; i <= N; ++i) {
        if (ac[i]) {
            correct++;
            penalty += wa[i];
        }
    }

    cout << correct << " " << penalty << '\n';
    return 0;
}
