#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<tuple<int,int,int>> queries(K);
    vector<int> xs;
    xs.reserve(K);

    for (int i = 0; i < K; ++i) {
        int X, R, C;
        cin >> X >> R >> C;
        queries[i] = {X, R-1, C-1};
        xs.push_back(X);
    }

    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());

    unordered_map<int, pair<int,int>> pos;
    pos.reserve(xs.size()*2);
    for (int x : xs) {
        int idx = x - 1;
        pos[x] = {idx / N, idx % N};
    }

    for (auto &q : queries) {
        int X, rT, cT;
        tie(X, rT, cT) = q;

        int r, c;
        tie(r, c) = pos[X];

        int dcol = (cT - c + N) % N;
        long long ans = dcol;

        if (dcol != 0) {
            for (auto &p : pos) {
                if (p.second.first == r) {
                    p.second.second = (p.second.second + dcol) % N;
                }
            }
        }

        int r2, c2;
        tie(r2, c2) = pos[X];
        int drow = (rT - r2 + N) % N;
        ans += drow;

        if (drow != 0) {
            for (auto &p : pos) {
                if (p.second.second == cT) {
                    p.second.first = (p.second.first + drow) % N;
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
