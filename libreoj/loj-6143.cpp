#include <bits/stdc++.h>
using namespace std;

// LOJ 6143: circular string S of length n, cut into exactly m contiguous
// segments covering the whole circle. Minimize the lexicographically largest
// segment and output that segment.
//
// Monotone threshold check: for a candidate string T, a segment starting at p
// is legal iff it is <= T. If a segment of length L is <= T, every shorter
// prefix is also <= T, so the legal lengths from p form an interval [1, k(p)].
// On the resulting interval-jump DAG we compute:
//   f[p] = minimum number of segments to reach p from the rotation start,
//   g[p] = maximum number of segments to reach p.
// A cut into exactly m segments exists iff f[end] <= m <= g[end] for some start.
// The answer is the smallest feasible candidate substring; candidates are all
// substrings of S+S with length in [1, n].

int n, m;
string S, SS;
int N2;
vector<vector<int>> lcp;

bool feasible(int t, int tlen) {
    vector<int> k(N2, 0);
    for (int p = 0; p < N2; ++p) {
        int lim = min(tlen, N2 - p);
        int l = min(lcp[p][t], lim);
        if (l >= tlen) {
            // T is a prefix of the suffix: lengths <= tlen are legal.
            k[p] = min(tlen, N2 - p);
        } else if (l >= N2 - p) {
            // suffix ended first: it is a prefix of T, hence legal.
            k[p] = N2 - p;
        } else if (SS[p + l] < SS[t + l]) {
            // first differing char is smaller: any length up to the circle is legal.
            k[p] = n;
        } else {
            // first differing char is larger: only prefixes of length <= l are legal.
            k[p] = l;
        }
    }

    for (int r = 0; r < n; ++r) {
        int end = r + n;
        vector<int> f(end + 1, INT_MAX), g(end + 1, INT_MIN);
        f[r] = 0;
        g[r] = 0;
        // min-heap over (f[q], expiration = q + k[q]); max-heap over g[q].
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> hf;
        priority_queue<pair<int, int>> hg;
        hf.push({0, r + k[r]});
        hg.push({0, r + k[r]});
        for (int p = r + 1; p <= end; ++p) {
            while (!hf.empty() && hf.top().second < p) hf.pop();
            while (!hg.empty() && hg.top().second < p) hg.pop();
            if (hf.empty()) continue;
            f[p] = hf.top().first + 1;
            g[p] = hg.top().first + 1;
            int ex = p + min(k[p], end - p);
            hf.push({f[p], ex});
            hg.push({g[p], ex});
        }
        if (f[end] <= m && m <= g[end]) return true;
    }
    return false;
}

struct Cand { int s, len; };

bool candLess(const Cand& a, const Cand& b) {
    int l = min(lcp[a.s][b.s], min(a.len, b.len));
    if (l == a.len || l == b.len) return a.len < b.len;
    return SS[a.s + l] < SS[b.s + l];
}

bool candEq(const Cand& a, const Cand& b) {
    if (a.len != b.len) return false;
    return lcp[a.s][b.s] >= a.len;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> S;
    SS = S + S;
    N2 = 2 * n;

    if (m == 1) { cout << S << '\n'; return 0; }
    if (m == n) {
        char c = *max_element(S.begin(), S.end());
        cout << c << '\n';
        return 0;
    }

    // lcp[i][j] = longest common prefix of SS[i..] and SS[j..].
    lcp.assign(N2 + 1, vector<int>(N2 + 1, 0));
    for (int i = N2 - 1; i >= 0; --i)
        for (int j = N2 - 1; j >= 0; --j)
            if (SS[i] == SS[j]) lcp[i][j] = 1 + lcp[i + 1][j + 1];

    vector<Cand> cands;
    for (int s = 0; s < n; ++s)
        for (int len = 1; len <= n; ++len)
            cands.push_back({s, len});

    sort(cands.begin(), cands.end(), candLess);
    cands.erase(unique(cands.begin(), cands.end(), candEq), cands.end());

    int lo = 0, hi = (int)cands.size() - 1, ans = hi;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (feasible(cands[mid].s, cands[mid].len)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }

    cout << SS.substr(cands[ans].s, cands[ans].len) << '\n';
    return 0;
}
