#include <bits/stdc++.h>
using namespace std;

struct State {
    int r, c, d, w;
    bool operator==(const State& o) const {
        return r == o.r && c == o.c && d == o.d && w == o.w;
    }
};

struct StateHash {
    size_t operator()(const State& s) const {
        return ((s.r * 200 + s.c) * 4 + s.d) * 7 + s.w;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    int M;
    cin >> M;

    vector<vector<string>> wizard(N, vector<string>(N, ""));
    for (int i = 0; i < M; ++i) {
        int R, C;
        string sched;
        cin >> R >> C >> sched;
        wizard[R-1][C-1] = sched;
    }

    // dirs: 0=up,1=right,2=down,3=left
    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};

    long long days = 0;
    int changes = 0;
    int r = 0, c = 0, d = 1; // facing right
    int w = 0; // Monday

    unordered_map<State, pair<long long, int>, StateHash> seen;
    seen.reserve(1200000);

    while (true) {
        // check if K reached after wizard turn
        if (!wizard[r][c].empty()) {
            char ch = wizard[r][c][w];
            if (ch == 'L') {
                d = (d + 3) % 4;
                changes++;
            } else if (ch == 'R') {
                d = (d + 1) % 4;
                changes++;
            }
            if (changes == K) {
                cout << days << "\n";
                return 0;
            }
        }

        // check boundary turn
        int nr = r + dr[d];
        int nc = c + dc[d];
        if (nr < 0 || nr >= N || nc < 0 || nc >= N) {
            d = (d + 2) % 4;
            changes++;
            if (changes == K) {
                cout << days << "\n";
                return 0;
            }
            nr = r + dr[d];
            nc = c + dc[d];
        }

        // move
        r = nr;
        c = nc;
        days++;
        w = (w + 1) % 7;

        // cycle detection
        State st{r, c, d, w};
        auto it = seen.find(st);
        if (it != seen.end()) {
            long long prevDays = it->second.first;
            int prevChanges = it->second.second;
            long long deltaDays = days - prevDays;
            int deltaChanges = changes - prevChanges;
            if (deltaChanges > 0) {
                long long q = (K - changes - 1) / deltaChanges;
                if (q > 0) {
                    days += q * deltaDays;
                    changes += q * deltaChanges;
                }
            }
        } else {
            seen[st] = {days, changes};
        }
    }

    return 0;
}
