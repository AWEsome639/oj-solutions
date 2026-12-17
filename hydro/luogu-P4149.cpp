#include <bits/stdc++.h>
using namespace std;

/* Centroid decomposition.
   For every centroid, collect (distance, edge count) of all nodes in each
   branch, answer queries against a global best[] table, then merge. */

static const int MAXN = 200005;
static const int MAXK = 1000005;
static const int INF = 1000000000;

int n, K;
int head[MAXN], nxtEdge[2 * MAXN], toNode[2 * MAXN], wtEdge[2 * MAXN];
int edgeCnt = 0;

bool removed[MAXN];
int sub[MAXN], parentTmp[MAXN], orderArr[MAXN];

int bestArr[MAXK];

int stU[MAXN], stP[MAXN], stD[MAXN], stE[MAXN];

void addEdge(int u, int v, int w) {
    nxtEdge[edgeCnt] = head[u];
    toNode[edgeCnt] = v;
    wtEdge[edgeCnt] = w;
    head[u] = edgeCnt++;
}

/* iterative size computation; returns component size */
int calcSize(int root) {
    int cnt = 0;
    orderArr[cnt++] = root;
    parentTmp[root] = -1;
    for (int i = 0; i < cnt; i++) {
        int u = orderArr[i];
        for (int e = head[u]; e != -1; e = nxtEdge[e]) {
            int v = toNode[e];
            if (v != parentTmp[u] && !removed[v]) {
                parentTmp[v] = u;
                orderArr[cnt++] = v;
            }
        }
    }
    for (int i = cnt - 1; i >= 0; i--) {
        int u = orderArr[i];
        int s = 1;
        for (int e = head[u]; e != -1; e = nxtEdge[e]) {
            int v = toNode[e];
            if (v != parentTmp[u] && !removed[v]) s += sub[v];
        }
        sub[u] = s;
    }
    return cnt;
}

int findCentroid(int root, int total) {
    int u = root, p = -1;
    while (true) {
        int go = -1;
        for (int e = head[u]; e != -1; e = nxtEdge[e]) {
            int v = toNode[e];
            if (v != p && !removed[v] && sub[v] > total / 2) {
                go = v;
                break;
            }
        }
        if (go < 0) return u;
        p = u;
        u = go;
    }
}

/* iterative collection of (dist, edges) inside one branch */
void collectIter(int start, int startPar, int startDist,
                 vector<pair<int, int> > &res) {
    if (startDist > K) return;
    int top = 0;
    stU[top] = start;
    stP[top] = startPar;
    stD[top] = startDist;
    stE[top] = 1;
    top++;
    while (top > 0) {
        top--;
        int u = stU[top], p = stP[top], d = stD[top], c = stE[top];
        res.push_back(make_pair(d, c));
        for (int e = head[u]; e != -1; e = nxtEdge[e]) {
            int v = toNode[e];
            if (v == p || removed[v]) continue;
            int nd = d + wtEdge[e];
            if (nd <= K) {
                stU[top] = v;
                stP[top] = u;
                stD[top] = nd;
                stE[top] = c + 1;
                top++;
            }
        }
    }
}

int main() {
    scanf("%d %d", &n, &K);
    memset(head, -1, sizeof(head));
    for (int i = 0; i < n - 1; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        addEdge(u, v, w);
        addEdge(v, u, w);
    }

    for (int i = 0; i <= K; i++) bestArr[i] = INF;
    int ans = INF;

    vector<int> roots;
    vector<int> touched;
    vector<pair<int, int> > res;
    roots.push_back(0);

    while (!roots.empty()) {
        int root = roots.back();
        roots.pop_back();

        int total = calcSize(root);
        int c = findCentroid(root, total);
        removed[c] = true;

        bestArr[0] = 0;
        touched.clear();
        touched.push_back(0);

        for (int e = head[c]; e != -1; e = nxtEdge[e]) {
            int v = toNode[e];
            if (removed[v]) continue;

            res.clear();
            collectIter(v, c, wtEdge[e], res);

            /* query: combine with already merged branches */
            for (size_t t = 0; t < res.size(); t++) {
                int d = res[t].first, cnt = res[t].second;
                int need = K - d;
                if (bestArr[need] != INF) {
                    int cand = cnt + bestArr[need];
                    if (cand < ans) ans = cand;
                }
            }
            /* merge current branch into best[] */
            for (size_t t = 0; t < res.size(); t++) {
                int d = res[t].first, cnt = res[t].second;
                if (bestArr[d] == INF) touched.push_back(d);
                if (cnt < bestArr[d]) bestArr[d] = cnt;
            }
        }

        for (size_t t = 0; t < touched.size(); t++) bestArr[touched[t]] = INF;

        for (int e = head[c]; e != -1; e = nxtEdge[e]) {
            int v = toNode[e];
            if (!removed[v]) roots.push_back(v);
        }
    }

    printf("%d\n", ans == INF ? -1 : ans);
    return 0;
}
