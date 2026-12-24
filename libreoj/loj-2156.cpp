#include <bits/stdc++.h>
using namespace std;
static const int BS = 1 << 20;
static char ibuf[BS];
static int ipos = 0, ilen = 0;
inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BS, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c == -1) return -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
inline void readStr(string &s) {
    int c = gc();
    while (c == '\n' || c == '\r' || c == ' ' || c == '\t') c = gc();
    s.clear();
    while (c > 0 && c != '\n' && c != '\r' && c != ' ' && c != '\t') { s.push_back((char)c); c = gc(); }
}
int main() {
    int n = readInt(), m = readInt();
    string s;
    readStr(s);
    int S = 0, f = -1, g = -1;
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'T') S += 2;
        else { S += 1; if (f < 0) f = i; g = i; }
    }
    int oddPre = (f >= 0) ? (2 * f + 1) : 0;
    int oddSuf = (g >= 0) ? (1 + 2 * (n - 1 - g)) : 0;
    int Mo = 0, Me = 0, Lo = 0, Ro = -1, Le = 0, Re = -1;
    if (S & 1) { Mo = S; Lo = 0; Ro = n - 1; }
    else { Me = S; Le = 0; Re = n - 1; }
    if (f >= 0) {
        bool takePre = (oddPre <= oddSuf);
        int M2 = S - (takePre ? oddPre : oddSuf);
        int L2 = takePre ? f + 1 : 0;
        int R2 = takePre ? n - 1 : g - 1;
        if (S & 1) { Me = M2; Le = L2; Re = R2; }
        else { Mo = M2; Lo = L2; Ro = R2; }
    }
    vector<int> wl(S + 1, 0), wr(S + 1, 0);
    auto build = [&](int M, int L, int R) {
        int k = M;
        while (k >= 1) {
            wl[k] = L + 1; wr[k] = R + 1;
            if (k <= 2) break;
            if (s[L] == 'T') ++L;
            else if (s[R] == 'T') --R;
            else { ++L; --R; }
            k -= 2;
        }
    };
    if (Me > 0) build(Me, Le, Re);
    if (Mo > 0) build(Mo, Lo, Ro);
    string out;
    out.reserve((size_t)m * 12);
    for (int i = 0; i < m; ++i) {
        int k = readInt();
        if (k >= 1 && k <= S && ((k & 1) ? Mo : Me) >= k) {
            out += to_string(wl[k]); out.push_back(' '); out += to_string(wr[k]); out.push_back('\n');
        } else out += "NIE\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
