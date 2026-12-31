#include <bits/stdc++.h>
using namespace std;

struct Clue { int r, c, d; };

static int solveOrient(const vector<string> &g, int h, int w, bool allowOnDigit, long long &scoreOut, bool scoreOnly) {
    vector<Clue> cl;
    vector<vector<int> > at(w);
    for (int r = 0; r < h; r++) for (int c = 0; c < w; c++) {
        char ch = g[r][c];
        if (ch >= '0' && ch <= '9') { at[c].push_back((int)cl.size()); Clue x; x.r=r; x.c=c; x.d=ch-'0'; cl.push_back(x); }
    }
    int n = (int)cl.size();
    if (n == 0) { scoreOut = 0; return 0; }
    vector<array<int,3> > rm(n);
    for (int k = 0; k < n; k++) {
        for (int off = -1; off <= 1; off++) {
            int cc = cl[k].c + off, m = 0;
            if (cc < 0 || cc >= w) { rm[k][off+1] = 0; continue; }
            for (int rr = cl[k].r-1; rr <= cl[k].r+1; rr++) {
                if (rr < 0 || rr >= h) continue;
                char ch = g[rr][cc];
                bool isVar = (ch == '*') || (allowOnDigit && ch >= '0' && ch <= '9');
                if (isVar) m |= 1 << rr;
            }
            rm[k][off+1] = m;
        }
    }
    vector<int> rel(w, 0);
    for (int c = 0; c < w; c++) {
        int m = 0;
        for (int r = 0; r < h; r++) {
            char ch = g[r][c];
            bool isVar = (ch=='*') || (allowOnDigit && ch>='0' && ch<='9');
            if (!isVar) continue;
            bool ok = false;
            for (int cc = max(0,c-1); cc <= min(w-1,c+1) && !ok; cc++)
                for (size_t t = 0; t < at[cc].size(); t++) if (abs(cl[at[cc][t]].r - r) <= 1) { ok = true; break; }
            if (ok) m |= 1 << r;
        }
        rel[c] = m;
    }
    // score = sum over columns of (1<<bits) capped
    long long score = 0;
    for (int c = 0; c < w; c++) { int b = __builtin_popcount((unsigned)rel[c]); if (b > 18) b = 18; score += (1LL << b); }
    scoreOut = score;
    if (scoreOnly) return 0;

    unordered_map<unsigned long long,int> dp, ndp;
    dp.reserve(4096); ndp.reserve(4096);
    dp[0ULL] = 0;
    for (int c = 0; c <= w; c++) {
        ndp.clear();
        int rmask = (c < w) ? rel[c] : 0;
        // recursive submask enumeration
        vector<int> masks;
        masks.reserve(1 << 16);
        for (int s = rmask; ; s = (s - 1) & rmask) {
            masks.push_back(s);
            if (s == 0) break;
        }
        for (unordered_map<unsigned long long,int>::iterator it = dp.begin(); it != dp.end(); ++it) {
            unsigned long long key = it->first;
            int val = it->second;
            for (size_t mi = 0; mi < masks.size(); mi++) {
                int mask = masks[mi];
                bool ok = true;
                unsigned long long nk = 0ULL;
                if (c >= 1) {
                    for (size_t t = 0; t < at[c-1].size() && ok; t++) {
                        int k = at[c-1][t];
                        int dig = (int)((key >> (4*k)) & 15ULL);
                        int tot = dig + __builtin_popcount((unsigned)(mask & rm[k][2]));
                        if (tot != cl[k].d) ok = false;
                    }
                }
                if (!ok) continue;
                if (c < w) {
                    for (size_t t = 0; t < at[c].size() && ok; t++) {
                        int k = at[c][t];
                        int dig = (int)((key >> (4*k)) & 15ULL);
                        int nd = dig + __builtin_popcount((unsigned)(mask & rm[k][1]));
                        if (nd > cl[k].d) { ok = false; break; }
                        nk |= ((unsigned long long)nd) << (4*k);
                    }
                }
                if (!ok) continue;
                if (c + 1 < w) {
                    for (size_t t = 0; t < at[c+1].size() && ok; t++) {
                        int k = at[c+1][t];
                        int nd = __builtin_popcount((unsigned)(mask & rm[k][0]));
                        if (nd > cl[k].d) { ok = false; break; }
                        nk |= ((unsigned long long)nd) << (4*k);
                    }
                }
                if (!ok) continue;
                int nv = val + __builtin_popcount((unsigned)mask);
                unordered_map<unsigned long long,int>::iterator jt = ndp.find(nk);
                if (jt == ndp.end()) ndp.insert(make_pair(nk, nv));
                else if (nv < jt->second) jt->second = nv;
            }
        }
        dp.swap(ndp);
        if (dp.empty()) return -1;
    }
    int best = INT_MAX;
    for (unordered_map<unsigned long long,int>::iterator it = dp.begin(); it != dp.end(); ++it) best = min(best, it->second);
    return best;
}

static int solveOne(const vector<string> &g0, int h, int w, bool allowOnDigit) {
    // try both orientations, pick lower score
    vector<string> g1 = g0;
    vector<string> g2(w, string(h, ' '));
    for (int r = 0; r < h; r++) for (int c = 0; c < w; c++) g2[c][r] = g0[r][c];
    long long s1 = 0, s2 = 0, dummy = 0;
    solveOrient(g1, h, w, allowOnDigit, s1, true);
    solveOrient(g2, w, h, allowOnDigit, s2, true);
    if (s1 <= s2) return solveOrient(g1, h, w, allowOnDigit, dummy, false);
    return solveOrient(g2, w, h, allowOnDigit, dummy, false);
}

int main() {
    bool allow = true;
    while (true) {
        int h, w;
        if (scanf("%d %d", &h, &w) != 2) break;
        if (h == 0 && w == 0) break;
        vector<string> g;
        for (int i = 0; i < h; i++) { char buf[64]; scanf("%63s", buf); g.push_back(string(buf)); }
        printf("%d\n", solveOne(g, h, w, allow));
        fflush(stdout);
    }
    return 0;
}
