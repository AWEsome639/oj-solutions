#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<char> present(N + 1, 0);
    for (int i = 0; i < M; ++i) { int x; cin >> x; present[x] = 1; }
    vector<int> miss;
    for (int i = 1; i <= N; ++i) if (!present[i]) miss.push_back(i);
    cout << miss.size() << "\n";
    for (size_t i = 0; i < miss.size(); ++i) {
        if (i) cout << ' ';
        cout << miss[i];
    }
    cout << "\n";
    return 0;
}
