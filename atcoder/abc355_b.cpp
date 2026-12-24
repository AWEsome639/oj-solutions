#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> fromA(201, 0);
    vector<int> C;
    C.reserve(N + M);
    for (int i = 0; i < N; ++i) { int x; cin >> x; fromA[x] = 1; C.push_back(x); }
    for (int i = 0; i < M; ++i) { int x; cin >> x; C.push_back(x); }
    sort(C.begin(), C.end());
    bool ok = false;
    for (int i = 0; i + 1 < (int)C.size(); ++i) {
        if (fromA[C[i]] && fromA[C[i + 1]]) { ok = true; break; }
    }
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
