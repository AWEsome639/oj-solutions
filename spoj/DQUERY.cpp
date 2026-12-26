#include <bits/stdc++.h>
using namespace std;

static int bit[30005];
static int n;
static void add(int i, int v) { for (; i <= n; i += i & -i) bit[i] += v; }
static int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }

struct Query { int l, r, id; };
static bool cmp(const Query& a, const Query& b) { return a.r < b.r; }

int main() {
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    int q;
    scanf("%d", &q);
    vector<Query> qs(q);
    for (int i = 0; i < q; i++) {
        scanf("%d %d", &qs[i].l, &qs[i].r);
        qs[i].id = i;
    }
    sort(qs.begin(), qs.end(), cmp);
    vector<int> last(1000001, 0), ans(q);
    int qi = 0;
    for (int i = 1; i <= n; i++) {
        int v = a[i];
        if (last[v]) add(last[v], -1);
        add(i, 1);
        last[v] = i;
        while (qi < q && qs[qi].r == i) {
            ans[qs[qi].id] = sum(i) - sum(qs[qi].l - 1);
            qi++;
        }
    }
    for (int i = 0; i < q; i++) printf("%d\n", ans[i]);
    return 0;
}
