#include <bits/stdc++.h>
// Problem: Given a sequence A of length 3N where each 1..N occurs exactly 3 times,
// for each i=1..N, let f(i) be the index of the middle occurrence of i in A.
// Output 1..N sorted by ascending f(i).

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<vector<int>> pos(N + 1); // pos[i]: positions of i (1-based)
    for (int j = 1; j <= 3 * N; ++j) {
        int x;
        cin >> x;
        pos[x].push_back(j);
    }
    vector<pair<int, int>> fidx; // (f(i), i)
    for (int i = 1; i <= N; ++i) {
        // pos[i] should have size 3
        // f(i) is the second occurrence (middle), i.e., pos[i][1]
        fidx.emplace_back(pos[i][1], i);
    }
    sort(fidx.begin(), fidx.end());
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << fidx[i].second;
    }
    cout << '\n';
    return 0;
}
