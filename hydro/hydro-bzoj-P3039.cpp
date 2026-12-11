#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> h(m + 2, 0), st(m + 3, 0);
    long long best = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int c;
            do { c = getchar(); } while (c == ' ' || c == '\n' || c == '\r' || c == '\t');
            if (c == 'F') h[j] += 1; else h[j] = 0;
        }
        int top = 0;
        st[0] = 0;
        h[0] = -1;
        for (int j = 1; j <= m + 1; ++j) {
            int cur = (j <= m) ? h[j] : -1;
            while (top > 0 && h[st[top]] > cur) {
                long long height = h[st[top]];
                --top;
                long long width = (long long)j - st[top] - 1;
                long long area = height * width;
                if (area > best) best = area;
            }
            ++top;
            st[top] = j;
        }
    }
    printf("%lld\n", best * 3);
    return 0;
}
