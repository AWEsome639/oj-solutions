// Hydro bzoj#P1826 [JSOI2010] Cache Swap (optimal offline paging)
// Input : N M, then N request ids. Cache capacity M, cache starts empty.
// Output: minimum possible number of cache misses.
//
// ---------------------------- Derivation ----------------------------
// This is the classic offline paging problem. Greedy rule (Belady, 1966):
//   on every miss, if the cache is full, evict the cached page whose NEXT
//   request comes farthest in the future (a page never requested again
//   counts as +infinity).
//
// Proof sketch (exchange argument, Belady 1966):
//   Let OPT be an optimal schedule that agrees with greedy up to a miss at
//   time t with a full cache. Let x be the page OPT evicts, y the page
//   greedy evicts, so next(y) >= next(x) by the greedy rule.
//   Build OPT' from OPT by exchanging the roles of x and y from time t on:
//   OPT' keeps x and drops y, and afterwards a request for x is treated as a
//   request for y and vice versa. Nothing differs before next(x), since
//   neither page is requested there. At next(x) OPT misses (it dropped x)
//   while OPT' hits; at next(y), not earlier, OPT hits y while OPT' has to
//   load it, using the cache slot OPT had to free when it reloaded x.
//   In between, OPT' serves every request with at most the misses OPT pays,
//   so OPT' is no worse than OPT. Hence some optimal schedule makes greedy's
//   eviction decision at t; inducting over evictions shows greedy is optimal.
//
// -------------------------- Implementation --------------------------
// nxt[i] = the smallest j > i with a[j] == a[i], or N when there is none.
// The cache is kept as a std::set of (nxt value, id); its largest element is
// the page to evict. At time i, if a[i] is cached then its stored key is
// exactly (i, id): it was inserted as nxt[j] at the previous request j of
// this page, and nxt[j] == i. Therefore a hit is "erase (i,id), then insert
// (nxt[i],id)", and a miss when full evicts the last set element.
// Complexity: O(N log N) time, O(N) memory.
#include <cstdio>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    if (N <= 0 || M <= 0) { printf("0\n"); return 0; }

    vector<int> a(N);
    for (int i = 0; i < N; ++i) scanf("%d", &a[i]);

    // Coordinate compression: only equality between request ids matters.
    vector<int> vals(a);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int D = (int)vals.size();
    vector<int> id(N);
    for (int i = 0; i < N; ++i)
        id[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());

    // nxt[i]: next occurrence index, N when this is the last occurrence.
    vector<int> nxt(N), last(D, N);
    for (int i = N - 1; i >= 0; --i) {
        nxt[i] = last[id[i]];
        last[id[i]] = i;
    }

    set<pair<int, int> > cache;   // (next use index, page id)
    vector<char> inCache(D, 0);
    long long misses = 0;

    for (int i = 0; i < N; ++i) {
        int v = id[i];
        if (inCache[v]) {
            cache.erase(make_pair(i, v));          // key is exactly (i, v)
        } else {
            ++misses;
            if ((int)cache.size() == M) {          // cache full: evict farthest
                set<pair<int, int> >::iterator it = cache.end();
                --it;
                inCache[it->second] = 0;
                cache.erase(it);
            }
            inCache[v] = 1;
        }
        cache.insert(make_pair(nxt[i], v));
    }

    printf("%lld\n", misses);
    return 0;
}
