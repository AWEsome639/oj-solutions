#include <bits/stdc++.h>
using namespace std;

// Bipartite matching: left = players (degree <= 2), right = ranks.
// Count perfect matchings modulo MOD; if unique output the assignment.

const int MOD = 1000000007;

int n;
vector<int> type;
vector<int> o1, o2;
vector<int> deg;
vector<int> hd, nxt, e;
int ecnt;

void addEdge(int r, int p) {
    e[ecnt] = p; nxt[ecnt] = hd[r]; hd[r] = ecnt++;
}

vector<int> used;
vector<int> matchedRight;
vector<int> assignAns;

int main() {
    scanf("%d", &n);
    type.assign(n + 1, 0);
    o1.assign(n + 1, 0);
    o2.assign(n + 1, 0);
    deg.assign(n + 1, 0);
    hd.assign(n + 1, -1);
    nxt.assign(2 * n + 5, -1);
    e.assign(2 * n + 5, 0);
    ecnt = 0;
    used.assign(n + 1, 0);
    matchedRight.assign(n + 1, 0);
    assignAns.assign(n + 1, 0);

    char buf[8];
    for (int i = 1; i <= n; i++) {
        scanf("%s", buf);
        if (buf[0] == 'T') {
            type[i] = 1;
            scanf("%d", &o1[i]);
            deg[o1[i]]++;
            addEdge(o1[i], i);
        } else {
            type[i] = 2;
            scanf("%d %d", &o1[i], &o2[i]);
            deg[o1[i]]++;
            deg[o2[i]]++;
            addEdge(o1[i], i);
            addEdge(o2[i], i);
        }
    }

    queue<int> q;
    for (int r = 1; r <= n; r++) {
        if (deg[r] == 1) q.push(r);
    }

    while (!q.empty()) {
        int r = q.front(); q.pop();
        int pi = -1;
        for (int x = hd[r]; x != -1; x = nxt[x]) {
            int p = e[x];
            if (!used[p]) { pi = p; break; }
        }
        if (pi == -1) continue;
        used[pi] = 1;
        assignAns[pi] = r;
        matchedRight[r] = 1;
        if (type[pi] == 2) {
            int s = (o1[pi] == r ? o2[pi] : o1[pi]);
            deg[s]--;
            if (deg[s] == 1) q.push(s);
        }
    }

    // any right left unmatched with no remaining option -> impossible
    for (int r = 1; r <= n; r++) {
        if (!matchedRight[r] && deg[r] == 0) {
            printf("NIE\n0\n");
            return 0;
        }
    }

    vector<int> visR(n + 1, 0), visL(n + 1, 0);
    long long ways = 1;

    for (int r = 1; r <= n; r++) {
        if (visR[r] || matchedRight[r] || deg[r] == 0) continue;
        queue<int> rq;
        rq.push(r); visR[r] = 1;
        int L = 0, R = 0;
        while (!rq.empty()) {
            int rr = rq.front(); rq.pop();
            R++;
            for (int x = hd[rr]; x != -1; x = nxt[x]) {
                int p = e[x];
                if (used[p] || visL[p]) continue;
                visL[p] = 1; L++;
                int other = o1[p];
                if (type[p] == 2 && o1[p] == rr) other = o2[p];
                if (!visR[other] && !matchedRight[other]) {
                    visR[other] = 1; rq.push(other);
                }
            }
        }
        if (L != R) {
            printf("NIE\n0\n");
            return 0;
        }
        ways = (ways * 2) % MOD;
    }

    if (ways == 1) {
        printf("TAK\n");
        for (int i = 1; i <= n; i++) printf("%d\n", assignAns[i]);
    } else {
        printf("NIE\n%lld\n", ways);
    }
    return 0;
}

// Time: O(n), Memory: O(n)
