#include <bits/stdc++.h>
using namespace std;

// Solve Snapper Chain problem
int main() {
    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int N;
        long long K;
        cin >> N >> K;
        long long mod = 1LL << N; // 2^N
        // Light is ON iff (K+1) % mod == 0
        bool on = ((K + 1) % mod == 0);
        cout << "Case #" << case_num << ": " << (on ? "ON" : "OFF") << endl;
    }
    return 0;
}
