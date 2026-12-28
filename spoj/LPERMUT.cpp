#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> mn, lazy;
    SegTree(int n_) : n(n_), mn(4*n_), lazy(4*n_) {}
    void build(int node, int l, int r) {
        if(l == r) { mn[node] = l; return; }
        int mid = (l+r)/2;
        build(node*2, l, mid);
        build(node*2+1, mid+1, r);
        mn[node] = min(mn[node*2], mn[node*2+1]);
    }
    void push(int node) {
        if(lazy[node]) {
            mn[node*2] += lazy[node];
            mn[node*2+1] += lazy[node];
            lazy[node*2] += lazy[node];
            lazy[node*2+1] += lazy[node];
            lazy[node] = 0;
        }
    }
    void add(int node, int l, int r, int ql, int qr, int val) {
        if(ql > r || qr < l) return;
        if(ql <= l && r <= qr) {
            mn[node] += val;
            lazy[node] += val;
            return;
        }
        push(node);
        int mid = (l+r)/2;
        add(node*2, l, mid, ql, qr, val);
        add(node*2+1, mid+1, r, ql, qr, val);
        mn[node] = min(mn[node*2], mn[node*2+1]);
    }
    int queryMin(int node, int l, int r, int ql, int qr) {
        if(ql > r || qr < l) return INT_MAX;
        if(ql <= l && r <= qr) return mn[node];
        push(node);
        int mid = (l+r)/2;
        return min(queryMin(node*2, l, mid, ql, qr),
                   queryMin(node*2+1, mid+1, r, ql, qr));
    }
    int findFirst(int node, int l, int r, int ql, int qr, int target) {
        if(ql > r || qr < l || mn[node] > target) return -1;
        if(l == r) return l;
        push(node);
        int mid = (l+r)/2;
        int res = findFirst(node*2, l, mid, ql, qr, target);
        if(res != -1) return res;
        return findFirst(node*2+1, mid+1, r, ql, qr, target);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> A(n+1);
    for(int i=1; i<=n; ++i) cin >> A[i];
    SegTree st(n);
    st.build(1, 1, n);
    vector<int> last(n+1, 0);
    int leftBound = 1;
    int ans = 0;
    vector<pair<int,int>> stk; // (value, leftStart)
    for(int v=1; v<=n; ++v) {
        int x = A[v];
        leftBound = max(leftBound, last[x] + 1);
        last[x] = v;
        int start = v;
        int curEnd = v-1;
        while(!stk.empty() && stk.back().first <= x) {
            int val = stk.back().first;
            int stPos = stk.back().second;
            stk.pop_back();
            st.add(1, 1, n, stPos, curEnd, x - val);
            curEnd = stPos - 1;
            start = stPos;
        }
        st.add(1, 1, n, v, v, x);
        if(!stk.empty() && stk.back().second == start) {
            // merge? Actually if popped, start is leftmost popped; if not popped, start=v
            // We need to push (x, start) if popped, else (x, v)
            // But if no pop, start=v, push (x,v)
            // If pop, start is leftmost popped, push (x,start)
        }
        if(start == v && !stk.empty() && stk.back().second == v) {
            // no pop, but we already pushed? Actually we haven't pushed yet
        }
        // push new segment
        if(!stk.empty() && stk.back().second == start) {
            // if start equals top's left, merge? But top value > x, so cannot merge
            // Actually if no pop, start=v, top left < v, so no merge
        }
        stk.push_back({x, start});
        int target = v + 1;
        int ql = leftBound, qr = v;
        int mnVal = st.queryMin(1, 1, n, ql, qr);
        if(mnVal == target) {
            int pos = st.findFirst(1, 1, n, ql, qr, target);
            if(pos != -1) {
                ans = max(ans, v - pos + 1);
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
