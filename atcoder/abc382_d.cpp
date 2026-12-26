#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<int> cur;
vector<vector<int>> results;

void dfs(int pos, int last) {
    if (pos == N) {
        results.push_back(cur);
        return;
    }
    int start = last + 10;
    int remaining = N - 1 - pos;
    int maxVal = M - remaining * 10;
    for (int x = start; x <= maxVal; ++x) {
        cur.push_back(x);
        dfs(pos + 1, x);
        cur.pop_back();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    int maxFirst = M - (N - 1) * 10;
    for (int x = 1; x <= maxFirst; ++x) {
        cur.push_back(x);
        dfs(1, x);
        cur.pop_back();
    }
    cout << results.size() << "\n";
    for (auto &seq : results) {
        for (int i = 0; i < N; ++i) {
            if (i > 0) cout << " ";
            cout << seq[i];
        }
        cout << "\n";
    }
    return 0;
}
