#include <bits/stdc++.h>
using namespace std;
struct Event {
    long long time;
    int type; // 0 = departure, 1 = arrival
    long long S, T;
    int id;
};
int main() {
    int TC;
    if (scanf("%d", &TC) != 1) return 0;
    string out;
    while (TC--) {
        int N;
        scanf("%d", &N);
        vector<long long> S(N), T(N);
        vector<Event> ev;
        ev.reserve(2 * N);
        for (int i = 0; i < N; ++i) {
            scanf("%lld %lld", &S[i], &T[i]);
            ev.push_back({T[i], 0, S[i], T[i], i});
            ev.push_back({S[i], 1, S[i], T[i], i});
        }
        sort(ev.begin(), ev.end(), [](const Event &a, const Event &b) {
            if (a.time != b.time) return a.time < b.time;
            if (a.type != b.type) return a.type < b.type; // departures before arrivals
            if (a.type == 0) {
                if (a.S != b.S) return a.S > b.S; // inner (later start) departs first
                return a.id > b.id;
            } else {
                if (a.T != b.T) return a.T > b.T; // longer interval arrives first (deeper)
                return a.id < b.id;
            }
        });
        int M = 2 * N;
        vector<int> partner(M, -1), posArr(N, -1), posDep(N, -1);
        for (int i = 0; i < M; ++i) {
            if (ev[i].type == 1) posArr[ev[i].id] = i;
            else posDep[ev[i].id] = i;
        }
        for (int i = 0; i < N; ++i) {
            partner[posArr[i]] = posDep[i];
            partner[posDep[i]] = posArr[i];
        }
        vector<vector<short>> dp(M, vector<short>(M, 0));
        for (int len = 1; len <= M; ++len) {
            for (int i = 0; i + len - 1 < M; ++i) {
                int j = i + len - 1;
                int best = (j > i) ? (int)dp[i][j - 1] : 0;
                int p = partner[j];
                if (p >= i && p < j) {
                    int inside = (p + 1 <= j - 1) ? (int)dp[p + 1][j - 1] : 0;
                    int left = (i <= p - 1) ? (int)dp[i][p - 1] : 0;
                    best = max(best, 1 + left + inside);
                }
                dp[i][j] = (short)best;
            }
        }
        out += to_string((int)dp[0][M - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
