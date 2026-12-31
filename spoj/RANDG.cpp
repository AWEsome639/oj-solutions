#include <cstdio>
#include <cstring>
int main(){
    char s[256];
    while (scanf("%255s", s) == 1) {
        int n = (int)strlen(s);
        int best = n + 1;
        int i, k;
        for (k = 0; k <= n; k++) {
            int cost = 0;
            for (i = 0; i < k; i++) if (s[i] == 'G') cost++;
            for (i = k; i < n; i++) if (s[i] == 'R') cost++;
            if (cost < best) best = cost;
        }
        printf("%d\n", best);
    }
    return 0;
}
