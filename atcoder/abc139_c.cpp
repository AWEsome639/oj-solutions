#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> H(N);
    for (int i = 0; i < N; ++i) {
        cin >> H[i];
    }

    int max_moves = 0;
    int cur_moves = 0;
    for (int i = 1; i < N; ++i) {
        // If next square is not higher, we can move
        if (H[i] <= H[i - 1]) {
            ++cur_moves;
        } else {
            cur_moves = 0;
        }
        if (cur_moves > max_moves) {
            max_moves = cur_moves;
        }
    }

    cout << max_moves << endl;
    return 0;
}
