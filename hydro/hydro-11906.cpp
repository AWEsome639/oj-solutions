/*
 * Hydro 11906 / Luogu P7910 [CSP-J 2021] Insertion Sort
 *
 * Operations on a[1..n]:
 *   "1 x v" : set a[x] = v (persistent)
 *   "2 x"   : print the position of the element currently at index x
 *             after running the pseudo-code insertion sort once
 *             (the sort itself is NOT kept).
 *
 * Derivation
 * ----------
 * 1) The given insertion sort swaps only when a[j] < a[j-1].  Equal
 *    values never swap, so the sort is STABLE.
 *    Hence the sorted order is exactly the lexicographic order of the
 *    keys (a[i], i): first by value, ties broken by the original index.
 * 2) The answer of a query (2, x) is therefore
 *        rank(x) = 1 + #{ y : (a[y], y) < (a[x], x) }.
 * 3) Operation 1 changes exactly one key.  Because the whole input can be
 *    read first, the universe of keys that may ever be present is known
 *    offline: (a[i], i) for the initial array and (v, x) for every update.
 *    There are at most n + 5000 <= 13000 such keys; compress them and keep
 *    a Fenwick tree over the compressed keys holding the keys currently
 *    present.  prefix_sum(id(a[x], x)) is exactly rank(x).
 * 4) Complexity: O((n + Q) log(n + U)) time, O(n + Q + U) memory,
 *    where U <= 5000 is the number of type-1 operations.
 *
 * Stability is the whole point of this problem: the sample's note says
 * a[2] == a[3] must still be treated as two distinct elements, so a
 * value-only rank would be wrong (see the negative controls).
 */
#include <cstdio>
#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

typedef pair<int, int> pii;

int n, qn;
vector<int> a;
vector<int> op, ox, ov;  /* operation type, index, value (0 for type 2) */
vector<pii> keys;         /* all keys that can ever exist */
vector<int> bit;

int keyId(int val, int idx) {
    /* index of (val, idx) in the compressed key universe */
    int p = (int)(lower_bound(keys.begin(), keys.end(), make_pair(val, idx)) - keys.begin());
    return p + 1; /* 1-based for the Fenwick tree */
}

void add(int pos, int delta) {
    for (int i = pos; i <= (int)keys.size(); i += i & -i) bit[i] += delta;
}

int sum(int pos) {
    int s = 0;
    for (int i = pos; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    if (scanf("%d %d", &n, &qn) != 2) return 0;
    a.resize(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    op.resize(qn); ox.resize(qn); ov.resize(qn);
    for (int j = 0; j < qn; ++j) {
        scanf("%d %d", &op[j], &ox[j]);
        if (op[j] == 1) scanf("%d", &ov[j]);
        else ov[j] = 0;
    }

    /* Build the key universe. */
    for (int i = 1; i <= n; ++i) keys.push_back(make_pair(a[i], i));
    for (int j = 0; j < qn; ++j)
        if (op[j] == 1) keys.push_back(make_pair(ov[j], ox[j]));
    sort(keys.begin(), keys.end());
    keys.erase(unique(keys.begin(), keys.end()), keys.end());

    bit.assign(keys.size() + 1, 0);
    for (int i = 1; i <= n; ++i) add(keyId(a[i], i), 1);

    for (int j = 0; j < qn; ++j) {
        if (op[j] == 1) {
            int x = ox[j], v = ov[j];
            add(keyId(a[x], x), -1);   /* remove the old key */
            a[x] = v;
            add(keyId(a[x], x), 1);    /* insert the new key */
        } else {
            int x = ox[j];
            /* number of present keys <= (a[x], x) = its stable rank */
            printf("%d\n", sum(keyId(a[x], x)));
        }
    }
    return 0;
}
