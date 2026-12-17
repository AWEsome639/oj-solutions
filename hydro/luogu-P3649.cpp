#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 300005;

int treeNext[MAXN][26];
int palLen[MAXN];
int failLink[MAXN];
int occ[MAXN];
int nodeCnt;
int lastNode;
char buf[MAXN];

int createNode(int l) {
    for (int i = 0; i < 26; ++i) treeNext[nodeCnt][i] = 0;
    palLen[nodeCnt] = l;
    occ[nodeCnt] = 0;
    return nodeCnt++;
}

int getFail(int x, int pos) {
    while (pos - palLen[x] - 1 < 0 || buf[pos - palLen[x] - 1] != buf[pos]) {
        x = failLink[x];
    }
    return x;
}

int main() {
    if (scanf("%s", buf) != 1) {
        return 0;
    }
    int n = (int)strlen(buf);

    nodeCnt = 0;
    createNode(-1); /* root of odd palindromes */
    createNode(0);  /* root of even palindromes */
    failLink[0] = 0;
    failLink[1] = 0;
    lastNode = 1;

    for (int i = 0; i < n; ++i) {
        int c = buf[i] - 'a';
        int cur = getFail(lastNode, i);
        if (treeNext[cur][c] == 0) {
            int now = createNode(palLen[cur] + 2);
            int f = getFail(failLink[cur], i);
            if (treeNext[f][c] != 0) {
                failLink[now] = treeNext[f][c];
            } else {
                failLink[now] = 1;
            }
            treeNext[cur][c] = now;
        }
        lastNode = treeNext[cur][c];
        ++occ[lastNode];
    }

    long long ans = 0;
    for (int i = nodeCnt - 1; i >= 2; --i) {
        occ[failLink[i]] += occ[i];
        long long val = (long long)occ[i] * palLen[i];
        if (val > ans) {
            ans = val;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
