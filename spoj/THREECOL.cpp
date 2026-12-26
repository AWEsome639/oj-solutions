#include <bits/stdc++.h>
using namespace std;

static const int INF = 1000000000;
string S;
int pos_;
vector<int> Lc, Rc;
int newNode() {
    int id = (int)Lc.size();
    Lc.push_back(-1);
    Rc.push_back(-1);
    return id;
}
int build() {
    char c = S[pos_++];
    int id = newNode();
    if (c == '0') {
    } else if (c == '1') {
        int a = build();
        Lc[id] = a;
    } else {
        int a = build();
        int b = build();
        Lc[id] = a;
        Rc[id] = b;
    }
    return id;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        static char buf[10050];
        scanf("%s", buf);
        S = buf;
        pos_ = 0;
        Lc.clear(); Rc.clear();
        int root = build();
        int n = (int)Lc.size();
        vector<array<int, 3> > mn(n), mx(n);
        for (int i = n - 1; i >= 0; i--) {
            for (int c = 0; c < 3; c++) {
                int self = (c == 1) ? 1 : 0;
                if (Lc[i] == -1) {
                    mn[i][c] = mx[i][c] = self;
                } else if (Rc[i] == -1) {
                    int ch = Lc[i];
                    int bmn = INF, bmx = -INF;
                    for (int d = 0; d < 3; d++) {
                        if (d == c) continue;
                        if (mn[ch][d] < bmn) bmn = mn[ch][d];
                        if (mx[ch][d] > bmx) bmx = mx[ch][d];
                    }
                    mn[i][c] = self + bmn;
                    mx[i][c] = self + bmx;
                } else {
                    int a = Lc[i], b = Rc[i];
                    int c1 = (c + 1) % 3, c2 = (c + 2) % 3;
                    int mn1 = mn[a][c1] + mn[b][c2];
                    int mn2 = mn[a][c2] + mn[b][c1];
                    int mx1 = mx[a][c1] + mx[b][c2];
                    int mx2 = mx[a][c2] + mx[b][c1];
                    mn[i][c] = self + min(mn1, mn2);
                    mx[i][c] = self + max(mx1, mx2);
                }
            }
        }
        int ansMin = min(mn[root][0], min(mn[root][1], mn[root][2]));
        int ansMax = max(mx[root][0], max(mx[root][1], mx[root][2]));
        printf("%d %d\n", ansMax, ansMin);
    }
    return 0;
}
