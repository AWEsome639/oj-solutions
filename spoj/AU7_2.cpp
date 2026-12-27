#include <bits/stdc++.h>
using namespace std;

// For each test case, given N servers with processing times Ti,
// and M tasks, assign tasks to servers to minimize the makespan.
// The makespan is the minimal X such that sum_i floor(X/Ti) >= M.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        long long M;
        cin >> N >> M;
        vector<long long> Ti(N);
        long long minT = LLONG_MAX;
        for (int i = 0; i < N; ++i) {
            cin >> Ti[i];
            if (Ti[i] < minT) minT = Ti[i];
        }

        // Binary search for minimal X such that sum_i floor(X/Ti) >= M
        long long left = 0, right = minT * M; // upper bound: all tasks on fastest server
        while (left < right) {
            long long mid = left + (right - left) / 2;
            // Calculate total tasks that can be processed in 'mid' time
            long long total = 0;
            for (int i = 0; i < N; ++i) {
                total += mid / Ti[i];
                if (total >= M) break; // early stop if enough
            }
            if (total >= M) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        cout << left << '\n';
    }
    return 0;
}
