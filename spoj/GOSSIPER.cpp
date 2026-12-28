#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    while (cin >> N >> M) {
        if (N == 0 && M == 0) break;
        unordered_map<string,int> id;
        id.reserve(N * 2);
        for (int i = 0; i < N; i++) {
            string name; cin >> name;
            id[name] = i;
        }
        int W = (N + 63) / 64;
        vector<vector<unsigned long long>> know(N, vector<unsigned long long>(W, 0));
        for (int i = 0; i < N; i++) know[i][i >> 6] |= 1ULL << (i & 63);
        for (int k = 0; k < M; k++) {
            string a, b; cin >> a >> b;
            int x = id[a], y = id[b];
            if (x == y) continue;
            for (int w = 0; w < W; w++) {
                unsigned long long v = know[x][w] | know[y][w];
                know[x][w] = know[y][w] = v;
            }
        }
        bool ok = true;
        unsigned long long full = (N % 64 == 0) ? ~0ULL : ((1ULL << (N % 64)) - 1);
        for (int i = 0; i < N && ok; i++) {
            for (int w = 0; w < W; w++) {
                unsigned long long need = (w == W - 1) ? full : ~0ULL;
                if (know[i][w] != need) { ok = false; break; }
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}
