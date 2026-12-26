#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N + 1), indeg(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        cin >> A[i];
        indeg[A[i]]++;
    }

    queue<int> q;
    for (int i = 1; i <= N; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    int removed = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        removed++;
        int v = A[u];
        if (--indeg[v] == 0) q.push(v);
    }

    cout << (N - removed) << "\n";
    return 0;
}
