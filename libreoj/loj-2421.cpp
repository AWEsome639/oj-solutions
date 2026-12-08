#include <cstdio>

static int to[200005], state[200005], tin[200005], stk[200005];

int main(){
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &to[i]);
    int best = 1 << 30, timer = 0;
    for (int i = 1; i <= n; i++) {
        if (state[i]) continue;
        int top = 0, u = i;
        while (u && state[u] == 0) {
            state[u] = 1;
            tin[u] = ++timer;
            stk[top++] = u;
            u = to[u];
        }
        if (u && state[u] == 1) {
            int len = timer - tin[u] + 1;
            if (len < best) best = len;
        }
        for (int k = 0; k < top; k++) state[stk[k]] = 2;
    }
    printf("%d\n", best);
    return 0;
}
