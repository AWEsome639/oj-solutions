#include <bits/stdc++.h>
using namespace std;

// Count walks from each apartment to the main building (node n+1).
// Cyclic nodes that can reach the main building are "zawsze".
// Finite counts are capped at CAP = 36500.

const int CAP = 36500;

static char ibuf[1 << 25];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}

static inline long long readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

int n, N, m;
vector<int> fhd, fto, fnxt;
vector<int> rhd, rto, rnxt;
int fcnt, rcnt;

vector<char> reachR;
vector<int> cid;
vector<int> csize;
vector<char> cinf;
vector<long long> F;
vector<int> chead, cnext;

void addF(int u, int v) {
    fto[fcnt] = v; fnxt[fcnt] = fhd[u]; fhd[u] = fcnt++;
}
void addR(int u, int v) {
    rto[rcnt] = v; rnxt[rcnt] = rhd[u]; rhd[u] = rcnt++;
}

int main() {
    n = (int)readInt();
    m = (int)readInt();
    N = n + 1;  // main building = n+1

    fhd.assign(N + 1, -1);
    rhd.assign(N + 1, -1);
    fto.resize(2 * m + 5);
    fnxt.resize(2 * m + 5);
    rto.resize(2 * m + 5);
    rnxt.resize(2 * m + 5);
    fcnt = rcnt = 0;

    vector<char> selfLoop(N + 1, 0);

    for (int i = 0; i < m; i++) {
        int a = (int)readInt();
        int b = (int)readInt();
        addF(a, b);
        addR(b, a);
        if (a == b) selfLoop[a] = 1;
    }

    // reachable to main building via reverse BFS
    reachR.assign(N + 1, 0);
    {
        queue<int> q;
        q.push(N);
        reachR[N] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int x = rhd[u]; x != -1; x = rnxt[x]) {
                int v = rto[x];
                if (!reachR[v]) { reachR[v] = 1; q.push(v); }
            }
        }
    }

    // Kosaraju pass 1: forward DFS finish order
    vector<char> vis(N + 1, 0);
    vector<int> order;
    order.reserve(N);

    for (int s = 1; s <= N; s++) {
        if (!reachR[s] || vis[s]) continue;
        vector<pair<int, int>> st;
        st.push_back({s, fhd[s]});
        vis[s] = 1;
        while (!st.empty()) {
            int u = st.back().first;
            int &e = st.back().second;
            if (e == -1) {
                order.push_back(u);
                st.pop_back();
                continue;
            }
            int v = fto[e];
            e = fnxt[e];
            if (reachR[v] && !vis[v]) {
                vis[v] = 1;
                st.push_back({v, fhd[v]});
            }
        }
    }

    // Kosaraju pass 2: reverse graph, reverse finish order
    cid.assign(N + 1, -1);
    int C = 0;
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int s = order[i];
        if (cid[s] != -1) continue;
        queue<int> q;
        q.push(s);
        cid[s] = C;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int x = rhd[u]; x != -1; x = rnxt[x]) {
                int v = rto[x];
                if (reachR[v] && cid[v] == -1) {
                    cid[v] = C;
                    q.push(v);
                }
            }
        }
        C++;
    }

    csize.assign(C, 0);
    cinf.assign(C, 0);
    chead.assign(C, -1);
    cnext.assign(N + 1, -1);
    for (int u = 1; u <= N; u++) {
        if (!reachR[u]) continue;
        int c = cid[u];
        csize[c]++;
        cnext[u] = chead[c];
        chead[c] = u;
    }
    for (int u = 1; u <= N; u++) {
        if (!reachR[u]) continue;
        if (csize[cid[u]] > 1 || selfLoop[u]) cinf[cid[u]] = 1;
    }

    // propagate infinite backwards on reverse condensation edges
    {
        queue<int> q;
        for (int c = 0; c < C; c++) if (cinf[c]) q.push(c);
        while (!q.empty()) {
            int c = q.front(); q.pop();
            for (int u = chead[c]; u != -1; u = cnext[u]) {
                for (int x = rhd[u]; x != -1; x = rnxt[x]) {
                    int p = rto[x];
                    if (reachR[p] && !cinf[cid[p]]) {
                        cinf[cid[p]] = 1;
                        q.push(cid[p]);
                    }
                }
            }
        }
    }

    // DP: Kosaraju ids are source-first; sinks have larger ids, process desc.
    F.assign(N + 1, 0);
    F[N] = 1;
    for (int c = C - 1; c >= 0; c--) {
        if (cinf[c]) continue;
        for (int u = chead[c]; u != -1; u = cnext[u]) {
            if (u == N) continue;
            long long sum = 0;
            for (int x = fhd[u]; x != -1; x = fnxt[x]) {
                int v = fto[x];
                if (!reachR[v] || cinf[cid[v]]) continue;
                sum += F[v];
                if (sum > CAP) sum = CAP;
            }
            F[u] = sum;
        }
    }

    vector<int> infList;
    for (int u = 1; u <= n; u++) {
        if (reachR[u] && cinf[cid[u]]) infList.push_back(u);
    }

    if (!infList.empty()) {
        printf("zawsze\n");
        printf("%d\n", (int)infList.size());
        for (int i = 0; i < (int)infList.size(); i++) {
            printf("%d%c", infList[i], i + 1 == (int)infList.size() ? '\n' : ' ');
        }
        return 0;
    }

    long long best = -1;
    vector<int> bestList;
    for (int u = 1; u <= n; u++) {
        if (!reachR[u]) continue;
        if (F[u] > best) { best = F[u]; bestList.clear(); bestList.push_back(u); }
        else if (F[u] == best) bestList.push_back(u);
    }

    if (best < 0) best = 0;
    printf("%lld\n", best);
    printf("%d\n", (int)bestList.size());
    for (int i = 0; i < (int)bestList.size(); i++) {
        printf("%d%c", bestList[i], i + 1 == (int)bestList.size() ? '\n' : ' ');
    }
    return 0;
}

// Time: O(n + m), Memory: O(n + m)
