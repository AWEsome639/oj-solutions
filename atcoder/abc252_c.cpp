#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }

    int ans = INT_MAX;
    // Try each digit '0' to '9' as the target symbol
    for (char c = '0'; c <= '9'; ++c) {
        // For each reel, record the time (t) when we can stop at symbol c
        // Since each reel's string is a permutation, for each reel, the position of c is unique
        // But if multiple reels have c at the same position, we must wait for the next cycle (i.e., +10 seconds)
        vector<int> pos_count(10, 0); // count how many reels want to stop at each position
        vector<int> first_pos(N); // for each reel, the position of c
        for (int i = 0; i < N; ++i) {
            int p = -1;
            for (int j = 0; j < 10; ++j) {
                if (S[i][j] == c) {
                    p = j;
                    break;
                }
            }
            first_pos[i] = p;
            pos_count[p]++;
        }
        // For each position, the k-th reel to stop at this position must wait k*10 seconds
        int max_time = 0;
        vector<int> used(10, 0);
        for (int i = 0; i < N; ++i) {
            int p = first_pos[i];
            int k = used[p];
            int t = p + k * 10;
            max_time = max(max_time, t);
            used[p]++;
        }
        ans = min(ans, max_time);
    }
    cout << ans << endl;
    return 0;
}
