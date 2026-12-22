#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, cnt = 1;
    char prev[3], curr[3];
    scanf("%d", &n);
    scanf("%s", prev);
    for (int i = 1; i < n; ++i) {
        scanf("%s", curr);
        if (strcmp(curr, prev) != 0) ++cnt;
        strcpy(prev, curr);
    }
    printf("%d\n", cnt);
    return 0;
}
