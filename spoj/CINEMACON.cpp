// CINEMACON - Cinema Conundrum
// Shortest contiguous subarray (all positive) whose sum >= M; two-pointer window O(N).
#include <cstdio>
#include <algorithm>
using namespace std;

int a[10005];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        long long M;
        scanf("%d %lld", &N, &M);
        for (int i = 0; i < N; ++i) scanf("%d", &a[i]);
        if (M <= 0) { printf("Case %d: 0\n", tc); continue; }
        long long sum = 0;
        int l = 0, ans = N + 1;
        for (int r = 0; r < N; ++r) {
            sum += a[r];
            while (sum >= M && l <= r) {
                ans = min(ans, r - l + 1);
                sum -= a[l++];
            }
        }
        if (ans > N) printf("Case %d: -1\n", tc);
        else printf("Case %d: %d\n", tc, ans);
    }
    return 0;
}
