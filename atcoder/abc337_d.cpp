#include <bits/stdc++.h>
using namespace std;

// Function to process a sequence (row or column) and update the minimal operations needed
void process_sequence(const vector<char>& seq, int K, int& min_ops) {
    int N = seq.size();
    vector<int> dot_count(N + 1, 0); // prefix sum of '.'
    vector<int> x_count(N + 1, 0);   // prefix sum of 'x'
    for (int i = 0; i < N; ++i) {
        dot_count[i + 1] = dot_count[i] + (seq[i] == '.' ? 1 : 0);
        x_count[i + 1] = x_count[i] + (seq[i] == 'x' ? 1 : 0);
    }
    for (int l = 0; l + K <= N; ++l) {
        int r = l + K;
        int x_in_window = x_count[r] - x_count[l];
        if (x_in_window > 0) continue; // window contains 'x', skip
        int dots = dot_count[r] - dot_count[l];
        min_ops = min(min_ops, dots);
    }
}

int main() {
    int H, W, K;
    cin >> H >> W >> K;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];

    int min_ops = INT_MAX;

    // Check rows
    for (int i = 0; i < H; ++i) {
        vector<char> row(S[i].begin(), S[i].end());
        process_sequence(row, K, min_ops);
    }

    // Check columns
    for (int j = 0; j < W; ++j) {
        vector<char> col(H);
        for (int i = 0; i < H; ++i) col[i] = S[i][j];
        process_sequence(col, K, min_ops);
    }

    if (min_ops == INT_MAX) cout << -1 << endl;
    else cout << min_ops << endl;
    return 0;
}
