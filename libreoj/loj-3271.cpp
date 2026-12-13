#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
struct Intv {
    int l, r;
    Intv() { l = r = -1; }
    Intv(int L, int R) : l(L), r(R) {}
    Intv operator+(const Intv& o) const {
        if (l == -1) return o;
        if (o.l == -1) return *this;
        return Intv(min(l, o.l), max(r, o.r));
    }
    bool inside(int x) const { return l != -1 && l <= x && x <= r; }
} f[N][2];

int n, A[N], B[N];
char S[N];

void build(int i, int j) {
    int cc = n;
    while (i > 1) {
        if (j == 0) {
            S[i] = 'A';
            cc--;
            if (A[i - 1] <= A[i] && f[i - 1][0].inside(cc)) j = 0;
            else j = 1;
        } else {
            S[i] = 'B';
            if (A[i - 1] <= B[i] && f[i - 1][0].inside(cc)) j = 0;
            else j = 1;
        }
        i--;
    }
    S[1] = j == 0 ? 'A' : 'B';
}

int main() {
    scanf("%d", &n);
    int m = 2 * n;
    for (int i = 1; i <= m; i++) scanf("%d", &A[i]);
    for (int i = 1; i <= m; i++) scanf("%d", &B[i]);
    f[1][0] = Intv(1, 1);
    f[1][1] = Intv(0, 0);
    for (int i = 2; i <= m; i++) {
        if (A[i - 1] <= A[i]) f[i][0] = f[i][0] + f[i - 1][0];
        if (B[i - 1] <= A[i]) f[i][0] = f[i][0] + f[i - 1][1];
        if (f[i][0].l != -1) { f[i][0].l++; f[i][0].r++; }
        if (A[i - 1] <= B[i]) f[i][1] = f[i][1] + f[i - 1][0];
        if (B[i - 1] <= B[i]) f[i][1] = f[i][1] + f[i - 1][1];
    }
    if (f[m][0].inside(n)) build(m, 0);
    else if (f[m][1].inside(n)) build(m, 1);
    else { printf("-1\n"); return 0; }
    S[m + 1] = 0;
    printf("%s\n", S + 1);
    return 0;
}
// Time: O(N), Memory: O(N)
