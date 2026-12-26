#include <bits/stdc++.h>
using namespace std;

// ABC226 C: to learn Move N we must learn every move in its prerequisite
// closure. Since all prerequisites have smaller indices, the closure has a
// valid learning order and the minimum total time is the sum of T over the
// closure. Use an explicit stack: depth can be 2e5, so recursive DFS is unsafe.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<long long> T(N + 1);
    vector<vector<int>> prereq(N + 1);
    for (int i = 1; i <= N; ++i) {
        int K;
        cin >> T[i] >> K;
        prereq[i].resize(K);
        for (int j = 0; j < K; ++j) cin >> prereq[i][j];
    }
    vector<char> needed(N + 1, false);
    vector<int> st;
    st.push_back(N);
    needed[N] = true;
    long long ans = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        ans += T[u];
        for (int v : prereq[u]) {
            if (!needed[v]) {
                needed[v] = true;
                st.push_back(v);
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
