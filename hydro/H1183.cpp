// bzoj-P1633 [Usaco2007 Feb] The Cow Lexicon (ID 1183)
// dp[i] = minimum letters deleted from prefix s[0..i-1] so it is a concatenation
// of dictionary words (each word matched as a subsequence of the message).
// At each position i: either delete s[i], or match a dictionary word w as a
// subsequence from i, covering up to its last matched index j.
#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int W, L;
    scanf("%d %d", &W, &L);
    char buf[305];
    scanf("%s", buf);
    string s(buf);
    vector<string> dict(W);
    for (int i = 0; i < W; i++) {
        char w[30];
        scanf("%s", w);
        dict[i] = w;
    }

    const int INF = 1e9;
    vector<int> dp(L + 1, INF);
    dp[0] = 0;

    for (int i = 0; i < L; i++) {
        if (dp[i] == INF) continue;
        // delete s[i]
        dp[i + 1] = min(dp[i + 1], dp[i] + 1);
        for (size_t t = 0; t < dict.size(); t++) {
            const string &w = dict[t];
            int p = i, k = 0;
            while (p < L && k < (int)w.size()) {
                if (s[p] == w[k]) k++;
                p++;
            }
            if (k == (int)w.size()) {
                int j = p - 1; // last matched index in s
                int del = (j + 1 - i) - (int)w.size();
                dp[j + 1] = min(dp[j + 1], dp[i] + del);
            }
        }
    }

    printf("%d\n", dp[L]);
    return 0;
}
