#include <bits/stdc++.h>
// 2466 Card: segment tree maintaining whether cards can be flipped into a
// non-decreasing sequence after each swap. Each node stores ok[flipLeft][flipRight].
using namespace std;

int n, m;
int card[200005][2];

struct Node {
    int lv[2], rv[2];
    bool ok[2][2];
};
vector<Node> tr;

void pull(int i) {
    const Node &L = tr[i << 1];
    const Node &R = tr[i << 1 | 1];
    Node &C = tr[i];
    C.lv[0] = L.lv[0]; C.lv[1] = L.lv[1];
    C.rv[0] = R.rv[0]; C.rv[1] = R.rv[1];
    memset(C.ok, 0, sizeof(C.ok));
    for (int a = 0; a < 2; ++a)
        for (int d = 0; d < 2; ++d)
            for (int b = 0; b < 2; ++b) {
                if (!L.ok[a][b]) continue;
                for (int c = 0; c < 2; ++c) {
                    if (R.ok[c][d] && L.rv[b] <= R.lv[c]) {
                        C.ok[a][d] = true;
                    }
                }
            }
}

void build(int i, int l, int r) {
    if (l == r) {
        tr[i].lv[0] = tr[i].rv[0] = card[l][0];
        tr[i].lv[1] = tr[i].rv[1] = card[l][1];
        tr[i].ok[0][0] = tr[i].ok[1][1] = true;
        tr[i].ok[0][1] = tr[i].ok[1][0] = false;
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    pull(i);
}

void update(int i, int l, int r, int p) {
    if (l == r) {
        tr[i].lv[0] = tr[i].rv[0] = card[l][0];
        tr[i].lv[1] = tr[i].rv[1] = card[l][1];
        return;
    }
    int mid = (l + r) >> 1;
    if (p <= mid) update(i << 1, l, mid, p);
    else update(i << 1 | 1, mid + 1, r, p);
    pull(i);
}

bool feasible() {
    for (int a = 0; a < 2; ++a)
        for (int b = 0; b < 2; ++b)
            if (tr[1].ok[a][b]) return true;
    return false;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d %d", &card[i][0], &card[i][1]);
    tr.resize(4 * n + 5);
    build(1, 1, n);
    scanf("%d", &m);
    for (int op = 0; op < m; ++op) {
        int a, b;
        scanf("%d %d", &a, &b);
        swap(card[a][0], card[b][0]);
        swap(card[a][1], card[b][1]);
        update(1, 1, n, a);
        update(1, 1, n, b);
        puts(feasible() ? "TAK" : "NIE");
    }
    return 0;
}
