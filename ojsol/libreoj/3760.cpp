#include <bits/stdc++.h>
using namespace std;

int n, m;
int k_[2005];
int head_[2005], nxt_[2005];   // graph: head_[b] -> list of predecessors of b
vector<int> preds[2005];
int outdeg[2005];

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &k_[i]);
    outdeg[1] = 0;
    for (int i = 1; i <= n; i++) { outdeg[i] = 0; preds[i].clear(); }
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        preds[b].push_back(a);   // a must be before b => when b placed, a may free
        outdeg[a]++;
    }

    // ---------- part 1: any feasible sequence ----------
    // reverse greedy: fill position p from n down to 1, pick available plane with largest k
    vector<int> order(n + 1, 0);
    {
        static int deg[2005];
        for (int i = 1; i <= n; i++) deg[i] = outdeg[i];
        priority_queue<pair<int,int> > pq;
        for (int i = 1; i <= n; i++) if (deg[i] == 0) pq.push(make_pair(k_[i], i));
        for (int p = n; p >= 1; p--) {
            if (pq.empty()) break;
            pair<int,int> top = pq.top(); pq.pop();
            if (top.first < p) break;
            int id = top.second;
            order[p] = id;
            for (size_t t = 0; t < preds[id].size(); t++) {
                int pre = preds[id][t];
                if (--deg[pre] == 0) pq.push(make_pair(k_[pre], pre));
            }
        }
    }
    for (int p = 1; p <= n; p++) printf("%d%c", order[p], p == n ? '\n' : ' ');

    // ---------- part 2: min possible position of every plane ----------
    // for each x: same reverse greedy but never take x while another candidate exists
    static int bhead[2005];
    static int deg[2005];
    vector<int> mn(n + 1, 1);
    for (int x = 1; x <= n; x++) {
        for (int v = 0; v <= n; v++) bhead[v] = -1;
        int bmax = 0;
        for (int i = 1; i <= n; i++) deg[i] = outdeg[i];
        int xAvail = 0;
        for (int i = 1; i <= n; i++) {
            if (deg[i] != 0) continue;
            if (i == x) { xAvail = 1; continue; }
            int kk = k_[i];
            nxt_[i] = bhead[kk];
            bhead[kk] = i;
            if (kk > bmax) bmax = kk;
        }
        int placedX = 0;
        for (int p = n; p >= 1; p--) {
            while (bmax > 0 && bhead[bmax] == -1) bmax--;
            int pick;
            if (bmax >= 1 && bmax >= p && bhead[bmax] != -1) {
                pick = bhead[bmax];
                bhead[bmax] = nxt_[pick];
            } else if (xAvail && k_[x] >= p) {
                pick = x;
                mn[x] = p;
                placedX = 1;
            } else break;
            for (size_t t = 0; t < preds[pick].size(); t++) {
                int pre = preds[pick][t];
                if (--deg[pre] == 0) {
                    if (pre == x) xAvail = 1;
                    else {
                        int kk = k_[pre];
                        nxt_[pre] = bhead[kk];
                        bhead[kk] = pre;
                        if (kk > bmax) bmax = kk;
                    }
                }
            }
            if (placedX) break;
        }
        if (!placedX) mn[x] = 1;
    }
    for (int i = 1; i <= n; i++) printf("%d%c", mn[i], i == n ? '\n' : ' ');
    return 0;
}
