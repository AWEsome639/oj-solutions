#include <bits/stdc++.h>
using namespace std;
int main(){
    int H, W, K;
    scanf("%d %d %d", &H, &W, &K);
    int cells = H * W;
    vector<int> val(cells, -1);
    vector<char> cnt(cells, 0);
    vector<int> n1(cells, 0), n2(cells, INT_MAX);
    vector<int> cur, nxt;
    for (int i = 0; i < K; i++) {
        int r, c;
        scanf("%d %d", &r, &c);
        int id = (r - 1) * W + (c - 1);
        if (val[id] == -1) { val[id] = 0; cur.push_back(id); }
    }
    long long ans = 0;
    int curVal = 0;
    while (!cur.empty() && curVal <= cells) {
        nxt.clear();
        for (size_t t = 0; t < cur.size(); t++) {
            int id = cur[t];
            if (val[id] == -1) val[id] = curVal;
            if (val[id] != curVal) continue;
            ans += curVal;
            int r = id / W, c = id % W;
            int nb[4], kk = 0;
            if (r > 0) nb[kk++] = id - W;
            if (r + 1 < H) nb[kk++] = id + W;
            if (c > 0) nb[kk++] = id - 1;
            if (c + 1 < W) nb[kk++] = id + 1;
            for (int j = 0; j < kk; j++) {
                int u = nb[j];
                if (val[u] != -1) continue;
                if (cnt[u] == 0) { cnt[u] = 1; n1[u] = curVal; }
                else if (cnt[u] == 1) {
                    if (curVal == n1[u]) { cnt[u] = 2; nxt.push_back(u); }
                    else if (curVal < n2[u]) { n2[u] = curVal; nxt.push_back(u); }
                } else {
                    if (curVal < n2[u]) n2[u] = curVal;
                }
            }
        }
        curVal++;
        cur.swap(nxt);
    }
    printf("%lld\n", ans);
    return 0;
}
