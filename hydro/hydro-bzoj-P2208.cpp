#include <bits/stdc++.h>
// Count total number of reachable pairs in a directed graph (including self)
// Input: N, then N lines of N chars ('0'/'1'), adjacency matrix
// Output: sum over all i,j of whether j is reachable from i

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<bitset<2000>> reach(N);
    // Read adjacency matrix
    for (int i = 0; i < N; ++i) {
        reach[i][i] = 1; // Each node can reach itself
        for (int j = 0; j < N; ++j) {
            char ch;
            cin >> ch;
            if (ch == '1') reach[i][j] = 1;
        }
    }
    // Floyd-Warshall with bitset optimization
    for (int k = 0; k < N; ++k) {
        for (int i = 0; i < N; ++i) {
            if (reach[i][k]) {
                reach[i] |= reach[k];
            }
        }
    }
    // Count total reachable pairs
    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        ans += reach[i].count();
    }
    cout << ans << endl;
    return 0;
}
