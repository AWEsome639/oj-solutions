#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<char>> met(N + 1, vector<char>(N + 1, 0));
    for (int i = 0; i < M; ++i) {
        int k;
        cin >> k;
        vector<int> people(k);
        for (int j = 0; j < k; ++j) cin >> people[j];
        for (int a = 0; a < k; ++a)
            for (int b = a + 1; b < k; ++b)
                met[people[a]][people[b]] = met[people[b]][people[a]] = 1;
    }
    for (int i = 1; i <= N; ++i)
        for (int j = i + 1; j <= N; ++j)
            if (!met[i][j]) { cout << "No\n"; return 0; }
    cout << "Yes\n";
    return 0;
}
