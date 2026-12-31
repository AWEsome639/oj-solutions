#include <bits/stdc++.h>
using namespace std;
static const int MOD = 1000000007;
static const int NEG = -1000000;

int main(){
    string s;
    {
        char buf[1 << 16];
        size_t k;
        while ((k = fread(buf, 1, sizeof buf, stdin)) > 0) s.append(buf, k);
    }
    size_t i = 0;
    string out;
    while (true) {
        while (i < s.size() && isspace((unsigned char)s[i])) i++;
        if (i >= s.size()) break;
        if (!isdigit((unsigned char)s[i])) { i++; continue; }
        long long v = 0;
        while (i < s.size() && isdigit((unsigned char)s[i])) { v = v * 10 + (s[i] - '0'); i++; }
        int n = (int)v;
        while (i < s.size() && isspace((unsigned char)s[i])) i++;
        v = 0;
        while (i < s.size() && isdigit((unsigned char)s[i])) { v = v * 10 + (s[i] - '0'); i++; }
        int m = (int)v;
        if (n <= 0 || m <= 0) continue;

        vector<int> fmask(n, 0), fval(n, 0);
        for (int r = 0; r < n; r++) {
            int cnt = 0;
            while (cnt < m) {
                if (i >= s.size()) break;
                char ch = s[i++];
                if (ch == '\n' || ch == '\r' || ch == ' ' || ch == '\t') continue;
                if (ch == '1') { fmask[r] |= (1 << cnt); fval[r] |= (1 << cnt); }
                else if (ch == '0') { fmask[r] |= (1 << cnt); }
                else if (ch == '?') { }
                else continue;   /* skip stray chars without consuming a cell */
                cnt++;
            }
        }

        int M = 1 << m;
        int tw = m - 2; if (tw < 0) tw = 0;
        int T = 1 << tw;

        vector<int> St(M, 0), Sb(M, 0);
        for (int a = 0; a < M; a++) {
            int t = 0, b2 = 0;
            for (int j = 0; j + 2 < m; j++) {
                int x = (a >> j) & 1, y = (a >> (j + 1)) & 1, z = (a >> (j + 2)) & 1;
                if (x == 1 && y == 0 && z == 1) t |= (1 << j);
                if (x == 0 && y == 1 && z == 0) b2 |= (1 << j);
            }
            St[a] = t; Sb[a] = b2;
        }
        vector<unsigned char> pc((size_t)T * T);
        for (int t = 0; t < T; t++)
            for (int u = 0; u < T; u++)
                pc[(size_t)t * T + u] = (unsigned char)__builtin_popcount(t & u);

        vector<int> aval(M), acnt(M);
        for (int a = 0; a < M; a++) {
            if ((a & fmask[0]) == fval[0]) { aval[a] = 0; acnt[a] = 1; }
            else { aval[a] = NEG; acnt[a] = 0; }
        }

        vector<int> bval(T, NEG), bcnt(T, 0), gval(T, NEG), gcnt(T, 0);
        vector<char> need(T, 0);
        vector<int> needList;
        for (int r = 1; r < n; r++) {
            for (int t = 0; t < T; t++) { bval[t] = NEG; bcnt[t] = 0; }
            for (int a = 0; a < M; a++) {
                if (aval[a] == NEG) continue;
                int t = St[a];
                if (aval[a] > bval[t]) { bval[t] = aval[a]; bcnt[t] = acnt[a]; }
                else if (aval[a] == bval[t]) { int x = bcnt[t] + acnt[a]; if (x >= MOD) x -= MOD; bcnt[t] = x; }
            }
            needList.clear();
            for (int b = 0; b < M; b++) {
                if ((b & fmask[r]) != fval[r]) continue;
                int u = Sb[b];
                if (!need[u]) { need[u] = 1; needList.push_back(u); }
            }
            for (int u : needList) {
                int bv = NEG, bc = 0;
                for (int t = 0; t < T; t++) {
                    if (bval[t] == NEG) continue;
                    int cand = bval[t] + (int)pc[(size_t)t * T + u];
                    if (cand > bv) { bv = cand; bc = bcnt[t]; }
                    else if (cand == bv) { int x = bc + bcnt[t]; if (x >= MOD) x -= MOD; bc = x; }
                }
                gval[u] = bv; gcnt[u] = bc;
                need[u] = 0;
            }
            for (int b = 0; b < M; b++) {
                if ((b & fmask[r]) != fval[r]) { aval[b] = NEG; acnt[b] = 0; continue; }
                int u = Sb[b];
                aval[b] = gval[u]; acnt[b] = gcnt[u];
            }
        }

        int bestv = NEG; long long bestc = 0;
        for (int b = 0; b < M; b++) {
            if (aval[b] == NEG) continue;
            if (aval[b] > bestv) { bestv = aval[b]; bestc = acnt[b]; }
            else if (aval[b] == bestv) { bestc += acnt[b]; if (bestc >= MOD) bestc -= MOD; }
        }
        if (bestv == NEG) { bestv = 0; bestc = 0; }
        char tmp[64];
        snprintf(tmp, sizeof tmp, "%d %lld\n", bestv, bestc % MOD);
        out += tmp;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
