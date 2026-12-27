#include <bits/stdc++.h>
// Problem: [SDOI2009]HH的项链
// Solution: Offline process queries by r, use BIT to count unique colors

using namespace std;

const int MAXN = 50005;
const int MAXC = 1000005;

struct Query {
    int l, r, idx;
    // For sorting by r
    bool operator<(const Query& other) const {
        return r < other.r;
    }
};

int n, m;
int a[MAXN];
int ans[200005];
int last[MAXC]; // last occurrence position for each color
int bit[MAXN];

// BIT: add v at pos x
void add(int x, int v) {
    while (x <= n) {
        bit[x] += v;
        x += x & -x;
    }
}

// BIT: prefix sum up to x
int sum(int x) {
    int res = 0;
    while (x > 0) {
        res += bit[x];
        x -= x & -x;
    }
    return res;
}

int main() {
    // Input
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    scanf("%d", &m);
    vector<Query> qs(m);
    for (int i = 0; i < m; ++i) {
        scanf("%d%d", &qs[i].l, &qs[i].r);
        qs[i].idx = i;
    }
    sort(qs.begin(), qs.end());

    // Init
    memset(last, 0, sizeof(last));
    memset(bit, 0, sizeof(bit));

    int curr = 1;
    for (const auto& q : qs) {
        // Process up to q.r
        while (curr <= q.r) {
            int color = a[curr];
            if (last[color]) {
                add(last[color], -1);
            }
            add(curr, 1);
            last[color] = curr;
            ++curr;
        }
        ans[q.idx] = sum(q.r) - sum(q.l - 1);
    }

    for (int i = 0; i < m; ++i) {
        printf("%d\n", ans[i]);
    }
    return 0;
}
