#include <bits/stdc++.h>
using namespace std;

// LOJ 2705 / BalticOI 2015 Day1 "Bowling"
// Count completions of a partially damaged bowling score record.
// We process frames backwards: after choosing all frames to the right, we
// know the basic pin counts of the next two actual throws, which is exactly
// what is needed to finish scoring a normal frame.
//
// Cumulative-score constraints: if c[i] is known, then for two consecutive
// known checkpoints L < R, the sum of frame scores in (L, R] equals
// c[R] - c[L].  So while scanning backwards we keep the accumulated score of
// the current checkpoint interval; frames to the right of the last known
// checkpoint are unrestricted and need no sum tracking.

struct NormalToken {
    string s;      // two-character notation
    int type;      // 0 = strike, 1 = spare, 2 = open
    int a, b;      // spare: first roll a; open: rolls a,b
};

struct FinalToken {
    string s;      // three-character notation
    int r1, r2;    // basic points of first two actual throws
    int score;     // final-frame score (sum of its actual throws)
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<NormalToken> normal;
    // Strike: "x-"
    normal.push_back({"x-", 0, 0, 0});
    // Spare: "A/" (A = 0..9)
    for (int a = 0; a <= 9; ++a) {
        string t;
        t.push_back(char('0' + a));
        t.push_back('/');
        normal.push_back({t, 1, a, 0});
    }
    // Open: "AB" with A+B < 10
    for (int a = 0; a <= 9; ++a)
        for (int b = 0; a + b < 10; ++b) {
            string t;
            t.push_back(char('0' + a));
            t.push_back(char('0' + b));
            normal.push_back({t, 2, a, b});
        }

    vector<FinalToken> finalTokens;
    // xxx
    finalTokens.push_back({"xxx", 10, 10, 30});
    // xxA
    for (int a = 0; a <= 9; ++a) {
        string t = "xx"; t.push_back(char('0' + a));
        finalTokens.push_back({t, 10, 10, 20 + a});
    }
    // xA/
    for (int a = 0; a <= 9; ++a) {
        string t = "x"; t.push_back(char('0' + a)); t.push_back('/');
        finalTokens.push_back({t, 10, a, 20});
    }
    // xAB, A+B<10
    for (int a = 0; a <= 9; ++a)
        for (int b = 0; a + b < 10; ++b) {
            string t = "x"; t.push_back(char('0' + a)); t.push_back(char('0' + b));
            finalTokens.push_back({t, 10, a, 10 + a + b});
        }
    // A/x
    for (int a = 0; a <= 9; ++a) {
        string t; t.push_back(char('0' + a)); t += "/x";
        finalTokens.push_back({t, a, 10 - a, 20});
    }
    // A/B
    for (int a = 0; a <= 9; ++a)
        for (int b = 0; b <= 9; ++b) {
            string t; t.push_back(char('0' + a)); t.push_back('/'); t.push_back(char('0' + b));
            finalTokens.push_back({t, a, 10 - a, 10 + b});
        }
    // AB-, A+B<10
    for (int a = 0; a <= 9; ++a)
        for (int b = 0; a + b < 10; ++b) {
            string t; t.push_back(char('0' + a)); t.push_back(char('0' + b)); t.push_back('-');
            finalTokens.push_back({t, a, b, a + b});
        }

    auto matches = [](const string &s, const string &pat, int off) {
        for (int k = 0; k < (int)s.size(); ++k) {
            char p = pat[off + k];
            if (p != '?' && p != s[k]) return false;
        }
        return true;
    };

    int q;
    if (!(cin >> q)) return 0;
    const int MAXS = 300;
    const int PAIRS = 121; // n1*11+n2, each 0..10
    vector<vector<long long> > dp(PAIRS, vector<long long>(MAXS + 1, 0));
    vector<vector<long long> > ndp(PAIRS, vector<long long>(MAXS + 1, 0));

    while (q--) {
        int n; string pat;
        cin >> n >> pat;
        vector<int> c(n + 1);
        for (int i = 1; i <= n; ++i) cin >> c[i];

        // Known cumulative-score checkpoints; checkpoint 0 has c[0] = 0.
        vector<int> known;
        for (int i = 1; i <= n; ++i) if (c[i] != -1) known.push_back(i);

        // For each frame i: if active[i], its score contributes to an interval
        // (L,R] of consecutive known checkpoints; target[i]=c[R]-c[L].
        // If i==L+1, after adding frame i the interval sum is complete.
        vector<char> active(n + 1, 0), checkEnd(n + 1, 0);
        vector<int> target(n + 1, 0);
        for (int t = 0; t < (int)known.size(); ++t) {
            int R = known[t];
            int L = (t == 0 ? 0 : known[t - 1]);
            int tg = c[R] - (L == 0 ? 0 : c[L]);
            for (int i = L + 1; i <= R; ++i) {
                active[i] = 1;
                target[i] = tg;
            }
            checkEnd[L + 1] = 1;
        }

        // Collect valid final-frame tokens matching the last 3 characters.
        int foff = 2 * (n - 1);
        vector<const FinalToken*> validFinal;
        for (const FinalToken &t : finalTokens)
            if (matches(t.s, pat, foff)) validFinal.push_back(&t);

        for (int p = 0; p < PAIRS; ++p)
            fill(dp[p].begin(), dp[p].end(), 0);

        // Initialize with the final frame.
        for (const FinalToken *tp : validFinal) {
            int s = 0;
            if (active[n]) {
                s = tp->score;
                if (checkEnd[n]) {
                    if (s != target[n]) continue;
                    s = 0;
                } else if (s > target[n]) continue;
            }
            dp[tp->r1 * 11 + tp->r2][s] += 1;
        }

        // Process normal frames n-1 ... 1 backwards.
        for (int i = n - 1; i >= 1; --i) {
            int off = 2 * (i - 1);
            vector<const NormalToken*> valid;
            for (const NormalToken &t : normal)
                if (matches(t.s, pat, off)) valid.push_back(&t);
            if (valid.empty()) {
                for (int p = 0; p < PAIRS; ++p) fill(dp[p].begin(), dp[p].end(), 0);
                break;
            }
            for (int p = 0; p < PAIRS; ++p)
                fill(ndp[p].begin(), ndp[p].end(), 0);

            for (int p = 0; p < PAIRS; ++p) {
                int n1 = p / 11, n2 = p % 11;
                for (int s = 0; s <= MAXS; ++s) {
                    long long ways = dp[p][s];
                    if (!ways) continue;
                    for (const NormalToken *tp : valid) {
                        const NormalToken &t = *tp;
                        int score, np;
                        if (t.type == 0) { // strike
                            score = 10 + n1 + n2;
                            np = 10 * 11 + n1;
                        } else if (t.type == 1) { // spare
                            score = 10 + n1;
                            np = t.a * 11 + (10 - t.a);
                        } else { // open
                            score = t.a + t.b;
                            np = t.a * 11 + t.b;
                        }
                        int ns;
                        if (active[i]) {
                            ns = s + score;
                            if (checkEnd[i]) {
                                if (ns != target[i]) continue;
                                ns = 0;
                            } else if (ns > target[i]) continue;
                        } else {
                            ns = 0;
                        }
                        ndp[np][ns] += ways;
                    }
                }
            }
            dp.swap(ndp);
        }

        long long answer = 0;
        for (int p = 0; p < PAIRS; ++p)
            for (int s = 0; s <= MAXS; ++s) answer += dp[p][s];
        cout << answer << '\n';
    }
    return 0;
}
