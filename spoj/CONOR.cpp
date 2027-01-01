#include <bits/stdc++.h>
using namespace std;

const int MAX = 605;

int M, N;
int bit[MAX][MAX];
int a[MAX][MAX];

void upd(int x, int y, int val) {
    for (int i = x; i <= M; i += i & -i)
        for (int j = y; j <= N; j += j & -j)
            bit[i][j] ^= val;
}

int pref(int x, int y) {
    int res = 0;
    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j)
            res ^= bit[i][j];
    return res;
}

int rect(int x1, int y1, int x2, int y2) {
    return pref(x2, y2) ^ pref(x1 - 1, y2) ^ pref(x2, y1 - 1) ^ pref(x1 - 1, y1 - 1);
}

int main() {
    if (scanf("%d %d", &M, &N) != 2) return 0;
    for (int i = 1; i <= M; ++i) {
        for (int j = 1; j <= N; ++j) {
            int v;
            scanf("%d", &v);
            a[i][j] = v;
            upd(i, j, v);
        }
    }
    int q;
    scanf("%d", &q);
    while (q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int x, y, k;
            scanf("%d %d %d", &x, &y, &k);
            ++x; ++y;
            upd(x, y, a[x][y] ^ k);
            a[x][y] = k;
        } else {
            int x1, y1, x2, y2;
            scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
            ++x1; ++y1; ++x2; ++y2;
            if (x1 > x2) swap(x1, x2);
            if (y1 > y2) swap(y1, y2);
            printf("%d\n", rect(x1, y1, x2, y2));
        }
    }
    return 0;
}
