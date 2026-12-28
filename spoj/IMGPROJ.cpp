#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long N;
        int M;
        cin >> N >> M;

        vector<pair<long long, long long>> events;
        for (int y = 1; y <= M; ++y) {
            long long x = 1;
            while (x <= N) {
                long long len, val;
                cin >> len >> val;
                long long l = x + y - 1;
                long long r = x + len - 1 + y - 1;
                events.emplace_back(l, val);
                events.emplace_back(r + 1, -val);
                x += len;
            }
        }

        sort(events.begin(), events.end());

        long long D = N + M - 1;
        long long pos = 1;
        long long cur = 0;
        vector<pair<long long, long long>> out;

        auto addRun = [&](long long len, long long val) {
            if (len <= 0) return;
            if (!out.empty() && out.back().second == val) {
                out.back().first += len;
            } else {
                out.emplace_back(len, val);
            }
        };

        size_t i = 0;
        while (i < events.size()) {
            long long c = events[i].first;
            if (c > D) break;
            if (c > pos) {
                addRun(c - pos, cur);
                pos = c;
            }
            long long delta = 0;
            while (i < events.size() && events[i].first == c) {
                delta += events[i].second;
                ++i;
            }
            cur += delta;
        }

        if (pos <= D) {
            addRun(D - pos + 1, cur);
        }

        for (size_t j = 0; j < out.size(); ++j) {
            if (j) cout << ' ';
            cout << out[j].first << ' ' << out[j].second;
        }
        cout << '\n';
    }

    return 0;
}
