#include <cstdio>
#include <vector>
using namespace std;
static const int MAXV = 1000000000 + 200005;
struct DynSeg {
    vector<int> lc, rc, cnt;
    int root;
    DynSeg(){ lc.push_back(0); rc.push_back(0); cnt.push_back(0); root = 0; }  // index 0 is the null node
    int newNode(){ lc.push_back(0); rc.push_back(0); cnt.push_back(0); return (int)lc.size()-1; }
    void add(int v){
        if (root == 0){ root = newNode(); }
        int node = root, lo = 1, hi = MAXV;
        while (true){
            cnt[node]++;
            if (lo == hi) break;
            int mid = lo + (hi - lo) / 2;
            if (v <= mid){ if (!lc[node]) lc[node] = newNode(); node = lc[node]; hi = mid; }
            else { if (!rc[node]) rc[node] = newNode(); node = rc[node]; lo = mid + 1; }
        }
    }
    long long prefix(int v){   // count of elements <= v
        if (root == 0 || v < 1) return 0;
        long long res = 0; int node = root, lo = 1, hi = MAXV;
        while (node && lo <= hi){
            if (hi <= v){ res += cnt[node]; break; }
            int mid = lo + (hi - lo) / 2;
            if (v <= mid){ node = lc[node]; hi = mid; }
            else { if (lc[node]) res += cnt[lc[node]]; node = rc[node]; lo = mid + 1; }
        }
        return res;
    }
    int kth(long long k){      // 1-indexed, assumes k <= total
        int node = root, lo = 1, hi = MAXV;
        while (lo < hi){
            int mid = lo + (hi - lo) / 2;
            int leftCnt = lc[node] ? cnt[lc[node]] : 0;
            if (k <= leftCnt){ node = lc[node]; hi = mid; }
            else { k -= leftCnt; node = rc[node]; lo = mid + 1; }
        }
        return lo;
    }
};
int main(){
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    DynSeg seg;
    DynSeg *ds = &seg;
    ds->lc.reserve(6500000); ds->rc.reserve(6500000); ds->cnt.reserve(6500000);
    for (int i = 0; i < n; i++){ int v; scanf("%d", &v); ds->add(v); }
    long long total = n;
    while (q--){
        int t, d; scanf("%d %d", &t, &d);
        if (t == 1){
            long long a = ds->prefix(d);
            ds->add((int)(d + a));
            total++;
        } else if (t == 2){
            printf("%lld\n", ds->prefix(d));
        } else {
            if (d > total) printf("invalid\n");
            else printf("%d\n", ds->kth(d));
        }
    }
    return 0;
}
