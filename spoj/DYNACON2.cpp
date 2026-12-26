#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static int readInt() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return -1; } } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}
static char readCmd() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, BUFSIZE, stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    char c;
    do { c = ibuf[ipos++]; if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; } } while (c <= ' ');
    char first = c;
    while (c > ' ') {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    // first: 'a' add, 'r' rem, 'c' conn
    return first;
}

struct Cmd { int type, a, b; };
static vector<vector<pair<int, int> > > segTree;
static vector<Cmd> cmds;
static vector<int> ufParent, ufSize;
static vector<pair<int, int> > hist; // (attached root, old size of its parent)
static string outText;

static int findRoot(int x) {
    while (ufParent[x] != x) x = ufParent[x];
    return x;
}
static void unite(int a, int b) {
    int ra = findRoot(a), rb = findRoot(b);
    if (ra == rb) return;
    if (ufSize[ra] < ufSize[rb]) swap(ra, rb);
    hist.push_back(make_pair(rb, ufSize[ra]));
    ufParent[rb] = ra;
    ufSize[ra] += ufSize[rb];
}
static void rollback(size_t snap) {
    while (hist.size() > snap) {
        pair<int, int> e = hist.back();
        hist.pop_back();
        int rb = e.first;
        int ra = ufParent[rb];
        ufParent[rb] = rb;
        ufSize[ra] = e.second;
    }
}
static void addInterval(int node, int l, int r, int ql, int qr, pair<int, int> e) {
    if (ql <= l && r <= qr) { segTree[node].push_back(e); return; }
    int mid = (l + r) >> 1;
    if (ql <= mid) addInterval(node << 1, l, mid, ql, qr, e);
    if (qr > mid) addInterval(node << 1 | 1, mid + 1, r, ql, qr, e);
}
static void solveTime(int node, int l, int r) {
    size_t snap = hist.size();
    for (size_t i = 0; i < segTree[node].size(); i++)
        unite(segTree[node][i].first, segTree[node][i].second);
    if (l == r) {
        if (cmds[l].type == 2) {
            outText += (findRoot(cmds[l].a) == findRoot(cmds[l].b)) ? "YES\n" : "NO\n";
        }
    } else {
        int mid = (l + r) >> 1;
        solveTime(node << 1, l, mid);
        solveTime(node << 1 | 1, mid + 1, r);
    }
    rollback(snap);
}

int main() {
    int N = readInt();
    int M = readInt();
    if (N < 0 || M < 0) return 0;
    cmds.assign(M + 1, {2, 0, 0});
    segTree.assign(4 * (M + 2), vector<pair<int, int> >());
    unordered_map<long long, int> startTime;
    startTime.reserve(200000);
    startTime.max_load_factor(0.7f);
    for (int t = 1; t <= M; t++) {
        char c = readCmd();
        int a = readInt(), b = readInt();
        if (a > b) swap(a, b);
        long long key = ((long long)a << 32) | (unsigned int)b;
        if (c == 'a') {
            cmds[t] = {0, a, b};
            startTime[key] = t;
        } else if (c == 'r') {
            cmds[t] = {1, a, b};
            auto it = startTime.find(key);
            if (it != startTime.end()) {
                int st = it->second;
                if (st <= t - 1) addInterval(1, 1, M, st, t - 1, make_pair(a, b));
                startTime.erase(it);
            }
        } else {
            cmds[t] = {2, a, b};
        }
    }
    for (auto& kv : startTime) {
        int u = (int)(kv.first >> 32);
        int v = (int)(kv.first & 0xffffffffULL);
        int st = kv.second;
        if (st <= M) addInterval(1, 1, M, st, M, make_pair(u, v));
    }
    ufParent.resize(N + 1);
    ufSize.assign(N + 1, 1);
    for (int i = 1; i <= N; i++) ufParent[i] = i;
    hist.reserve(100000);
    outText.reserve(1 << 20);
    solveTime(1, 1, M);
    fwrite(outText.data(), 1, outText.size(), stdout);
    return 0;
}
