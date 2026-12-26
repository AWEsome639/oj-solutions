#include <bits/stdc++.h>
using namespace std;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static inline int readInt() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    int c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}

struct Seg { int end; int color; };

int main() {
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    vector<int> a(n + 1);
    vector<int> colors;
    colors.reserve(n + m);
    for (int i = 1; i <= n; i++) { a[i] = readInt(); colors.push_back(a[i]); }
    vector<int> opType(m), opL(m), opR(m), opX(m, 0);
    for (int i = 0; i < m; i++) {
        int t = readInt();
        opType[i] = t;
        if (t == 1) {
            opL[i] = readInt(); opR[i] = readInt(); opX[i] = readInt();
            colors.push_back(opX[i]);
        } else {
            opL[i] = readInt(); opR[i] = readInt();
        }
    }
    sort(colors.begin(), colors.end());
    colors.erase(unique(colors.begin(), colors.end()), colors.end());
    int K = (int)colors.size();
    auto getColor = [&](int v) -> int {
        return (int)(lower_bound(colors.begin(), colors.end(), v) - colors.begin());
    };
    vector<int> pre(n + 1, 0);
    vector<int> last(K, 0);
    for (int i = 1; i <= n; i++) {
        int c = getColor(a[i]);
        a[i] = c;
        pre[i] = last[c];
        last[c] = i;
    }
    // block decomposition over pre
    const int B = 450;
    int nb = (n + B - 1) / B;
    vector<vector<int> > blocks(nb);
    for (int i = 1; i <= n; i++) blocks[(i - 1) / B].push_back(pre[i]);
    for (int b = 0; b < nb; b++) sort(blocks[b].begin(), blocks[b].end());
    auto setPre = [&](int pos, int val) {
        int old = pre[pos];
        if (old == val) return;
        pre[pos] = val;
        int b = (pos - 1) / B;
        vector<int>& vec = blocks[b];
        vector<int>::iterator it = lower_bound(vec.begin(), vec.end(), old);
        if (it != vec.end()) vec.erase(it);
        it = lower_bound(vec.begin(), vec.end(), val);
        vec.insert(it, val);
    };
    auto queryCount = [&](int l, int r) -> int {
        int bL = (l - 1) / B, bR = (r - 1) / B;
        int res = 0;
        if (bL == bR) {
            for (int i = l; i <= r; i++) if (pre[i] < l) res++;
        } else {
            int e1 = min(n, (bL + 1) * B);
            for (int i = l; i <= e1; i++) if (pre[i] < l) res++;
            int s2 = bR * B + 1;
            for (int i = s2; i <= r; i++) if (pre[i] < l) res++;
            for (int b = bL + 1; b < bR; b++) {
                res += (int)(lower_bound(blocks[b].begin(), blocks[b].end(), l) - blocks[b].begin());
            }
        }
        return res;
    };
    map<int, Seg> seg;
    vector<set<int> > colStarts(K);
    {
        int s = 1;
        while (s <= n) {
            int e = s;
            while (e + 1 <= n && a[e + 1] == a[s]) e++;
            seg[s] = {e, a[s]};
            colStarts[a[s]].insert(s);
            s = e + 1;
        }
    }
    auto split = [&](int pos) -> map<int, Seg>::iterator {
        if (pos > n) return seg.end();
        map<int, Seg>::iterator it = prev(seg.upper_bound(pos));
        if (it->first == pos) return it;
        int s = it->first, e = it->second.end, c = it->second.color;
        seg.erase(it);
        seg[s] = {pos - 1, c};
        colStarts[c].insert(pos);
        return seg.emplace(pos, Seg{e, c}).first;
    };
    string out;
    out.reserve((size_t)m * 8);
    char buf[32];
    vector<pair<int, Seg> > removed;
    vector<int> touchedColors;
    for (int qi = 0; qi < m; qi++) {
        if (opType[qi] == 2) {
            int l = opL[qi], r = opR[qi];
            int ans = queryCount(l, r);
            int len = snprintf(buf, sizeof(buf), "%d\n", ans);
            out.append(buf, len);
            continue;
        }
        int l = opL[qi], r = opR[qi], x = getColor(opX[qi]);
        split(l);
        split(r + 1);
        // previous x occurrence before l
        int prevX = 0;
        {
            set<int>::iterator it = colStarts[x].lower_bound(l);
            if (it != colStarts[x].begin()) {
                --it;
                map<int, Seg>::iterator sit = seg.find(*it);
                if (sit != seg.end()) prevX = sit->second.end;
            }
        }
        bool leftMerge = false;
        int newL = l;
        map<int, Seg>::iterator itL = seg.find(l);
        if (itL != seg.begin()) {
            map<int, Seg>::iterator ip = prev(itL);
            if (ip->second.color == x && ip->second.end == l - 1) {
                leftMerge = true;
                newL = ip->first;
            }
        }
        bool rightMerge = false;
        int rightEnd = r;
        if (r + 1 <= n) {
            map<int, Seg>::iterator itR = seg.find(r + 1);
            if (itR != seg.end() && itR->second.color == x) {
                rightMerge = true;
                rightEnd = itR->second.end;
            }
        }
        // collect and remove segments in [l,r]
        removed.clear();
        touchedColors.clear();
        {
            map<int, Seg>::iterator it = seg.lower_bound(l);
            while (it != seg.end() && it->first <= r) {
                removed.push_back(*it);
                touchedColors.push_back(it->second.color);
                ++it;
            }
        }
        for (size_t i = 0; i < removed.size(); i++) {
            int s = removed[i].first;
            int c = removed[i].second.color;
            if (s > l) setPre(s, s - 1);
            colStarts[c].erase(s);
            seg.erase(s);
        }
        sort(touchedColors.begin(), touchedColors.end());
        touchedColors.erase(unique(touchedColors.begin(), touchedColors.end()), touchedColors.end());
        // update successors of other colors
        for (size_t i = 0; i < touchedColors.size(); i++) {
            int c = touchedColors[i];
            if (c == x) continue;
            set<int>& cs = colStarts[c];
            if (cs.empty()) continue;
            set<int>::iterator succ = cs.upper_bound(r);
            if (succ == cs.end()) continue;
            int ns = *succ;
            int lastBefore = 0;
            set<int>::iterator pit = cs.lower_bound(l);
            if (pit != cs.begin()) {
                --pit;
                map<int, Seg>::iterator sit = seg.find(*pit);
                if (sit != seg.end()) lastBefore = sit->second.end;
            }
            setPre(ns, lastBefore);
        }
        // boundaries for color x
        setPre(l, prevX);
        if (rightMerge) {
            colStarts[x].erase(r + 1);
            seg.erase(r + 1);
            setPre(r + 1, r);
        } else {
            set<int>& cs = colStarts[x];
            set<int>::iterator succ = cs.upper_bound(r);
            if (succ != cs.end()) {
                setPre(*succ, r);
            }
        }
        // create merged segment
        if (leftMerge) {
            map<int, Seg>::iterator it = seg.find(newL);
            it->second.end = rightEnd;
            it->second.color = x;
        } else {
            seg[newL] = {rightEnd, x};
            colStarts[x].insert(newL);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
