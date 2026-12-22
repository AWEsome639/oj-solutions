#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> q(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int p;
        scanf("%d", &p);
        q[p] = i;
    }
    for (int k = 1; k <= n; k++) {
        printf("%d", q[k]);
        if (k < n) printf(" ");
    }
    printf("\n");
    return 0;
}
