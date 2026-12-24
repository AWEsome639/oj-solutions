#include <bits/stdc++.h>
using namespace std;
struct State {
    uint64_t lo, hi;
    unsigned char f;
    bool operator==(const State &o) const { return lo == o.lo && hi == o.hi && f == o.f; }
};
struct Hasher {
    size_t operator()(const State &s) const {
        uint64_t h = s.lo * 0x9e3779b97f4a7c15ULL;
        h ^= s.hi * 0xbf58476d1ce4e5b9ULL;
        h ^= (uint64_t)s.f * 0x94d049bb133111ebULL;
        h ^= h >> 32;
        return (size_t)h;
    }
};
static inline bool getBit(const State &s, int p) {
    if (p < 64) return (s.lo >> p) & 1ULL;
    return (s.hi >> (p - 64)) & 1ULL;
}
static inline void setBit(State &s, int p, bool v) {
    if (p < 64) {
        if (v) s.lo |= (1ULL << p); else s.lo &= ~(1ULL << p);
    } else {
        int q = p - 64;
        if (v) s.hi |= (1ULL << q); else s.hi &= ~(1ULL << q);
    }
}
static bool goal(const State &s, int L) {
    int phase = 0; // 0 before B block, 1 inside, 2 after
    for (int i = 0; i < L; ++i) {
        if (i == (int)s.f) continue;
        bool b = getBit(s, i);
        if (b) {
            if (phase == 2) return false;
            phase = 1;
        } else {
            if (phase == 1) phase = 2;
        }
    }
    return true;
}
static int solve(const string &str) {
    int L = (int)str.size();
    State start{0, 0, 0};
    for (int i = 0; i < L; ++i) {
        if (str[i] == 'F') start.f = (unsigned char)i;
        else if (str[i] == 'B') setBit(start, i, true);
    }
    if (goal(start, L)) return 0;
    unordered_set<State, Hasher> vis;
    vis.reserve(1 << 16);
    vis.insert(start);
    vector<State> cur, nxt;
    cur.push_back(start);
    for (int depth = 1; depth <= 9; ++depth) {
        nxt.clear();
        for (const State &s : cur) {
            int f = s.f;
            // walk +1/-1, hop +2/-2
            for (int t = 0; t < 4; ++t) {
                int nf;
                bool isHop = (t >= 2);
                if (t == 0) nf = f + 1;
                else if (t == 1) nf = f - 1;
                else if (t == 2) nf = f + 2;
                else nf = f - 2;
                if (nf < 0 || nf >= L) continue;
                State ns = s;
                bool b = getBit(s, nf);
                setBit(ns, nf, false);
                if (isHop) setBit(ns, f, !b);
                else setBit(ns, f, b);
                ns.f = (unsigned char)nf;
                if (vis.insert(ns).second) {
                    if (goal(ns, L)) return depth;
                    nxt.push_back(ns);
                }
            }
        }
        if (nxt.empty()) break;
        cur.swap(nxt);
    }
    return -1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int caseNo = 1;
    string out;
    while (cin >> s) {
        if (s[0] == '-') break;
        int ans = solve(s);
        out += to_string(caseNo) + ". " + to_string(ans) + "\n";
        ++caseNo;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
