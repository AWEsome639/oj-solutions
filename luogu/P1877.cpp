// P1877 音量调节：reach[v] = 该音量是否可达，每步 ±c_i，保持在 [0, maxLevel]
#include <cstdio>
#include <cstring>
static bool cur[1005], nxt[1005];
int main() {
    int n, begin, mx;
    if (scanf("%d %d %d", &n, &begin, &mx) != 3) return 0;
    memset(cur, 0, sizeof(cur));
    cur[begin] = true;
    for (int i = 0; i < n; ++i) {
        int c;
        scanf("%d", &c);
        memset(nxt, 0, sizeof(nxt));
        for (int v = 0; v <= mx; ++v) {
            if (!cur[v]) continue;
            if (v + c <= mx) nxt[v + c] = true;
            if (v - c >= 0)  nxt[v - c] = true;
        }
        memcpy(cur, nxt, sizeof(cur));
    }
    int ans = -1;
    for (int v = mx; v >= 0; --v) if (cur[v]) { ans = v; break; }
    printf("%d\n", ans);
    return 0;
}
