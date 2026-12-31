#include <bits/stdc++.h>
using namespace std;
int main() {
    int M, N;
    while (scanf("%d %d", &M, &N) == 2) {
        if (M == 0 && N == 0) break;
        long long F;
        scanf("%lld", &F);
        vector<int> h(N + 1, 0);
        long long best = 0;
        string row; row.resize(N + 2);
        vector<int> stPos(N + 2), stVal(N + 2);
        for (int i = 0; i < M; i++) {
            scanf("%s", &row[0]);
            for (int j = 0; j < N; j++) h[j] = (row[j] == 'H') ? h[j] + 1 : 0;
            int top = 0;
            for (int j = 0; j <= N; j++) {
                int cur = h[j];
                int start = j;
                while (top > 0 && stVal[top - 1] > cur) {
                    top--;
                    long long area = (long long)stVal[top] * (j - stPos[top]);
                    if (area > best) best = area;
                    start = stPos[top];
                }
                stPos[top] = start; stVal[top] = cur; top++;
            }
        }
        printf("%lld\n", best * F);
    }
    return 0;
}
