#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long P, Q, R;
    cin >> N >> P >> Q >> R;
    vector<long long> A(N);
    for (int i = 0; i < N; i++) cin >> A[i];

    vector<long long> S(N + 1, 0);
    for (int i = 0; i < N; i++) S[i + 1] = S[i] + A[i];

    // For each x, find y such that S[y] - S[x] == P
    // then z such that S[z] - S[y] == Q
    // then w such that S[w] - S[z] == R
    // Use two pointers since all A[i] > 0, so S is strictly increasing.

    int y = 0, z = 0, w = 0;
    for (int x = 0; x < N; x++) {
        // advance y
        while (y <= N && S[y] - S[x] < P) y++;
        if (y > N || S[y] - S[x] != P) continue;
        // advance z
        if (z < y) z = y;
        while (z <= N && S[z] - S[y] < Q) z++;
        if (z > N || S[z] - S[y] != Q) continue;
        // advance w
        if (w < z) w = z;
        while (w <= N && S[w] - S[z] < R) w++;
        if (w > N || S[w] - S[z] != R) continue;
        cout << "Yes\n";
        return 0;
    }
    cout << "No\n";
    return 0;
}
