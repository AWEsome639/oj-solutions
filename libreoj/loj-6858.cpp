#include <bits/stdc++.h>
using namespace std;

const int MAXC = 1005;
int rp, cp, rq, cq;
vector<vector<pair<int,int> > > motif; // per row: (col, color)
bitset<MAXC> B[1005][105];            // mosaic row, color

int main() {
    scanf("%d %d", &rp, &cp);
    motif.resize(rp);
    for (int i = 0; i < rp; ++i) {
        for (int j = 0; j < cp; ++j) {
            int c; scanf("%d", &c);
            if (c != 0) motif[i].push_back({j, c});
        }
    }
    scanf("%d %d", &rq, &cq);
    for (int i = 0; i < rq; ++i) {
        for (int j = 0; j < cq; ++j) {
            int c; scanf("%d", &c);
            B[i][c].set(j);
        }
    }
    vector<pair<int,int> > ans;
    for (int r = 0; r + rp <= rq; ++r) {
        bitset<MAXC> cand;
        cand.set();
        for (int i = 0; i < rp; ++i) {
            int R = r + i;
            bitset<MAXC> m;
            m.set();
            for (auto &pr : motif[i]) {
                int j = pr.first, c = pr.second;
                m &= B[R][c] >> j;
            }
            cand &= m;
        }
        for (int c = 0; c + cp <= cq; ++c)
            if (cand[c]) ans.push_back({r + 1, c + 1});
    }
    printf("%d\n", (int)ans.size());
    for (auto &p : ans) printf("%d %d\n", p.first, p.second);
    return 0;
}
// Time: O(rp*rq*cp*(cq/64)), Memory: O(rq*100*cq/64)
