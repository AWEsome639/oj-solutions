#include <cstdio>
#include <set>
#include <unordered_map>
#include <vector>
#include <algorithm>
using namespace std;

static unordered_map<int, int> idmap;
static vector<set<int>*> gs;
static int getid(int v) {
    auto it = idmap.find(v);
    if (it != idmap.end()) return it->second;
    int nid = (int)gs.size();
    gs.push_back(new set<int>());
    idmap.emplace(v, nid);
    return nid;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    const int INF = 2147483647;
    int ans = INF;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
        int id = getid(a[i]);
        auto it = gs[id]->insert(i).first;
        auto nx = it; ++nx;
        if (nx != gs[id]->end()) ans = min(ans, *nx - i);
        if (it != gs[id]->begin()) { auto pv = it; --pv; ans = min(ans, i - *pv); }
    }
    for (int t = 0; t < m; t++) {
        int x, y;
        scanf("%d %d", &x, &y);
        if (x != y) {
            int gx = getid(x), gy = getid(y);
            if (!gs[gx]->empty()) {
                if (gs[gx]->size() > gs[gy]->size()) swap(gs[gx], gs[gy]);
                // merge gx (small) into gy (large)
                for (int p : *gs[gx]) {
                    auto it = gs[gy]->upper_bound(p);
                    if (it != gs[gy]->end()) ans = min(ans, *it - p);
                    if (it != gs[gy]->begin()) { --it; ans = min(ans, p - *it); }
                    gs[gy]->insert(p);
                }
                gs[gx]->clear();
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}
