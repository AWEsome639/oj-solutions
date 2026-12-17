#include <bits/stdc++.h>
using namespace std;

// DP with monotone decision points (binary stack / deque).
// Exact values are kept in __int128 up to EXACT_LIM; only values above
// EXACT_LIM (far beyond the 1e18 answer threshold) are compared with a
// cheap long-double estimate.  No powl() in the hot loop.
static const long long CAP = 1000000000000000000LL;
static const __int128 EXACT_LIM =
    (__int128)1000000000000000000LL * (__int128)1000000000000LL; // 1e30

struct Node {
    int id;
    int left;
};

int n, p;
long long L;
vector<string> word;
vector<long long> pref;
vector<long long> dp;      // valid while dp <= CAP
vector<int> pre;

static char inbuf[1 << 20];
static size_t inpos = 0, inlen = 0;

static inline int gc() {
    if (inpos == inlen) {
        inlen = fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen == 0) return EOF;
    }
    return (unsigned char)inbuf[inpos++];
}

static bool readInt(long long &x) {
    int c = gc();
    while (c != EOF && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    if (neg) x = -x;
    return true;
}

static void readWord(string &s) {
    s.clear();
    int c = gc();
    while (c != EOF && c <= ' ') c = gc();
    while (c != EOF && c > ' ') {
        s.push_back((char)c);
        c = gc();
    }
}

static inline __int128 costExact(int j, int i) {
    long long d = pref[i] - pref[j] - 1 - L;
    if (d < 0) d = -d;
    if (d == 0) return 0;
    __int128 r = 1;
    for (int k = 0; k < p; ++k) {
        r *= (__int128)d;
        if (r > EXACT_LIM) return EXACT_LIM;
    }
    return r;
}

static inline __int128 valueExact(int a, int i) {
    __int128 c = costExact(a, i);
    __int128 v = (__int128)dp[a] + c;
    if (v > EXACT_LIM) v = EXACT_LIM;
    return v;
}

static inline long double valueApprox(int a, int i) {
    long long d = pref[i] - pref[a] - 1 - L;
    if (d < 0) d = -d;
    long double r = 1.0L;
    long double dd = (long double)d;
    for (int k = 0; k < p; ++k) r *= dd;
    return (long double)dp[a] + r;
}

// True if candidate a is not worse than candidate b at position i.
static inline bool notWorse(int a, int b, int i) {
    __int128 ea = valueExact(a, i);
    __int128 eb = valueExact(b, i);
    if (ea < EXACT_LIM || eb < EXACT_LIM) {
        if (ea != eb) return ea < eb;
        if (ea < EXACT_LIM) return true;
    }
    return valueApprox(a, i) <= valueApprox(b, i);
}

int main() {
    long long tRead;
    if (!readInt(tRead)) return 0;
    int T = (int)tRead;
    string out;
    out.reserve(1 << 20);
    while (T--) {
        long long nRead, lRead, pRead;
        readInt(nRead); readInt(lRead); readInt(pRead);
        n = (int)nRead;
        L = lRead;
        p = (int)pRead;

        word.assign(n + 1, string());
        pref.assign(n + 1, 0);
        dp.assign(n + 1, 0);
        pre.assign(n + 1, 0);

        for (int i = 1; i <= n; ++i) {
            readWord(word[i]);
            pref[i] = pref[i - 1] + (long long)word[i].size() + 1;
        }

        deque<Node> q;
        q.push_back(Node{0, 1});

        for (int i = 1; i <= n; ++i) {
            while (q.size() > 1 && q[1].left <= i) q.pop_front();
            int best = q.front().id;
            __int128 vi = valueExact(best, i);
            if (vi > (__int128)CAP) {
                // This state can never be part of a solution with cost <= 1e18
                // (all later edge costs are nonnegative).  Do not insert it as
                // a candidate, but later positions may still become <= 1e18
                // through an earlier state.
                dp[i] = CAP + 1;
                pre[i] = best;
                continue;
            }
            dp[i] = (long long)vi;
            pre[i] = best;

            int newLeft = n + 1;
            while (!q.empty()) {
                int id = q.back().id;
                int left = q.back().left;
                int start = left > i + 1 ? left : i + 1;
                if (start > n) break;

                if (notWorse(i, id, start)) {
                    newLeft = start;
                    q.pop_back();
                } else {
                    int lo = start, hi = n;
                    while (lo < hi) {
                        int mid = lo + (hi - lo + 1) / 2;
                        if (notWorse(id, i, mid)) lo = mid;
                        else hi = mid - 1;
                    }
                    newLeft = lo + 1;
                    break;
                }
            }
            if (newLeft <= n) q.push_back(Node{i, newLeft});
        }

        if (dp[n] > CAP) {
            out += "Too hard to arrange\n";
        } else {
            out += to_string(dp[n]);
            out.push_back('\n');
            vector<pair<int, int> > lines;
            int cur = n;
            while (cur > 0) {
                lines.push_back(make_pair(pre[cur] + 1, cur));
                cur = pre[cur];
            }
            for (int k = (int)lines.size() - 1; k >= 0; --k) {
                int l = lines[k].first;
                int r = lines[k].second;
                for (int t = l; t <= r; ++t) {
                    if (t > l) out.push_back(' ');
                    out += word[t];
                }
                out.push_back('\n');
            }
        }
        out += "--------------------\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
