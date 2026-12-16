#include <bits/stdc++.h>
using namespace std;

struct Event { int type, a, b, ref; };
struct Run { int r, c; };
static int n, m;
static vector<Event> evs;
static map<int, Run> runs;
static vector<set<int> > colorStarts;
static vector<int> prevStart;
static vector<char> affFlag;
static vector<int> pointPos, pointVal, curPid;

static inline void emitAdd(int pos, int p) {
    int pid = (int)pointPos.size();
    pointPos.push_back(pos); pointVal.push_back(p); curPid[pos] = pid;
    Event e; e.type = 0; e.a = pos; e.b = p; e.ref = pid; evs.push_back(e);
}
static inline void emitDel(int pos, int p) {
    Event e; e.type = 1; e.a = pos; e.b = p; e.ref = curPid[pos]; evs.push_back(e);
}
static inline void emitQuery(int l, int r) { Event e; e.type = 2; e.a = l; e.b = r; e.ref = 0; evs.push_back(e); }

static map<int, Run>::iterator splitRun(int pos) {
    if (pos > n) return runs.end();
    map<int, Run>::iterator it = runs.upper_bound(pos);
    --it;
    int L = it->first;
    if (L == pos) return it;
    Run old = it->second;
    it->second.r = pos - 1;
    Run nr; nr.r = old.r; nr.c = old.c;
    map<int, Run>::iterator nit = runs.insert(make_pair(pos, nr)).first;
    colorStarts[old.c].insert(pos);
    prevStart[pos] = pos - 1;
    emitAdd(pos, pos - 1);
    return nit;
}

static void doAssign(int l, int r, int x) {
    map<int, Run>::iterator itr = splitRun(l);
    map<int, Run>::iterator endIt = (r + 1 <= n) ? splitRun(r + 1) : runs.end();

    static vector<int> aff; aff.clear();
    for (map<int, Run>::iterator it = itr; it != endIt; ) {
        int L = it->first;
        Run cur = it->second;
        int oldp = prevStart[L];
        emitDel(L, oldp);
        colorStarts[cur.c].erase(L);
        if (!affFlag[cur.c]) { affFlag[cur.c] = 1; aff.push_back(cur.c); }
        map<int, Run>::iterator nx = next(it);
        runs.erase(it);
        it = nx;
    }

    // merge with run starting at r+1 if same colour
    int newR = r;
    if (r + 1 <= n) {
        map<int, Run>::iterator rt = runs.find(r + 1);
        if (rt != runs.end() && rt->second.c == x) {
            newR = rt->second.r;
            emitDel(r + 1, prevStart[r + 1]);
            colorStarts[x].erase(r + 1);
            runs.erase(rt);
        }
    }
    // previous occurrence end for new run start l
    int prevEnd = 0;
    {
        set<int>::iterator sit = colorStarts[x].lower_bound(l);
        if (sit != colorStarts[x].begin()) {
            --sit;
            prevEnd = runs[*sit].r;
        }
    }
    Run nr; nr.r = newR; nr.c = x;
    runs.insert(make_pair(l, nr));
    colorStarts[x].insert(l);
    prevStart[l] = prevEnd;
    emitAdd(l, prevEnd);
    if (!affFlag[x]) { affFlag[x] = 1; aff.push_back(x); }

    for (size_t z = 0; z < aff.size(); z++) {
        int c = aff[z];
        affFlag[c] = 0;
        set<int> &S = colorStarts[c];
        set<int>::iterator sit = S.upper_bound(r);
        if (sit == S.end()) continue;
        int nxt = *sit;
        int newPrev = 0;
        if (sit != S.begin()) {
            set<int>::iterator pit = sit; --pit;
            newPrev = runs[*pit].r;
        }
        if (newPrev != prevStart[nxt]) {
            emitDel(nxt, prevStart[nxt]);
            emitAdd(nxt, newPrev);
            prevStart[nxt] = newPrev;
        }
    }
}

