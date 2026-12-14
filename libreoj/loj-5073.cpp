#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int n, ans;
int a[N];
int s[4][N];
int jL[N], jR[N];
int lstL[4][N], lstR[4][N];

bool same(int l, int r) {
    int x = s[1][r] - s[1][l - 1];
    int y = s[2][r] - s[2][l - 1];
    int z = s[3][r] - s[3][l - 1];
    return x == y && y == z;
}

bool check(int l, int r) {
    int x = s[1][r] - s[1][l - 1];
    int y = s[2][r] - s[2][l - 1];
    int z = s[3][r] - s[3][l - 1];
    return x != y && y != z && x != z;
}

int askL(int l, int r) {
    if (l >= r) return 0;
    if (check(l, r)) return r - l + 1;
    for (int j = 1; j <= 3; j++) {
        r--;
        if (l >= r) return 0;
        if (check(l, r)) return r - l + 1;
        if (same(l, r)) break;
    }
    int x = s[1][r] - s[1][l - 1];
    int y = s[2][r] - s[2][l - 1];
    int z = s[3][r] - s[3][l - 1];
    if (x == y && y == z) return askL(l, jL[r] - 1);
    int t = x ^ y ^ z;
    int p = (x + y + z - t) >> 1;
    int c = (t == x ? 1 : (t == y ? 2 : 3));
    int nxt = lstL[c][r] - 1;
    if (t > p) nxt = max(nxt, r - (t - p));
    return askL(l, nxt);
}

int askR(int l, int r) {
    if (l >= r) return 0;
    if (check(l, r)) return r - l + 1;
    for (int j = 1; j <= 3; j++) {
        l++;
        if (l >= r) return 0;
        if (check(l, r)) return r - l + 1;
        if (same(l, r)) break;
    }
    int x = s[1][r] - s[1][l - 1];
    int y = s[2][r] - s[2][l - 1];
    int z = s[3][r] - s[3][l - 1];
    if (x == y && y == z) return askR(jR[l] + 1, r);
    int t = x ^ y ^ z;
    int p = (x + y + z - t) >> 1;
    int c = (t == x ? 1 : (t == y ? 2 : 3));
    int nxt = lstR[c][l] + 1;
    if (t > p) nxt = min(nxt, l + (t - p));
    return askR(nxt, r);
}

int main() {
    static char T[N];
    scanf("%d", &n);
    scanf("%s", T + 1);
    for (int i = 1; i <= n; i++) {
        if (T[i] == 'B') a[i] = 1;
        else if (T[i] == 'S') a[i] = 2;
        else a[i] = 3;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= 3; j++) {
            s[j][i] = s[j][i - 1];
            if (a[i] == j) s[j][i]++;
            if (a[i] == j) lstL[j][i] = lstL[j][i - 1];
            else lstL[j][i] = i;
        }
        if (i < 3 || !same(i - 2, i)) jL[i] = i;
        else jL[i] = jL[i - 3];
    }
    jR[n + 1] = n + 1;
    lstR[1][n + 1] = lstR[2][n + 1] = lstR[3][n + 1] = n + 1;
    for (int i = n; i >= 1; i--) {
        for (int j = 1; j <= 3; j++) {
            if (a[i] == j) lstR[j][i] = lstR[j][i + 1];
            else lstR[j][i] = i;
        }
        if (i > n - 2 || !same(i, i + 2)) jR[i] = i;
        else jR[i] = jR[i + 3];
    }
    ans = 0;
    int l = 1, r = n;
    for (int i = 0; i < 3; i++) {
        ans = max(ans, askL(l + i, r));
        ans = max(ans, askR(l, r - i));
    }
    if (ans) printf("%d\n", ans);
    else printf("NIE\n");
    return 0;
}
// Time: O(n), Memory: O(n)
