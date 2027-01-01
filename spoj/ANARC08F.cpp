#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, C, R, tc = 0;
    while (cin >> N >> C >> R) {
        if (N == 0 && C == 0 && R == 0) break;

        map<string, int> id;
        auto gid = [&](const string &s) {
            if (!id.count(s)) { int k = (int)id.size(); id[s] = k; }
            return id[s];
        };

        string garage;
        cin >> garage;
        int g = gid(garage);

        vector<int> car;
        for (int i = 0; i < C; i++) {
            string s;
            cin >> s;
            car.push_back(gid(s));
        }

        vector<tuple<int, int, long long>> edges;
        for (int i = 0; i < R; i++) {
            string A, ar, B;
            cin >> A >> ar >> B;
            int a = gid(A), b = gid(B);
            long long v = 0;
            for (char c : ar) if (isdigit((unsigned char)c)) v = v * 10 + (c - '0');
            bool toAB = (ar.back() == '>');
            bool toBA = (ar.front() == '<');
            if (toAB) edges.emplace_back(a, b, v);
            if (toBA) edges.emplace_back(b, a, v);
        }

        int n = (int)id.size();
        const long long INF = 1000000000LL;
        vector<vector<long long>> d(n, vector<long long>(n, INF));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (auto &e : edges) {
            int a = get<0>(e), b = get<1>(e); long long w = get<2>(e);
            if (w < d[a][b]) d[a][b] = w;
        }

        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++) {
                if (d[i][k] >= INF) continue;
                for (int j = 0; j < n; j++) {
                    if (d[k][j] >= INF) continue;
                    if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
                }
            }

        long long ans = 0;
        for (int c : car) ans += d[g][c] + d[c][g];

        cout << (++tc) << ". " << ans << "\n";
    }
    return 0;
}