// Fenwick-of-Fenwick (flattened)
static vector<int> flatC, flatBit, nodeStart, nodeLen, bitStart, pidIdx;
static const int MAXSTEP = 18;
static inline void bitUpdatePid(int pid, int delta) {
    int i = pointPos[pid], step = 0;
    while (i <= n) {
        int l = nodeLen[i], b = bitStart[i], idx = pidIdx[pid * MAXSTEP + step];
        for (int j = idx; j <= l; j += j & -j) flatBit[b + j] += delta;
        i += i & -i; step++;
    }
}
static inline int bitQuery(int pos, int val) {
    int res = 0;
    for (int i = pos; i > 0; i -= i & -i) {
        int s = nodeStart[i], l = nodeLen[i];
        int idx = (int)(lower_bound(flatC.begin() + s, flatC.begin() + s + l, val) - flatC.begin()) - s;
        int b = bitStart[i];
        for (int j = idx; j > 0; j -= j & -j) res += flatBit[b + j];
    }
    return res;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> raw(n + 1);
    vector<int> allColors;
    allColors.reserve(n + m + 5);
    for (int i = 1; i <= n; i++) { scanf("%d", &raw[i]); allColors.push_back(raw[i]); }
    struct Op { int op, l, r, x; };
    vector<Op> ops(m);
    for (int i = 0; i < m; i++) {
        int op; scanf("%d", &op);
        ops[i].op = op;
        if (op == 1) { scanf("%d %d %d", &ops[i].l, &ops[i].r, &ops[i].x); allColors.push_back(ops[i].x); }
        else { scanf("%d %d", &ops[i].l, &ops[i].r); ops[i].x = 0; }
    }
    sort(allColors.begin(), allColors.end());
    allColors.erase(unique(allColors.begin(), allColors.end()), allColors.end());
    int C = (int)allColors.size();
    vector<int> comp(n + 1);
    for (int i = 1; i <= n; i++) comp[i] = (int)(lower_bound(allColors.begin(), allColors.end(), raw[i]) - allColors.begin());
    for (int i = 0; i < m; i++) if (ops[i].op == 1)
        ops[i].x = (int)(lower_bound(allColors.begin(), allColors.end(), ops[i].x) - allColors.begin());

    bool hasQuery = false;
    for (int i = 0; i < m; i++) if (ops[i].op == 2) hasQuery = true;
    if (!hasQuery) return 0;
    colorStarts.assign(C, set<int>());
    prevStart.assign(n + 2, 0);
    curPid.assign(n + 2, 0);
    affFlag.assign(C, 0);
    evs.reserve(4 * (n + m) + 10);

    // build initial runs
    vector<int> lastEnd(C, 0);
    for (int i = 1; i <= n; ) {
        int j = i; int c = comp[i];
        while (j + 1 <= n && comp[j + 1] == c) j++;
        Run r; r.r = j; r.c = c;
        runs.insert(make_pair(i, r));
        colorStarts[c].insert(i);
        prevStart[i] = lastEnd[c];
        lastEnd[c] = j;
        emitAdd(i, prevStart[i]);
        i = j + 1;
    }
    for (int i = 0; i < m; i++) {
        if (ops[i].op == 1) doAssign(ops[i].l, ops[i].r, ops[i].x);
        else emitQuery(ops[i].l, ops[i].r);
    }

    // collect coordinates
    vector<vector<int> > coords(n + 1);
    for (size_t e = 0; e < evs.size(); e++) {
        if (evs[e].type == 0) {
            int pos = evs[e].a, p = evs[e].b;
            for (int i = pos; i <= n; i += i & -i) coords[i].push_back(p);
        }
    }
    nodeStart.assign(n + 2, 0); nodeLen.assign(n + 2, 0); bitStart.assign(n + 2, 0);
    long long total = 0;
    for (int i = 1; i <= n; i++) {
        vector<int> &c = coords[i];
        sort(c.begin(), c.end());
        c.erase(unique(c.begin(), c.end()), c.end());
        nodeStart[i] = (int)total;
        nodeLen[i] = (int)c.size();
        total += c.size();
    }
    flatC.resize(total);
    for (int i = 1; i <= n; i++) {
        if (!coords[i].empty()) memcpy(&flatC[nodeStart[i]], coords[i].data(), coords[i].size() * sizeof(int));
        vector<int>().swap(coords[i]);
    }
    bitStart[1] = 0;
    long long btotal = 0;
    for (int i = 1; i <= n; i++) { bitStart[i] = (int)btotal; btotal += nodeLen[i] + 1; }
    bitStart[n + 1] = (int)btotal;
    flatBit.assign(btotal + 2, 0);
    // precompute inner indices for every point id
    int P = (int)pointPos.size();
    pidIdx.assign((size_t)P * MAXSTEP, 0);
    for (int pid = 0; pid < P; pid++) {
        int i = pointPos[pid], val = pointVal[pid], step = 0;
        while (i <= n) {
            int s = nodeStart[i], l = nodeLen[i];
            int idx = (int)(lower_bound(flatC.begin() + s, flatC.begin() + s + l, val) - flatC.begin()) - s + 1;
            pidIdx[(size_t)pid * MAXSTEP + step] = idx;
            i += i & -i; step++;
        }
    }
    string out;
    for (size_t e = 0; e < evs.size(); e++) {
        int type = evs[e].type;
        if (type == 0) bitUpdatePid(evs[e].ref, 1);
        else if (type == 1) bitUpdatePid(evs[e].ref, -1);
        else {
            int a = evs[e].a, b = evs[e].b;
            int ans = 1;
            if (a < b) ans += bitQuery(b, a) - bitQuery(a, a);
            out += to_string(ans);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
