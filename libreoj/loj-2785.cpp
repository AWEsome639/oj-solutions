#include <bits/stdc++.h>
using namespace std;

// Complete binary tree stored in heap order: children of u are 2u and 2u+1.
// Operation at node k (2..n): optionally swap value[k] with value[floor(k/2)].
// We process the tree top-down, keeping each subtree lexicographically minimal.

int n;
vector<int> a;
vector<map<int, int> > memo;

// Suppose value s is placed at node u (replacing its current value), and the
// rest of the subtree already contains its current values.  Return the
// smallest final position that the smallest of {s, a[left], a[right]} can
// occupy after optimally processing the subtree.  This is the only piece of
// information needed to decide which child should receive the smaller of the
// two remaining values.
int bestPosition(int u, int s) {
    map<int, int> &mp = memo[u];
    map<int, int>::iterator it = mp.find(s);
    if (it != mp.end()) return it->second;

    int lc = u * 2, rc = u * 2 + 1;
    int res;
    if (a[lc] == 0) {
        // Leaf: s must stay at u.
        res = u;
    } else if (a[rc] == 0) {
        // Only a left child: if the child's value is smaller, swap upwards.
        res = (a[lc] < s ? lc : u);
    } else {
        int A = s, B = a[lc], C = a[rc];
        int v = min(A, min(B, C));
        if (A == v) {
            // s stays at u; nothing below needs to move across u.
            res = u;
        } else if (B == v) {
            // Left child moves to u, so s goes into the left subtree.
            res = bestPosition(lc, s);
        } else {
            // Right child's value C is the smallest and moves to u.
            // The two remaining values A and B are placed into the children.
            int small = min(A, B);
            int x = bestPosition(lc, small); // position of 'small' if put left
            int y = bestPosition(rc, small); // position of 'small' if put right
            if (s == small) {
                res = min(x, y);
            } else if (x < y) {
                // Putting the smaller value on the right lets it finish earlier.
                res = bestPosition(rc, s);
            } else {
                res = bestPosition(lc, s);
            }
        }
    }
    mp[s] = res;
    return res;
}

void arrange(int u) {
    if (u > n) return;
    int lc = u * 2, rc = u * 2 + 1;
    int A = a[u], B = a[lc], C = a[rc];

    if (B == 0) return;             // leaf
    if (C == 0) {                   // only left child
        if (B < A) swap(a[lc], a[u]);
        return;
    }

    int v = min(A, min(B, C));
    if (A == v) {
        // Root value is already smallest; children stay independent.
        arrange(lc);
        arrange(rc);
        return;
    }
    if (B == v) {
        // Left child's value must come to u; then recurse on both children.
        swap(a[u], a[lc]);
        arrange(lc);
        arrange(rc);
        return;
    }

    // C is the smallest and must move to u.
    a[u] = C;
    int small = min(A, B), large = max(A, B);
    int x = bestPosition(lc, small);
    int y = bestPosition(rc, small);

    a[lc] = small;
    a[rc] = large;
    if (y < x) swap(a[lc], a[rc]);  // smaller value goes where it can get earlier

    arrange(lc);
    arrange(rc);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n)) return 0;
    a.assign(2 * n + 5, 0);        // 0 marks a missing node
    memo.resize(n + 2);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    arrange(1);

    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
    return 0;
}
