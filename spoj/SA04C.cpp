#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int C, R;
    long long N;
    int S;
    while (cin >> C >> R >> N >> S) {
        if (C == 0 && R == 0 && N == 0 && S == 0) break;
        vector<vector<pair<int,int>>> adj(C + 1);
        for (int i = 0; i < R; i++) {
            int x, y, d;
            cin >> x >> y >> d;
            adj[x].push_back({y, d});
            adj[y].push_back({x, d});
        }
        vector<long long> last(C + 1, 0);
        long long sumLast = 0;
        long long EI = 0;
        long long t = 0;
        int cur = S;
        while (t < N) {
            int bestY = -1, bestD = 0;
            long long bestLast = LLONG_MAX;
            for (auto &pr : adj[cur]) {
                int y = pr.first, d = pr.second;
                if (last[y] < bestLast || (last[y] == bestLast && y < bestY)) {
                    bestLast = last[y];
                    bestY = y;
                    bestD = d;
                }
            }
            if (bestY == -1) break;
            long long t2 = t + bestD;
            long long endNo = min<long long>(t2 - 1, N);
            if (endNo > t) {
                long long cnt = endNo - t;
                long long sumu = (t + 1 + endNo) * cnt / 2;
                EI += (long long)C * sumu - sumLast * cnt;
            }
            if (t2 <= N) {
                long long inc = t2 - last[bestY];
                last[bestY] = t2;
                sumLast += inc;
                EI += (long long)C * t2 - sumLast;
                cur = bestY;
                t = t2;
            } else {
                break;
            }
        }
        cout << EI << '\n';
    }
    return 0;
}
