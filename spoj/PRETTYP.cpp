#include <bits/stdc++.h>
using namespace std;

const long long INF = 4e18;

long long cost(int i, int j, const vector<long long>& P, int W) {
    // words i+1..j (1-indexed) on one line
    long long len = P[j] - P[i] - 1;
    if (len > W) return INF;
    long long spaces = W - len;
    return spaces * spaces * spaces;
}

void compute_layer(const vector<long long>& dp_prev, vector<long long>& dp_cur, int n, int W, const vector<long long>& P) {
    // dp_cur[j] = min over i<j of dp_prev[i] + cost(i,j)
    // D&C optimization
    function<void(int,int,int,int)> solve = [&](int l, int r, int optL, int optR) {
        if (l > r) return;
        int mid = (l + r) / 2;
        long long best = INF;
        int best_i = -1;
        int start = max(optL, 0);
        int end = min(optR, mid - 1);
        for (int i = start; i <= end; ++i) {
            if (dp_prev[i] >= INF) continue;
            long long c = cost(i, mid, P, W);
            if (c >= INF) continue;
            long long val = dp_prev[i] + c;
            if (val < best) {
                best = val;
                best_i = i;
            }
        }
        if (best_i == -1) {
            dp_cur[mid] = INF;
            solve(l, mid - 1, optL, optR);
            solve(mid + 1, r, optL, optR);
            return;
        }
        dp_cur[mid] = best;
        solve(l, mid - 1, optL, best_i);
        solve(mid + 1, r, best_i, optR);
    };
    solve(1, n, 0, n - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (T--) {
        string line;
        // read L
        getline(cin, line);
        while (line.empty() || all_of(line.begin(), line.end(), [](char c){ return c == ' '; })) {
            getline(cin, line);
        }
        int L = stoi(line);

        // read W
        getline(cin, line);
        while (line.empty() || all_of(line.begin(), line.end(), [](char c){ return c == ' '; })) {
            getline(cin, line);
        }
        int W = stoi(line);

        // read words until blank line
        vector<string> words;
        while (getline(cin, line)) {
            // check if blank line (only spaces)
            bool blank = true;
            for (char c : line) {
                if (c != ' ') { blank = false; break; }
            }
            if (blank) break;
            istringstream iss(line);
            string w;
            while (iss >> w) {
                words.push_back(w);
            }
        }

        int n = (int)words.size();
        if (n == 0) {
            // no words, all lines blank
            long long ans = (long long)L * W * W * W;
            cout << ans << "\n";
            continue;
        }

        // check any word > W
        bool impossible = false;
        for (const string& w : words) {
            if ((int)w.size() > W) { impossible = true; break; }
        }
        if (impossible) {
            cout << -1 << "\n";
            continue;
        }

        // prefix P[i] = sum_{t=1..i} (len(word_t)+1)
        vector<long long> P(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            P[i] = P[i-1] + (long long)words[i-1].size() + 1;
        }

        // dp[j] after 0 lines
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        for (int line = 1; line <= L; ++line) {
            vector<long long> ndp(n + 1, INF);
            // blank line transition
            for (int j = 0; j <= n; ++j) {
                if (dp[j] < INF) {
                    ndp[j] = min(ndp[j], dp[j] + (long long)W * W * W);
                }
            }
            // non-blank transitions via D&C
            vector<long long> nonblank(n + 1, INF);
            compute_layer(dp, nonblank, n, W, P);
            for (int j = 1; j <= n; ++j) {
                ndp[j] = min(ndp[j], nonblank[j]);
            }
            dp.swap(ndp);
        }

        if (dp[n] >= INF) {
            cout << -1 << "\n";
        } else {
            cout << dp[n] << "\n";
        }
    }

    return 0;
}
