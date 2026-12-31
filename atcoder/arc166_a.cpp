#include <bits/stdc++.h>
using namespace std;
// ARC166 A: decide reachability with ops C->A, C->B, AB->BA
static bool solveOne(int n, const string &X, const string &Y) {
    for (int i = 0; i < n; i++) if (Y[i] == 'C' && X[i] != 'C') return false;
    int i = 0;
    while (i < n) {
        if (Y[i] == 'C') { i++; continue; }
        int j = i;
        while (j < n && Y[j] != 'C') j++;
        int needA = 0, haveA = 0, haveC = 0;
        for (int k = i; k < j; k++) {
            if (Y[k] == 'A') needA++;
            if (X[k] == 'A') haveA++;
            else if (X[k] == 'C') haveC++;
        }
        int extra = needA - haveA;
        if (extra < 0 || extra > haveC) return false;
        // greedy: leftmost extra count of C become A, rest become B
        int ax = 0, ay = 0, used = 0;
        for (int k = i; k < j; k++) {
            char c;
            if (X[k] == 'C') { c = (used < extra) ? 'A' : 'B'; used++; }
            else c = X[k];
            if (c == 'A') ax++;
            if (Y[k] == 'A') ay++;
            if (ax < ay) return false;
        }
        if (ax != ay) return false;
        i = j;
    }
    return true;
}
int main() {
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n; char xbuf[200005], ybuf[200005];
        scanf("%d %s %s", &n, xbuf, ybuf);
        string X(xbuf), Y(ybuf);
        puts(solveOne(n, X, Y) ? "Yes" : "No");
    }
    return 0;
}
