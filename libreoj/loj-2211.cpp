#include <bits/stdc++.h>
using namespace std;
const int MAXH = 5505;
const int MAXK = 505;
int bit[MAXH][MAXK];
int N, K;
void upd(int h, int k, int v) {
    for (int i = h; i < MAXH; i += i & -i)
        for (int j = k; j < MAXK; j += j & -j)
            bit[i][j] = max(bit[i][j], v);
}
int qry(int h, int k) {
    int r = 0;
    for (int i = h; i > 0; i -= i & -i)
        for (int j = k; j > 0; j -= j & -j)
            r = max(r, bit[i][j]);
    return r;
}
int main() {
    scanf("%d %d", &N, &K);
    vector<int> a(N+1);
    for (int i=1;i<=N;i++) scanf("%d",&a[i]);
    int ans = 0;
    static int cur[505];
    for (int i=1;i<=N;i++) {
        int best = 0;
        for (int j=0;j<=K;j++) {
            int h = a[i] + j;
            cur[j] = qry(h, j+1) + 1;
            best = max(best, cur[j]);
        }
        for (int j=0;j<=K;j++) {
            int h = a[i] + j;
            upd(h, j+1, cur[j]);
        }
        ans = max(ans, best);
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(N K log H log K), Memory: O(H K)
