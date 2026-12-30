#include <cstdio>
#include <set>
#include <unordered_map>
using namespace std;
typedef long long ll;
static int A[100005];
int main() {
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N; scanf("%d", &N);
        for (int i = 0; i < N; i++) scanf("%d", &A[i]);
        int K; scanf("%d", &K);
        unordered_map<int,int> idx; idx.reserve(4096);
        int last[1005];
        for (int i = 0; i < K; i++) { int b; scanf("%d", &b); idx[b] = i; last[i] = -1; }
        multi_set: ;
        multiset<int> cur;
        ll ans = 0;
        for (int r = 0; r < N; r++) {
            auto it = idx.find(A[r]);
            if (it != idx.end()) {
                int f = it->second;
                if (last[f] >= 0) cur.erase(cur.find(last[f]));
                last[f] = r;
                cur.insert(r);
            }
            if ((int)cur.size() == K) ans += (*cur.begin()) + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
