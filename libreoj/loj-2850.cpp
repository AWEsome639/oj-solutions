#include <bits/stdc++.h>
using namespace std;

// Segment tree over suffix-node IDs (IDs are in nondecreasing numeric order
// of the suffix they represent).  For each active node X:
//   val[X] = highest_bit(X) + number_of_active_nodes_with_greater_ID
// and we maintain the maximum (val, X), ties broken by the larger ID.
static const int NEG = -1000000000;
struct SegTree {
    int n;
    vector<int> mxVal, mxId, cnt, lazy;
    SegTree(int n_) : n(n_) {
        int sz = 4 * n + 8;
        mxVal.assign(sz, NEG);
        mxId.assign(sz, 0);
        cnt.assign(sz, 0);
        lazy.assign(sz, 0);
        if (n > 0) build(1, 1, n);
    }
    inline void pull(int k) {
        int a = k << 1, b = a | 1;
        cnt[k] = cnt[a] + cnt[b];
        if (mxVal[a] > mxVal[b] || (mxVal[a] == mxVal[b] && mxId[a] > mxId[b])) {
            mxVal[k] = mxVal[a]; mxId[k] = mxId[a];
        } else {
            mxVal[k] = mxVal[b]; mxId[k] = mxId[b];
        }
    }
    void build(int k, int l, int r) {
        lazy[k] = 0; cnt[k] = 0; mxVal[k] = NEG;
        if (l == r) { mxId[k] = l; return; }
        int mid = (l + r) >> 1;
        build(k << 1, l, mid);
        build(k << 1 | 1, mid + 1, r);
        pull(k);
    }
    inline void apply(int k, int v) {
        mxVal[k] += v;
        lazy[k] += v;
    }
    inline void push(int k) {
        if (lazy[k] != 0) {
            apply(k << 1, lazy[k]);
            apply(k << 1 | 1, lazy[k]);
            lazy[k] = 0;
        }
    }
    void update(int k, int l, int r, int pos, int val, int c) {
        if (l == r) {
            mxVal[k] = val; mxId[k] = l; cnt[k] = c; lazy[k] = 0;
            return;
        }
        push(k);
        int mid = (l + r) >> 1;
        if (pos <= mid) update(k << 1, l, mid, pos, val, c);
        else update(k << 1 | 1, mid + 1, r, pos, val, c);
        pull(k);
    }
    void rangeAdd(int k, int l, int r, int ql, int qr, int v) {
        if (ql > qr) return;
        if (ql <= l && r <= qr) { apply(k, v); return; }
        push(k);
        int mid = (l + r) >> 1;
        if (ql <= mid) rangeAdd(k << 1, l, mid, ql, qr, v);
        if (qr > mid) rangeAdd(k << 1 | 1, mid + 1, r, ql, qr, v);
        pull(k);
    }
    int queryCnt(int k, int l, int r, int ql, int qr) {
        if (ql > qr) return 0;
        if (ql <= l && r <= qr) return cnt[k];
        push(k);
        int mid = (l + r) >> 1, res = 0;
        if (ql <= mid) res += queryCnt(k << 1, l, mid, ql, qr);
        if (qr > mid) res += queryCnt(k << 1 | 1, mid + 1, r, ql, qr);
        return res;
    }
};

