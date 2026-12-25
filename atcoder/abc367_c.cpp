#include <bits/stdc++.h>
// Brute-force all sequences, check sum % K == 0

using namespace std;

int N, K;
vector<int> R;
vector<int> seq;
vector<vector<int>> ans;

// dfs(pos, sum): build sequence at position pos, current sum is sum
void dfs(int pos, int sum) {
    if (pos == N) {
        if (sum % K == 0) {
            ans.push_back(seq);
        }
        return;
    }
    for (int x = 1; x <= R[pos]; ++x) {
        seq[pos] = x;
        dfs(pos + 1, sum + x);
    }
}

int main() {
    // Input
    cin >> N >> K;
    R.resize(N);
    for (int i = 0; i < N; ++i) cin >> R[i];
    seq.resize(N);

    dfs(0, 0);

    for (const auto& v : ans) {
        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << v[i];
        }
        cout << '\n';
    }
    return 0;
}
