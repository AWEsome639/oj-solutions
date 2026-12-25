#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read N, M, T
    int N, M;
    long long T;
    cin >> N >> M >> T;

    // Read A_1 ... A_{N-1}
    vector<int> A(N-1);
    for (int i = 0; i < N-1; ++i) {
        cin >> A[i];
    }

    // Prepare bonus: bonus[i] = Y if room i+1 has bonus Y, else 0
    vector<long long> bonus(N, 0); // bonus[room number - 1]
    for (int i = 0; i < M; ++i) {
        int X;
        long long Y;
        cin >> X >> Y;
        bonus[X-1] = Y;
    }

    long long time_left = T;
    for (int i = 0; i < N-1; ++i) {
        // Move from room i+1 to i+2
        time_left -= A[i];
        if (time_left <= 0) {
            cout << "No\n";
            return 0;
        }
        // Add bonus if any at room i+2
        time_left += bonus[i+1];
    }
    cout << "Yes\n";
    return 0;
}
