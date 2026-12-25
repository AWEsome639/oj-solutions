#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;

    // balls[i]: the number written on the i-th position (0-indexed)
    vector<int> balls(N);
    // pos[x]: the position (0-indexed) of the ball with number x+1
    vector<int> pos(N);

    // Initialize
    for (int i = 0; i < N; ++i) {
        balls[i] = i + 1;
        pos[i] = i;
    }

    for (int i = 0; i < Q; ++i) {
        int x;
        cin >> x;
        --x; // 0-indexed

        int p = pos[x];
        int q;
        if (p == N - 1) {
            // Rightmost, swap with left
            q = p - 1;
        } else {
            // Swap with right
            q = p + 1;
        }

        // Swap balls at p and q
        int y = balls[q] - 1; // number at q, 0-indexed

        swap(balls[p], balls[q]);
        swap(pos[x], pos[y]);
    }

    // Output
    for (int i = 0; i < N; ++i) {
        cout << balls[i];
        if (i != N - 1) cout << ' ';
    }
    cout << '\n';

    return 0;
}
