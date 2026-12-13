#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2000005;
int a[MAXN], bit[MAXN], last1[MAXN], last2[MAXN];

struct Query { int l, r, id; };

static inline int readInt() {
    int x = 0; char c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}

void add(int i, int v) {
    for (; i < MAXN; i += i & -i) bit[i] += v;
}

int sum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    int n = readInt(), c = readInt(), m = readInt();
    for (int i = 1; i <= n; i++) a[i] = readInt();
    vector<Query> qs(m);
    for (int i = 0; i < m; i++) {
        qs[i].l = readInt();
        qs[i].r = readInt();
        qs[i].id = i;
    }
    sort(qs.begin(), qs.end(), [](const Query &x, const Query &y) {
        return x.r < y.r;
    });
    vector<int> ans(m);
    int ptr = 1;
    for (const Query &q : qs) {
        while (ptr <= q.r) {
            int x = a[ptr];
            if (last2[x]) add(last2[x], -1);
            if (last1[x]) { add(last1[x], 1); last2[x] = last1[x]; }
            last1[x] = ptr;
            ptr++;
        }
        ans[q.id] = sum(q.r) - sum(q.l - 1);
    }
    for (int i = 0; i < m; i++) printf("%d\n", ans[i]);
    return 0;
}
// Time: O((N+M) log N), Memory: O(N+M)
