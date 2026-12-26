#include <bits/stdc++.h>
using namespace std;

static int segN;
static vector<int> segSum, segMin;

static void build(const string& s) {
    int n = (int)s.size();
    segN = 1;
    while (segN < n) segN <<= 1;
    segSum.assign(2 * segN, 0);
    segMin.assign(2 * segN, INT_MAX);
    for (int i = 0; i < n; i++) {
        int v = (s[i] == '(') ? 1 : -1;
        segSum[segN + i] = v;
        segMin[segN + i] = v;
    }
    for (int i = segN - 1; i >= 1; i--) {
        int l = i << 1, r = l | 1;
        segSum[i] = segSum[l] + segSum[r];
        if (segMin[l] == INT_MAX && segMin[r] == INT_MAX) segMin[i] = INT_MAX;
        else if (segMin[l] == INT_MAX) segMin[i] = segMin[r];
        else if (segMin[r] == INT_MAX) segMin[i] = segMin[l];
        else segMin[i] = min(segMin[l], segSum[l] + segMin[r]);
    }
}

static void update(int pos, int val) {
    int p = segN + pos;
    segSum[p] = val;
    segMin[p] = val;
    for (p >>= 1; p >= 1; p >>= 1) {
        int l = p << 1, r = l | 1;
        segSum[p] = segSum[l] + segSum[r];
        if (segMin[l] == INT_MAX && segMin[r] == INT_MAX) segMin[p] = INT_MAX;
        else if (segMin[l] == INT_MAX) segMin[p] = segMin[r];
        else if (segMin[r] == INT_MAX) segMin[p] = segMin[l];
        else segMin[p] = min(segMin[l], segSum[l] + segMin[r]);
        if (p == 1) break;
    }
}

int main() {
    for (int tc = 1; tc <= 10; tc++) {
        int n;
        if (scanf("%d", &n) != 1) break;
        char buf[30005];
        scanf("%s", buf);
        string s(buf);
        build(s);
        printf("Test %d:\n", tc);
        int m;
        scanf("%d", &m);
        for (int i = 0; i < m; i++) {
            int k;
            scanf("%d", &k);
            if (k == 0) {
                printf("%s\n", (segSum[1] == 0 && segMin[1] >= 0) ? "YES" : "NO");
            } else {
                int pos = k - 1;
                char c = s[pos];
                char nc = (c == '(') ? ')' : '(';
                s[pos] = nc;
                update(pos, nc == '(' ? 1 : -1);
            }
        }
    }
    return 0;
}
