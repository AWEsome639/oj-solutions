#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static const long long INF = 1000000000000000LL;

int main() {
    int T;
    scanf("%d", &T);
    for (int cas = 1; cas <= T; ++cas) {
        int P;
        scanf("%d", &P);
        int n = 1 << P;
        vector<int> M(n);
        for (int i = 0; i < n; ++i) scanf("%d", &M[i]);

        vector<vector<long long>> price(P + 1);
        for (int r = 1; r <= P; ++r) {
            int cnt = n >> r;
            price[r].resize(cnt);
            for (int j = 0; j < cnt; ++j) scanf("%lld", &price[r][j]);
        }

        // cur[i][d]: subtree i fully arranged, d matches above (outside) were skipped, min cost
        vector<vector<long long>> cur(n, vector<long long>(P + 2, INF));
        for (int i = 0; i < n; ++i)
            for (int d = 0; d <= P + 1; ++d)
                cur[i][d] = (d <= M[i]) ? 0 : INF;

        for (int r = 1; r <= P; ++r) {
            int cnt = n >> r;
            vector<vector<long long>> nxt(cnt, vector<long long>(P + 2, INF));
            for (int j = 0; j < cnt; ++j) {
                int L = 2 * j, R = 2 * j + 1;
                long long pr = price[r][j];
                for (int d = 0; d <= P + 1; ++d) {
                    long long buy = cur[L][d] + cur[R][d] + pr;
                    long long skip = INF;
                    if (d + 1 <= P + 1) skip = cur[L][d + 1] + cur[R][d + 1];
                    nxt[j][d] = min(buy, skip);
                }
            }
            cur.swap(nxt);
        }

        printf("Case #%d: %lld\n", cas, cur[0][0]);
    }
    return 0;
}
