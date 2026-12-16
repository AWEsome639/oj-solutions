#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

struct Line {
    lll m; // slope
    lll c; // intercept
};

static inline lll eval(const Line &l, lll x) {
    return l.m * x + l.c;
}

// Slopes are strictly decreasing and queries strictly increasing.
// Returns true if l2 can never be the best line between l1 and l3.
static inline bool bad(const Line &l1, const Line &l2, const Line &l3) {
    // (c2 - c1) / (m1 - m2) >= (c3 - c2) / (m2 - m3), denominators positive
    return (l2.c - l1.c) * (l2.m - l3.m) >= (l3.c - l2.c) * (l1.m - l2.m);
}

int main() {
    int n;
    long long L;
    if (scanf("%d %lld", &n, &L) != 2) return 0;

    // s[i] = sum_{k=1..i} (C[k] + 1)
    vector<lll> s(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long c;
        scanf("%lld", &c);
        s[i] = s[i - 1] + c + 1;
    }

    lll Lp = (lll)L + 1;
    vector<lll> dp(n + 1, 0);
    deque<Line> dq;

    // Start with decision point k = 0 (empty prefix, cost 0).
    {
        lll b = s[0] + Lp;
        dq.push_back(Line{-2 * b, dp[0] + b * b});
    }

    for (int j = 1; j <= n; ++j) {
        lll x = s[j];
        // Pop lines that are not better than the next one at x.
        while (dq.size() >= 2 && eval(dq[0], x) >= eval(dq[1], x)) dq.pop_front();
        dp[j] = x * x + eval(dq[0], x);

        // Insert line for state k = j.
        lll b = s[j] + Lp;
        Line nl{-2 * b, dp[j] + b * b};
        while (dq.size() >= 2 && bad(dq[dq.size() - 2], dq[dq.size() - 1], nl)) dq.pop_back();
        dq.push_back(nl);
    }

    // Print dp[n], which may not fit in long long in theory; use __int128 output.
    lll ans = dp[n];
    if (ans == 0) {
        printf("0\n");
        return 0;
    }
    string out;
    while (ans > 0) {
        out.push_back(char('0' + (int)(ans % 10)));
        ans /= 10;
    }
    reverse(out.begin(), out.end());
    printf("%s\n", out.c_str());
    return 0;
}