struct Frame {
    int x, stage, hei, now, id;
    vector<int> del;
    Frame(int x_ = 0) : x(x_), stage(0), hei(0), now(0), id(0) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<string> s(n + 1);
    int mxlen = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> s[i];
        mxlen = max(mxlen, (int)s[i].size());
    }

    // vt[p] contains numbers having a set bit at position p (0 = LSB).
    vector<vector<int> > vt(mxlen + 1);
    int totalOnes = 0;
    for (int i = 1; i <= n; ++i) {
        int len = (int)s[i].size();
        for (int p = 0; p < len; ++p) {
            if (s[i][len - 1 - p] == '1') {
                vt[p].push_back(i);
                ++totalOnes;
            }
        }
    }
    if (totalOnes == 0) { cout << "0\n"; return 0; }

    // Every number is a chain of suffix nodes.  fir[i] is the node for the
    // current highest set bit; nxt[node] deletes that highest set bit.
    vector<int> fir(n + 1, 0), nxt(totalOnes + 1, 0), h(totalOnes + 1, 0);
    int M = 0;
    for (int p = 0; p < mxlen; ++p) {
        sort(vt[p].begin(), vt[p].end(), [&](int a, int b) {
            if (fir[a] != fir[b]) return fir[a] < fir[b];
            return a < b;
        });
        for (int x : vt[p]) {
            ++M;
            nxt[M] = fir[x];
            h[M] = p;
            fir[x] = M;
        }
    }

    SegTree seg(M);
    set<int> active;

    auto reborn = [&](int X) {
        if (X <= 0) return;
        if (X > 1) seg.rangeAdd(1, 1, M, 1, X - 1, 1);
        int greater = (X < M) ? seg.queryCnt(1, 1, M, X + 1, M) : 0;
        seg.update(1, 1, M, X, h[X] + greater, 1);
        active.insert(X);
    };
    auto destroy = [&](int X) {
        if (X <= 0) return;
        if (X > 1) seg.rangeAdd(1, 1, M, 1, X - 1, -1);
        seg.update(1, 1, M, X, NEG, 0);
        active.erase(X);
    };

    for (int i = 1; i <= n; ++i) {
        if (fir[i]) reborn(fir[i]);
    }

    // Answer bits are indexed from 0 (LSB).  Their maximum index is at most
    // mxlen + n - 1, so allocate a little extra room.
    vector<int> ans(mxlen + n + 10, 0);
    vector<Frame> stk;

    // Propagate a failed check() call after its frame has been popped.
    // Returns true if a fallback child frame was pushed, false if the root
    // call itself failed (overall failure).
    auto propagateFailure = [&]() -> bool {
        while (!stk.empty()) {
            Frame &p = stk.back();
            if (p.stage == 1) {
                // First child check(now) failed.
                if (nxt[p.id]) destroy(nxt[p.id]);
                if (p.hei == p.x) {
                    for (int i = p.now + 1; i <= p.hei; ++i) ans[i] = 0;
                    for (int node : p.del) reborn(node);
                    stk.pop_back();
                    continue;
                }
                // Shift the chosen prefix of bits one position upward and
                // promote the critical node completely (its lower suffix is
                // no longer needed).
                ans[p.hei + 1] = 1;
                ans[p.now + 1] = 0;
                p.stage = 2;
                int childX = p.now + 1;
                stk.push_back(Frame(childX));
                return true;
            } else {
                // Second (fallback) child failed as well: restore the state
                // from before this frame was entered.
                for (int i = p.now + 1; i <= p.hei + 1; ++i) ans[i] = 0;
                for (int node : p.del) reborn(node);
                stk.pop_back();
                continue;
            }
        }
        return false;
    };

    stk.push_back(Frame(mxlen + n));
    bool success = false;
    while (true) {
        Frame &f = stk.back();
        if (active.empty()) { success = true; break; }
        int hei = seg.mxVal[1];
        int id = seg.mxId[1];
        if (hei > f.x) {
            stk.pop_back();
            if (!propagateFailure()) { success = false; break; }
            continue;
        }

        f.hei = hei;
        f.id = id;
        f.now = hei;

        // Assign bits hei, hei-1, ... to the largest active nodes until the
        // critical node id (which attains the maximum) is reached.
        // Nodes before it get a bit strictly above their highest set bit and
        // are finished; node id keeps its highest bit and leaves its lower
        // suffix active.
        while (true) {
            int node = *active.rbegin();
            destroy(node);
            f.del.push_back(node);
            ans[f.now] = 1;
            --f.now;
            if (node == id) break;
        }
        if (nxt[id]) reborn(nxt[id]);
        f.stage = 1;
        int childX = f.now;
        stk.push_back(Frame(childX));
    }

    if (!success) {
        // The problem guarantees existence (e.g. using enough high bits).
        // This branch should never be reached.
        return 0;
    }

    int hi = (int)ans.size() - 1;
    while (hi > 0 && ans[hi] == 0) --hi;
    if (ans[hi] == 0) {
        cout << "0\n";
    } else {
        string out;
        out.reserve(hi + 1);
        for (int i = hi; i >= 0; --i) out.push_back(char('0' + ans[i]));
        cout << out << '\n';
    }
    return 0;
}
