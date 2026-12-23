#include <bits/stdc++.h>
using namespace std;
static int parseCents(const string &s) {
    size_t p = s.find('.');
    int whole = 0, frac = 0;
    if (p == string::npos) {
        whole = atoi(s.c_str());
        frac = 0;
    } else {
        whole = atoi(s.substr(0, p).c_str());
        string f = s.substr(p + 1);
        while (f.size() < 2) f.push_back('0');
        if (f.size() >= 2) frac = (f[0] - '0') * 10 + (f[1] - '0');
    }
    return whole * 100 + frac;
}
int main() {
    int X, M;
    string out;
    while (scanf("%d %d", &X, &M) == 2) {
        vector<int> w(M), p(M);
        for (int i = 0; i < M; ++i) {
            char buf[32];
            int wi;
            scanf("%d %s", &wi, buf);
            w[i] = wi;
            p[i] = parseCents(string(buf));
        }
        const int LIMIT = 20000;
        vector<int> dp(LIMIT + 1, -1);
        dp[0] = 0;
        for (int cost = 0; cost <= LIMIT; ++cost) {
            if (dp[cost] < 0) continue;
            for (int i = 0; i < M; ++i) {
                int nc = cost + p[i];
                if (nc > LIMIT) continue;
                long long nw = (long long)dp[cost] + w[i];
                if (nw > X) nw = X;
                if ((int)nw > dp[nc]) dp[nc] = (int)nw;
            }
        }
        int best = -1;
        for (int c = 0; c <= LIMIT; ++c) {
            if (dp[c] >= X) { best = c; break; }
        }
        if (best < 0) best = LIMIT; // guaranteed answer <= 200.00
        char buf[32];
        snprintf(buf, sizeof(buf), "%d.%02d\n", best / 100, best % 100);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
